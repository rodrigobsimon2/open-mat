"""Núcleo de ajuste, residual e fusão de textura do Face Scan (plano v4, seção 6).

Uma mesma combinação de morphs explica todas as vistas; cada foto tem a própria
rotação e translação. Coordenadas em metros, imagens com origem no alto à esquerda.
"""

import numpy as np
from scipy.optimize import least_squares
from scipy.spatial.transform import Rotation
from scipy.sparse import coo_matrix, eye, diags
from scipy.sparse.linalg import spsolve


def selecionar(candidatos, alvos, tolerancia=4):
    # (id, yaw, pitch, qualidade), graus e qualidade já filtrada
    disponiveis = list(candidatos)
    escolhidos, faltam = [], []
    for alvo in alvos:
        perto = [c for c in disponiveis
                 if np.linalg.norm(np.subtract(c[1:3], alvo)) <= tolerancia]
        if not perto:
            faltam.append(alvo)
            continue
        melhor = max(perto, key=lambda c: c[3])
        escolhidos.append(melhor[0])
        disponiveis = [c for c in disponiveis if c[0] != melhor[0]]
    return escolhidos, faltam


def projetar(vertices, pose, camera):
    fx, fy, cx, cy = camera
    pontos = Rotation.from_rotvec(pose[:3]).apply(vertices) + pose[3:]
    z = pontos[:, 2:3]
    pixels = pontos[:, :2] / np.maximum(z, 1e-6) * [fx, fy] + [cx, cy]
    return pixels, z[:, 0]


class Vistas:
    """Os resíduos de `ajustar` com todas as fotos numa conta só, e a derivada
    exata deles: as diferenças finitas levavam 40 s por rosto (15/12/2026)."""

    def __init__(self, base, deltas, fotos, inicial, regularizacao):
        self.base, self.deltas, self.inicial = base, deltas, inicial
        self.raiz = np.sqrt(regularizacao)
        self.xy = np.stack([f[0] for f in fotos])
        self.peso = np.sqrt(np.stack([f[1] for f in fotos]))[..., None]
        camera = np.stack([f[2] for f in fotos])
        self.foco, self.centro = camera[:, None, :2], camera[:, None, 2:]

    def pontos(self, x):
        """O rosto antes e depois da rotação de cada vista, e as rotações [V,3,3]."""
        m = len(self.deltas)
        poses = x[m:].reshape(-1, 6)
        rosto = self.base + np.einsum("i,ijk->jk", x[:m], self.deltas)
        giro = Rotation.from_rotvec(poses[:, :3]).as_matrix()
        return rosto, rosto @ giro.transpose(0, 2, 1) + poses[:, None, 3:], giro

    def residuos(self, x):
        _, pontos, _ = self.pontos(x)
        z = pontos[..., 2:]
        previsto = pontos[..., :2] / np.maximum(z, 1e-6) * self.foco + self.centro
        return np.concatenate([self.raiz * (x[:len(self.deltas)] - self.inicial),
                               ((previsto - self.xy) * self.peso).ravel(), 1e4 * np.minimum(z - 0.02, 0).ravel()])

    def jacobiana(self, x):
        m, (rosto, pontos, giro) = len(self.deltas), self.pontos(x)
        vistas, quantos = pontos.shape[:2]
        # [V,P,3,coluna]: como cada ponto anda com os morphs, o giro e a translação.
        morphs = np.einsum("vab,mpb->vpam", giro, self.deltas)
        pose = np.concatenate([derivada_do_giro(x[m:].reshape(-1, 6)[:, :3], giro, rosto),
                               np.broadcast_to(np.eye(3), (vistas, quantos, 3, 3))], axis=3)
        z = pontos[..., 2:]
        seguro = np.maximum(z, 1e-6)

        def tela(anda):
            """O mesmo em pixels e na penalidade de profundidade."""
            fundo = np.where(z > 1e-6, anda[:, :, 2], 0.0)[:, :, None]
            plano = (anda[:, :, :2] - (pontos[..., :2] / seguro)[..., None] * fundo) / seguro[..., None]
            return plano * (self.foco * self.peso)[..., None], np.where(z < 0.02, 1e4 * anda[:, :, 2], 0.0)

        saida = np.zeros((m + vistas * quantos * 3, m + vistas * 6))
        saida[:m, :m] = self.raiz * np.eye(m)
        (dos_morphs, fundo_dos_morphs), (da_pose, fundo_da_pose) = tela(morphs), tela(pose)
        for v in range(vistas):
            pixels = slice(m + v * quantos * 2, m + (v + 1) * quantos * 2)
            fundo = slice(m + (vistas * 2 + v) * quantos, m + (vistas * 2 + v + 1) * quantos)
            propria = slice(m + v * 6, m + v * 6 + 6)
            saida[pixels, :m], saida[fundo, :m] = dos_morphs[v].reshape(quantos * 2, m), fundo_dos_morphs[v]
            saida[pixels, propria], saida[fundo, propria] = da_pose[v].reshape(quantos * 2, 6), fundo_da_pose[v]
        return saida


def derivada_do_giro(vetores, giro, rosto):
    """d(R p)/d(vetor de rotação), [V,P,3,3] (Gallego e Yezzi, 2015)."""
    def cruz(v):
        zero = np.zeros(v.shape[:-1])
        return np.stack([zero, -v[..., 2], v[..., 1], v[..., 2], zero, -v[..., 0], -v[..., 1], v[..., 0], zero],
                        axis=-1).reshape(*v.shape[:-1], 3, 3)

    quadrado = (vetores ** 2).sum(axis=1)[:, None, None]
    pequeno = quadrado < 1e-12
    externo = vetores[:, :, None] * vetores[:, None, :]
    direita = (externo + (giro.transpose(0, 2, 1) - np.eye(3)) @ cruz(vetores)) / np.where(pequeno, 1.0, quadrado)
    direita = np.where(pequeno, np.eye(3), direita)
    return -np.einsum("vab,pbc,vcd->vpad", giro, cruz(rosto), direita)


def ajustar(base, deltas, fotos, inicial, limites, regularizacao=0.3, avaliacoes=150):
    # base [P,3], deltas [M,P,3], coords em metros. P pontos estáveis.
    # fotos: lista (xy[P,2], confiança[P], câmera[4], pose inicial[6])
    m = len(deltas)
    if len(fotos) < 3 or m == 0:
        raise ValueError("Faltam vistas ou morphs")
    for xy, peso, _, _ in fotos:
        if np.count_nonzero(peso > 0) < 6 or not np.isfinite(xy).all():
            raise ValueError("Revisar pontos ou preencher ausentes com zero")
        if not np.all((peso >= 0) & (peso <= 1)):
            raise ValueError("Confiança inválida")
    x0 = np.concatenate([inicial] + [f[3] for f in fotos])
    inferior = np.r_[limites[0], np.tile([-np.inf]*5 + [0.15], len(fotos))]
    superior = np.r_[limites[1], np.tile([np.inf]*5 + [3.0], len(fotos))]

    vistas = Vistas(base, deltas, fotos, inicial, regularizacao)
    fit = least_squares(vistas.residuos, x0, jac=vistas.jacobiana, bounds=(inferior, superior),
                        loss="soft_l1", f_scale=2.0, x_scale="jac", max_nfev=avaliacoes)
    if not fit.success or not np.isfinite(fit.x).all():
        raise RuntimeError(fit.message)
    return fit.x[:m], fit.x[m:].reshape(-1, 6)


def residual(vertices, arestas, ids, deslocamentos, mascara, maximo=0.003):
    # Arestas únicas, máscara [V] em 0..1, âncoras [K] na malha real
    n = len(vertices)
    i, j = np.asarray(arestas).T
    linhas = np.arange(len(i))
    grad = coo_matrix((np.r_[np.ones(len(i)), -np.ones(len(i))],
                       (np.r_[linhas, linhas], np.r_[i, j])),
                      shape=(len(i), n)).tocsr()
    peso = np.zeros(n)
    peso[ids] = 10
    rhs = np.zeros((n, 3))
    rhs[ids] = 10 * deslocamentos
    sistema = diags(peso) + grad.T @ grad + 0.05 * eye(n)
    delta = spsolve(sistema.tocsc(), rhs)
    norma = np.linalg.norm(delta, axis=1, keepdims=True)
    return delta * np.minimum(1, maximo / np.maximum(norma, 1e-12)) * mascara[:, None]


def fundir(pele, amostras):
    # Blocos UV em RGB linear 0..1. Cada amostra tem o mesmo tamanho da pele.
    total = np.zeros_like(pele, dtype=np.float64)
    soma = np.zeros(pele.shape[:2], dtype=float)
    for rgb, visivel, cosseno, qualidade in amostras:
        valido = visivel & np.isfinite(rgb).all(axis=2) & (cosseno > 0.2)
        w = np.where(valido, np.clip(cosseno, 0, 1)**4 * qualidade, 0)
        total += np.where(valido[..., None], rgb, 0) * w[..., None]
        soma += w
    cor = total / np.maximum(soma[..., None], 1e-9)
    alpha = np.clip(soma[..., None] / 0.25, 0, 1)
    return np.clip(alpha * cor + (1 - alpha) * pele, 0, 1), soma > 0

def triangular(observacoes):
    # (pixel[2], câmera[4], pose[6], confiança). Resolver só pontos fixos.
    linhas = []
    for (u, v), (fx, fy, cx, cy), pose, peso in observacoes:
        if peso <= 0:
            continue
        rot = Rotation.from_rotvec(pose[:3]).as_matrix()
        proj = np.column_stack((rot, pose[3:]))
        linhas.extend([np.sqrt(peso) * ((u-cx)/fx * proj[2] - proj[0]),
                       np.sqrt(peso) * ((v-cy)/fy * proj[2] - proj[1])])
    if len(linhas) < 6:
        raise ValueError("Poucas observações")
    _, s, vt = np.linalg.svd(linhas, full_matrices=False)
    h = vt[-1]
    if abs(h[3]) < 1e-9 or s[-2] < 1e-6 or s[-1] > 0.2 * s[-2]:
        raise ValueError("Triangulação instável")
    return h[:3] / h[3]


def amostrar(pontos, normais, pose, camera, imagem, profundidade, pele, qualidade):
    # pontos e normais [H,W,3] no espaço local, bloco UV de destino
    # profundidade é Z linear da superfície mais próxima em metros
    h, w = imagem.shape[:2]
    xyz = pontos.reshape(-1, 3)
    xy, z = projetar(xyz, pose, camera)
    rot = Rotation.from_rotvec(pose[:3])
    vista = -(rot.apply(xyz) + pose[3:])
    vista /= np.maximum(np.linalg.norm(vista, axis=1, keepdims=True), 1e-9)
    cos = (vista * rot.apply(normais.reshape(-1, 3))).sum(axis=1)
    x, y = xy.T
    valido = (z > 0) & (x >= 0) & (x < w-1) & (y >= 0) & (y < h-1)
    u = np.clip(x, 0, w-1.001)
    v = np.clip(y, 0, h-1.001)
    ix, iy = u.astype(int), v.astype(int)
    dx, dy = (u-ix)[:, None], (v-iy)[:, None]
    cima = imagem[iy, ix]*(1-dx) + imagem[iy, ix+1]*dx
    baixo = imagem[iy+1, ix]*(1-dx) + imagem[iy+1, ix+1]*dx
    rgb = cima*(1-dy) + baixo*dy
    px, py = np.rint(u).astype(int), np.rint(v).astype(int)
    valido &= pele[py, px] & (np.abs(profundidade[py, px] - z) < 0.002)
    bloco = pontos.shape[:2]
    return rgb.reshape(pontos.shape), valido.reshape(bloco), cos.reshape(bloco), qualidade


def testar():
    rng = np.random.default_rng(14)
    base = rng.uniform(-0.065, 0.065, (24, 3))
    deltas = rng.normal(0, 0.004, (3, 24, 3))
    real = np.array([0.31, 0.55, 0.23])
    vertices = base + np.einsum("i,ijk->jk", real, deltas)
    camera = (900, 900, 512, 512)
    fotos = []
    for yaw in [-0.7, -0.3, 0, 0.3, 0.7]:
        pose = np.array([0., yaw, 0., 0., 0., 0.52])
        xy, _ = projetar(vertices, pose, camera)
        fotos.append((xy, np.ones(len(xy)), camera, pose+0.003))
    pesos, poses = ajustar(base, deltas, fotos, np.zeros(3),
                            (np.zeros(3), np.ones(3)))
    assert np.max(np.abs(real-pesos)) < 0.001
    ponto = triangular([(f[0][0], camera, p, 1) for f, p in zip(fotos, poses)])
    assert np.linalg.norm(ponto-vertices[0]) < 0.0001
    d = residual(base, [(i,i+1) for i in range(23)], [5],
                 np.array([[0.01,0,0]]), np.r_[0, np.ones(23)])
    assert np.allclose(d[0], 0) and np.isclose(d[5,0], 0.003)
    assert selecionar([(7,0,0,0.9)], [(0,0),(30,0)]) == ([7], [(30,0)])
    img = np.ones((4,4,3))
    bloco = np.zeros((1,2,3))
    bloco[0,1,2] = 0.05
    normais = np.zeros_like(bloco)
    normais[:,:,2] = -1
    amostra = amostrar(bloco, normais, np.array([0,0,0,0,0,1.]),
                       (4,4,1,1), img, np.ones((4,4)), np.ones((4,4),bool), 1)
    cor, cobertura = fundir(bloco, [amostra])
    assert cobertura.tolist() == [[True,False]]
    assert np.allclose(cor[0,0],1) and np.allclose(cor[0,1],bloco[0,1])
    print("Pesos recuperados", pesos, "erro máximo", max(abs(real-pesos)))

if __name__ == "__main__":
    testar()

// /face: consent, guided capture, review and upload (plan v4, section 2).
import { ApiError, api, session, signOut } from "./api.ts";
import { arc } from "./arc.ts";
import { Capture, analyser, closeCamera, openCamera, type Photo } from "./camera.ts";
import { actions, announce, button, h, show } from "./dom.ts";
import { login } from "./login.ts";
import type { Stage } from "./pose.ts";
import { forget, recall, remember, stillThere, type Item, type Pending } from "./resume.ts";
import { finalize, upload } from "./upload.ts";

interface Scan { fighter_name: string; consent_version: string }

const WORDS: Record<Stage, [string, string]> = {
  center: ["Centro", "Encaixe o rosto no oval."],
  left: ["Rotação", "Vire devagar para a esquerda."],
  right: ["Rotação", "Volte ao centro e vire para a direita."],
  up: ["Inclinação", "Levante um pouco o queixo."],
  down: ["Inclinação", "Agora abaixe um pouco o queixo."],
};

export function faceFlow(token: string): void {
  const pending = recall();
  if (!token && pending) return void resume(pending);
  if (!token) {
    show("Face Scan", "Abra pelo QR do jogo", h("p", {}, "Em My Fighter, escolha Face Scan e aponte a câmera para o QR da tela. Cada QR vale 5 minutos."));
    return;
  }
  void destination(token);
}

async function destination(token: string): Promise<void> {
  if (!(await session())) return login(() => destination(token));
  const other = button("Trocar de conta", async () => { await signOut(); login(() => destination(token)); }, "quiet");
  let scan: Scan;
  try {
    scan = await api<Scan>("POST", "/scan-sessions/resolve", { token });
  } catch (error) {
    if (error instanceof ApiError && error.status === 401) {
      await signOut();
      return login(() => destination(token));
    }
    show("Destino", "Não deu para abrir", h("p", { class: "error", role: "alert" }, (error as Error).message), actions(other));
    return;
  }
  show("Destino", `Usar meu rosto em ${scan.fighter_name}`, h("p", {}, "Confira o lutador antes de ligar a câmera."),
    actions(button("Continuar", () => consent(token, scan), "primary"), other));
}

function consent(token: string, scan: Scan): void {
  const box = h("input", { type: "checkbox", id: "consent" });
  const next = button("Autorizar", async () => {
    const capture = await api<{ id: string }>("POST", "/captures", {
      token, request_id: crypto.randomUUID(), consent: box.checked, consent_version: scan.consent_version,
    });
    prepare(capture.id);
  }, "primary");
  // The button only wakes with the box; busy() would re-enable it on its own.
  const gate = () => next.toggleAttribute("hidden", !box.checked);
  box.addEventListener("change", gate);
  show("Autorização", "Usar meu rosto no lutador",
    h("ul", { class: "facts" },
      h("li", {}, h("strong", {}, "Para quê"), `Montar o rosto de ${scan.fighter_name} no jogo.`),
      h("li", {}, h("strong", {}, "O que sai do celular"), "Só as fotos aprovadas. O vídeo não é gravado."),
      h("li", {}, h("strong", {}, "Por quanto tempo"), "As fotos são apagadas após o processamento, no máximo em 24 horas."),
      h("li", {}, h("strong", {}, "Apagar"), "Pelo celular ou pelo jogo, quando quiser.")),
    h("label", { class: "check", for: "consent" }, box, h("span", {}, "Autorizo o uso das fotos do meu rosto para este fim.")),
    actions(next, button("Cancelar", () => cancelled(), "danger")));
  gate();
}

async function resume(pending: Pending): Promise<void> {
  if (!(await session())) return login(() => resume(pending));
  const start = async () => {
    const found = await api<{ status: string }>("GET", `/captures/${pending.capture}`);
    if (found.status !== "uploading") {
      forget();
      return queued(pending.capture);
    }
    const { present } = await api<{ present: number[] }>("GET", `/captures/${pending.capture}/received`);
    await camera(pending.capture, stillThere(pending, present));
  };
  show("Retomada", "Continuar a captura", h("p", {}, "Só os ângulos que faltam serão fotografados."),
    actions(button("Continuar", start, "primary"), button("Descartar", () => cancelled(pending.capture), "danger")));
}

function cancelled(capture = ""): unknown {
  forget();
  show("Face Scan", "Captura cancelada", h("p", {}, "Nada foi enviado. Para tentar de novo, gere outro QR no jogo."));
  return capture ? api("DELETE", `/captures/${capture}`) : null;
}

function prepare(capture: string): void {
  show("Preparo", "Fique de frente para a luz",
    h("ul", { class: "facts" },
      h("li", {}, h("strong", {}, "Distância"), "Segure o celular na altura dos olhos, a um braço curto."),
      h("li", {}, h("strong", {}, "Rosto limpo"), "Tire óculos, boné e fones. Prenda o cabelo da testa."),
      h("li", {}, h("strong", {}, "Expressão"), "Neutra: boca fechada, sem sorrir.")),
    actions(button("Ativar câmera", () => camera(capture), "primary"),
      button("Cancelar", () => cancelled(capture), "danger")));
}

/** `sent`: photos already in the Storage before a reload; `kept`: kept when redoing a part. */
async function camera(capture: string, sent: Item[] = [], kept: Photo[] = [], redo: number[] = []): Promise<void> {
  const video = h("video", { autoplay: true, muted: true, playsinline: true });
  const track = await openCamera(video).catch((cause: unknown) => {
    console.warn('camera', String(cause));
    throw new Error("A câmera não abriu. Libere a permissão ou abra este link no Safari ou no Chrome.");
  });
  const guide = arc();
  const frame = h("div", { class: "viewfinder" }, video);
  frame.append(guide.svg);
  const count = h("p", { class: "count" }, "0 de 21");
  const text = h("p", { class: "instruction" }, "Preparando a leitura do rosto…");
  const skip = button("Pular detalhes", () => { skipped = true; }, "quiet");
  let skipped = false;
  skip.hidden = true;
  const stop = () => { machine?.stop(); closeCamera(video); model?.close(); };
  const sound = button("Ligar som", () => {
    tones = tones ? (void tones.close(), undefined) : new AudioContext();
    sound.textContent = tones ? "Desligar som" : "Ligar som";
  }, "quiet");
  let tones: AudioContext | undefined;
  show("Centro", "Siga o arco", frame, count, text,
    actions(skip, sound, button("Cancelar", () => { stop(); return cancelled(capture); }, "danger")));
  await video.play().catch(() => undefined);
  const model = await analyser();
  const machine = new Capture(video, model);
  const uploaded = new Set(sent.map((item) => item.index));
  for (const photo of kept) machine.photos.set(photo.index, photo);
  // Angles the server already holds are not asked again.
  for (const item of sent) machine.photos.set(item.index, { ...item, blob: new Blob(), quality: Infinity, sharpness: Infinity });
  machine.redo(redo);
  const has = (index: number) => machine.photos.has(index);
  let spoken = "";
  const say = (words: string) => {
    if (words === spoken) return;
    spoken = words;
    text.textContent = words;
    announce(words);
  };
  const complete = await machine.run((update) => {
    if (update.stage) {
      document.getElementById("stage")!.textContent = WORDS[update.stage][0];
      say(update.instruction || WORDS[update.stage][1]);
    }
    frame.classList.toggle("blocked", update.blocked);
    count.textContent = `${[...machine.photos.keys()].filter((i) => i <= 20).length} de 21`;
    guide.update(update.stage, has);
    if (update.added !== null) {
      navigator.vibrate?.(30);
      beep(tones);
    }
  });
  if (!complete) return;
  guide.update(null, has);
  document.getElementById("stage")!.textContent = "Detalhes";
  skip.hidden = false;
  await machine.stills(track, (words) => say(words), () => skipped).catch(() => undefined);
  stop();
  void tones?.close();
  review(capture, [...machine.photos.values()].filter((p) => !uploaded.has(p.index)).sort((a, b) => a.index - b.index), sent);
}

/** A short tone for whoever is looking to the side. */
function beep(tones: AudioContext | undefined): void {
  if (!tones) return;
  const note = tones.createOscillator();
  const volume = tones.createGain();
  volume.gain.value = 0.08;
  note.frequency.value = 880;
  note.connect(volume).connect(tones.destination);
  note.start();
  note.stop(tones.currentTime + 0.09);
}

const PARTS: [string, number[]][] = [
  ["o centro", [0]], ["a esquerda", [1, 2, 3, 4, 5, 6, 7, 8]], ["a direita", [9, 10, 11, 12, 13, 14, 15, 16]], ["o queixo", [17, 18, 19, 20]],
];

const VIEWS: [number, string][] = [[0, "Frente"], [6, "Esquerda"], [14, "Direita"], [20, "Queixo alto"]];

function review(capture: string, photos: Photo[], sent: Item[]): void {
  const urls: string[] = [];
  const thumbs = VIEWS.flatMap(([index, label]) => {
    const photo = photos.find((p) => p.index === index);
    if (!photo) return [];
    urls.push(URL.createObjectURL(photo.blob));
    return [h("li", {}, h("figure", {}, h("img", { src: urls.at(-1)!, alt: `Foto: ${label}` }), h("figcaption", {}, label)))];
  });
  const clear = () => urls.forEach(URL.revokeObjectURL);
  const total = photos.length + sent.length;
  show("Revisão", "Confira suas fotos",
    h("ul", { class: "thumbs" }, ...thumbs),
    h("p", {}, "O rosto deve estar nítido, inteiro e com luz parecida nos dois lados."),
    actions(
      button(`Enviar ${total} imagens`, () => { clear(); return send(capture, photos, sent); }, "primary"),
      ...PARTS.map(([name, indices]) => button(`Refazer ${name}`, () => { clear(); return camera(capture, sent, photos, indices); }, "quiet")),
      button("Descartar", () => { clear(); return cancelled(capture); }, "danger")));
}

async function send(capture: string, photos: Photo[], sent: Item[]): Promise<void> {
  const owner = (await session())!.user.id;
  const total = photos.length + sent.length;
  const items: Item[] = [...sent];
  const bar = h("span");
  const count = h("p", { class: "count" }, `Enviando ${sent.length} de ${total}`);
  const finish = async () => {
    await finalize(capture, items);
    forget();
    queued(capture);
  };
  const without = button("Continuar sem esta foto", finish);
  without.hidden = true;
  const attempt = async () => {
    without.hidden = true;
    const result = await upload(owner, capture, photos, (done) => {
      count.textContent = `Enviando ${sent.length + done} de ${total}`;
      bar.style.transform = `scaleX(${(sent.length + done) / total})`;
    }, (item) => {
      items.push(item);
      remember({ capture, owner, items });
    });
    if (result.failedExtras.length === 0) return finish();
    // An extra photo did not arrive; the 21 frames are enough.
    count.textContent = `${result.failedExtras.length} foto de detalhe não foi. Tente de novo ou continue sem ela.`;
    without.hidden = false;
    retry.hidden = false;
  };
  const retry = button("Tentar de novo", attempt, "primary");
  retry.hidden = true;
  remember({ capture, owner, items });
  show("Envio", "Mantenha esta página aberta", count, h("div", { class: "meter" }, bar),
    actions(retry, without, button("Cancelar e apagar", () => cancelled(capture), "danger")));
  try {
    await attempt();
  } catch (error) {
    count.textContent = (error as Error).message;
    retry.hidden = false;
  }
}

function queued(capture: string): void {
  const status = h("p", {}, "O processamento continua mesmo com a página fechada.");
  show("Fila", "Fotos recebidas. Pode voltar ao jogo.", status,
    actions(button("Apagar captura", async () => {
      clearInterval(timer);
      await api("DELETE", `/captures/${capture}`);
      show("Face Scan", "Captura apagada", h("p", {}, "As fotos e o rosto gerado serão removidos."));
    }, "danger")));
  const timer = setInterval(async () => {
    const found = await api<{ status: string }>("GET", `/captures/${capture}`).catch(() => null);
    if (found?.status === "ready") {
      clearInterval(timer);
      document.querySelector("h1")!.textContent = "Seu rosto está pronto";
      status.textContent = "Abra a prévia no jogo. Para refazer, gere outro QR em Face Scan.";
      announce("Seu rosto está pronto");
    } else if (found?.status === "failed") {
      clearInterval(timer);
      document.querySelector("h1")!.textContent = "Não deu certo";
      status.textContent = "Gere outro QR no jogo e refaça com mais luz de frente.";
    }
  }, 5000);
}

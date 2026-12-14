// /conta: approve the computer showing the QR (plan v4, sections 1 and 2).
import { ApiError, api, session, signOut } from "./api.ts";
import { actions, button, field, form, h, show } from "./dom.ts";
import { login } from "./login.ts";

interface Key { token?: string; code?: string }
interface Resolved { screen_id: string; has_profile: boolean; username: string }

export function accountFlow(token: string): void {
  if (token) void resolve({ token });
  else askCode();
}

function askCode(problem = ""): void {
  const code = field("pair", "Código do computador", { type: "text", class: "code", maxlength: "9", required: true, autocapitalize: "characters", autocomplete: "off" }, "Oito letras e números, como K7F2-X9MP.");
  show("Vínculo", "Conectar ao My Fighter",
    problem ? h("p", { class: "error", role: "alert" }, problem) : h("p", {}, "No jogo, abra Opções e Conta para ver o código."),
    form("Continuar", [code.box], () => resolve({ code: code.input.value }),
      button("Excluir minha conta", () => deleteAccount(), "quiet")));
}

async function resolve(key: Key): Promise<void> {
  if (!(await session())) return login(() => resolve(key));
  let found: Resolved;
  try {
    found = await api<Resolved>("POST", "/devices/resolve", key);
  } catch (error) {
    if (error instanceof ApiError && error.status === 401) {
      await signOut();
      return login(() => resolve(key));
    }
    return askCode((error as Error).message);
  }
  confirmScreen(key, found);
}

function confirmScreen(key: Key, found: Resolved): void {
  const id = [h("p", {}, "Confira se o computador mostra o mesmo identificador:"), h("p", { class: "screen-id" }, found.screen_id)];
  const other = button("Trocar de conta", async () => { await signOut(); login(() => resolve(key)); }, "quiet");
  const cancel = button("Não é o meu computador", () => askCode(), "danger");
  if (found.has_profile) {
    return show("Vínculo", `Vincular a ${found.username}?`, ...id,
      actions(button("Vincular este computador", () => link(key, {}), "primary"), other, cancel));
  }
  const name = field("username", "Nome de usuário", { type: "text", minlength: "3", maxlength: "32", required: true, autocomplete: "username" });
  const birth = field("birth", "Data de nascimento", { type: "date", required: true, autocomplete: "bday" }, "O piloto é só para maiores de 18 anos.");
  const terms = h("input", { type: "checkbox", id: "terms", required: true });
  const accept = h("label", { class: "check", for: "terms" }, terms,
    h("span", {}, "Aceito os termos do piloto: projeto pessoal e não comercial, meu e-mail é usado só para entrar e posso excluir a conta quando quiser."));
  show("Novo perfil", "Crie sua conta", ...id,
    form("Criar e vincular", [name.box, birth.box, accept], () =>
      link(key, { username: name.input.value, birth_date: birth.input.value, accept_terms: terms.checked }), other, cancel));
}

async function link(key: Key, profile: Record<string, unknown>): Promise<void> {
  await api("POST", "/devices/link", { ...key, ...profile });
  show("Pronto", "Conta vinculada. Volte ao jogo.", h("p", {}, "O jogo confirma em alguns segundos. Pode fechar esta página."),
    actions(button("Sair deste celular", async () => { await signOut(); askCode(); }, "quiet")));
}

async function deleteAccount(): Promise<void> {
  // The server asks for a code entered in the last ten minutes.
  await signOut();
  login(() => show("Conta", "Excluir a conta?",
    h("p", {}, "Apaga o perfil, os vínculos, as fotos e os rostos gerados. Não há como desfazer."),
    actions(
      button("Excluir tudo", async () => {
        await api("DELETE", "/account");
        await signOut();
        show("Conta", "Exclusão iniciada", h("p", {}, "Os arquivos são apagados nos próximos minutos."));
      }, "danger"),
      button("Cancelar", () => askCode(), "quiet"))));
}

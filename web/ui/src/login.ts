// E-mail then code. Returning from the mail app keeps the step.
import { checkCode, sendCode } from "./api.ts";
import { button, field, form, h, show } from "./dom.ts";

export function login(done: () => Promise<unknown> | unknown): void {
  const email = field("email", "E-mail", { type: "email", autocomplete: "email", required: true, inputmode: "email" });
  show("Conta", "Qual é seu e-mail?", h("p", {}, "Enviamos um código de 6 números. Não há senha."),
    form("Enviar código", [email.box], async () => {
      await sendCode(email.input.value.trim());
      confirm(email.input.value.trim(), done);
    }));
}

function confirm(address: string, done: () => Promise<unknown> | unknown): void {
  const code = field("code", "Código recebido", {
    type: "text", class: "code", inputmode: "numeric", autocomplete: "one-time-code", maxlength: "8", required: true,
  }, "Você pode colar o código.");
  const demo = document.body.dataset.demoCode;
  const sent = demo ? `Modo de teste: nenhum e-mail é enviado. Digite ${demo}.` : `Código enviado para ${address}.`;
  show("Conta", "Confira seu e-mail", h("p", {}, sent),
    form("Confirmar", [code.box], async () => {
      await checkCode(address, code.input.value);
      await done();
    }, button("Usar outro e-mail", () => login(done), "quiet")));
}

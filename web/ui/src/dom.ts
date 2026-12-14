// Small builders for the screens. Text only goes in as text nodes.
type Attributes = Record<string, string | boolean | ((event: Event) => void)>;

export function h<K extends keyof HTMLElementTagNameMap>(tag: K, attributes: Attributes = {}, ...children: (Node | string | null)[]): HTMLElementTagNameMap[K] {
  const element = document.createElement(tag);
  for (const [name, value] of Object.entries(attributes)) {
    if (typeof value === "function") element.addEventListener(name, value);
    else if (typeof value === "boolean") element.toggleAttribute(name, value);
    else element.setAttribute(name, value);
  }
  element.append(...children.filter((child): child is Node | string => child !== null));
  return element;
}

const screen = () => document.getElementById("screen")!;

export function announce(text: string): void {
  document.getElementById("announce")!.textContent = text;
}

/** Replaces the page with a heading and its content; focus follows the step. */
export function show(stage: string, title: string, ...content: (Node | null)[]): void {
  document.getElementById("stage")!.textContent = stage;
  const heading = h("h1", { tabindex: "-1" }, title);
  screen().replaceChildren(heading, ...content.filter((node): node is Node => node !== null));
  heading.focus({ preventScroll: true });
  window.scrollTo(0, 0);
}

export function button(label: string, action: (button: HTMLButtonElement) => unknown, kind = ""): HTMLButtonElement {
  const element = h("button", { type: "button", class: `button ${kind}`.trim() }, label);
  element.addEventListener("click", () => void busy(element, async () => action(element)));
  return element;
}

export function actions(...buttons: (HTMLElement | null)[]): HTMLDivElement {
  return h("div", { class: "actions" }, ...buttons);
}

/** Blocks a second tap while working and shows any failure under the button. */
export async function busy(element: HTMLButtonElement, work: () => Promise<unknown>): Promise<void> {
  element.disabled = true;
  element.setAttribute("aria-busy", "true");
  screen().querySelector(".error")?.remove();
  try {
    await work();
  } catch (error) {
    const message = error instanceof Error ? error.message : "Algo falhou. Tente de novo.";
    element.before(h("p", { class: "error", role: "alert" }, message));
  } finally {
    element.disabled = false;
    element.removeAttribute("aria-busy");
  }
}

export function field(name: string, label: string, attributes: Attributes = {}, hint = "") {
  const input = h("input", { id: name, name, ...attributes });
  const box = h("div", { class: "field" }, h("label", { for: name }, label), input, hint ? h("span", { class: "hint" }, hint) : null);
  return { box, input };
}

export function form(submit: string, fields: Node[], action: () => Promise<unknown>, ...extra: HTMLElement[]): HTMLFormElement {
  const send = h("button", { type: "submit", class: "button primary" }, submit);
  const element = h("form", {}, ...fields, actions(send, ...extra));
  element.addEventListener("submit", (event) => {
    event.preventDefault();
    if (!send.disabled) void busy(send, action);
  });
  return element;
}

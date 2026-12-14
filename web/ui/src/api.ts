// The Go API and Supabase (e-mail code and private upload).
import { createClient } from "@supabase/supabase-js";

const config = document.body.dataset;
export const supabase = createClient(config.supabaseUrl!, config.key!);

export class ApiError extends Error {
  readonly code: string;
  readonly status: number;
  constructor(status: number, code: string, message: string) {
    super(message);
    this.status = status;
    this.code = code;
  }
}

export async function api<T = any>(method: string, path: string, body?: unknown): Promise<T> {
  const { data } = await supabase.auth.getSession();
  const headers: Record<string, string> = { "Content-Type": "application/json" };
  if (data.session) headers.Authorization = `Bearer ${data.session.access_token}`;
  let response: Response;
  try {
    response = await fetch(path, { method, headers, body: body === undefined ? undefined : JSON.stringify(body) });
  } catch {
    throw new ApiError(0, "offline", "Sem conexão. Confira a rede e tente de novo.");
  }
  if (response.status === 204) return undefined as T;
  const out = await response.json().catch(() => ({}));
  if (!response.ok) throw new ApiError(response.status, out.error ?? "http", out.message ?? "O servidor não respondeu. Tente de novo.");
  return out as T;
}

export async function sendCode(email: string): Promise<void> {
  const { error } = await supabase.auth.signInWithOtp({ email, options: { shouldCreateUser: false } });
  if (error) throw new Error("Não foi possível enviar o código. Confira se o e-mail tem convite.");
}

export async function checkCode(email: string, token: string): Promise<void> {
  const { error } = await supabase.auth.verifyOtp({ email, token: token.trim(), type: "email" });
  if (error) throw new Error("Código errado ou vencido. Peça um novo.");
}

export const session = async () => (await supabase.auth.getSession()).data.session;

export async function signOut(): Promise<void> {
  await supabase.auth.signOut({ scope: "local" });
}

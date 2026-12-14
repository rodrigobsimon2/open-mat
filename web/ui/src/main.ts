// Takes the one-use token off the address bar and starts the page's flow.
import { accountFlow } from "./account.ts";
import { faceFlow } from "./face.ts";

const flow = document.body.dataset.flow;
const token = new URLSearchParams(location.hash.slice(1)).get(flow === "face" ? "scan" : "pair") ?? "";
history.replaceState(null, "", location.pathname);
navigator.serviceWorker?.register("/sw.js").catch(() => undefined);
if (flow === "face") faceFlow(token);
else accountFlow(token);

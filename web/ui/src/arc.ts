// The arc round the face: one segment per photo, on the side the player turns to.
import { TARGETS, type Stage } from "./pose.ts";

const NS = "http://www.w3.org/2000/svg";
const CENTRE = { x: 150, y: 195 };
const RADIUS = { x: 122, y: 165 };

// Angles in degrees, 0 at the top, clockwise. The preview is mirrored, so the
// player's left is on the left of the screen.
function angle(index: number): number {
  if (index === 0) return 0;
  if (index <= 8) return 270 + (index - 4.5) * -14;
  if (index <= 16) return 90 + (index - 12.5) * 14;
  if (index >= 19) return index === 19 ? -14 : 14;
  return index === 18 ? 166 : 194;
}

function point(degrees: number): string {
  const radians = ((degrees - 90) * Math.PI) / 180;
  return `${(CENTRE.x + RADIUS.x * Math.cos(radians)).toFixed(1)} ${(CENTRE.y + RADIUS.y * Math.sin(radians)).toFixed(1)}`;
}

function shape(name: string, attributes: Record<string, string>): SVGElement {
  const element = document.createElementNS(NS, name);
  for (const [key, value] of Object.entries(attributes)) element.setAttribute(key, value);
  return element;
}

export function arc() {
  const svg = shape("svg", { viewBox: "0 0 300 400", preserveAspectRatio: "xMidYMid meet", "aria-hidden": "true" });
  svg.append(shape("ellipse", { class: "guide", cx: "150", cy: "195", rx: "98", ry: "138" }));
  const segments = new Map(TARGETS.map((target) => {
    const at = angle(target.index);
    const path = shape("path", { class: "segment", d: `M ${point(at - 5.5)} A ${RADIUS.x} ${RADIUS.y} 0 0 1 ${point(at + 5.5)}` });
    svg.append(path);
    return [target.index, path] as const;
  }));
  return {
    svg,
    update(stage: Stage | null, has: (index: number) => boolean) {
      for (const target of TARGETS) {
        const done = has(target.index);
        segments.get(target.index)!.setAttribute("class", `segment ${done ? "done" : target.stage === stage ? "wanted" : ""}`);
      }
    },
  };
}

// The Godot snapshot retains explicit focus neighbours for this preview.
const directions = {ArrowLeft: "left", ArrowUp: "up", ArrowRight: "right", ArrowDown: "down"};
const nodes = new Map(Array.from(document.querySelectorAll("[data-node]"), node => [node.dataset.node, node]));
document.addEventListener("keydown", event => {
  const side = directions[event.key];
  if (!side) return;
  const node = document.activeElement?.dataset?.node ? document.activeElement : document.querySelector("[data-focused=true]");
  const next = nodes.get(node?.dataset[side]);
  if (next && !next.disabled) {
    event.preventDefault();
    next.focus();
  }
});

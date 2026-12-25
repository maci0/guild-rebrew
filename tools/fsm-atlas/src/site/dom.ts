export type Child = Node | string | null | undefined | false;
export type Attrs = Record<string, string | number | boolean | ((e: Event) => void) | undefined>;

export const REPO = "https://github.com/maci0/guild-rebrew/blob/main/";
export const LEVELS = ["Process", "Slice overview", "Feature", "Component", "Micro"];
export const KIND_COLORS: Record<string, string> = {
  fsm: "#e3b44b",
  sequence: "#ef8aa0",
  dispatcher: "#3fbf68",
  lifecycle: "#7fa2ff",
  protocol: "#c58cff",
  flags: "#98a2c6",
};

export const plural = (n: number, one: string, many = `${one}s`): string => `${n} ${n === 1 ? one : many}`;

const ICONS: Record<string, { path: string; label: string }> = {
  "→": { path: "M1.5 6h12M9.5 2l4 4-4 4", label: "to" },
  "←": { path: "M14.5 6h-12M6.5 2l-4 4 4 4", label: "from" },
  "↔": { path: "M2 6h12M5 2.5 1.5 6 5 9.5M11 2.5 14.5 6 11 9.5", label: "and" },
};

// The bundled fonts have no arrows and system fallbacks draw them at odd sizes, so arrows are SVG.
function textNodes(text: string): Node[] {
  return text
    .split(/([→←↔])/)
    .filter(Boolean)
    .map((part) => {
      const icon = ICONS[part];
      if (!icon) return document.createTextNode(part);
      const svg = document.createElementNS("http://www.w3.org/2000/svg", "svg");
      for (const [k, v] of Object.entries({ class: "arrow", viewBox: "0 0 16 12", role: "img", "aria-label": icon.label })) svg.setAttribute(k, v);
      const path = document.createElementNS("http://www.w3.org/2000/svg", "path");
      path.setAttribute("d", icon.path);
      svg.append(path);
      return svg;
    });
}

export function h(tag: string, attrs: Attrs = {}, ...kids: Child[]): HTMLElement {
  const el = document.createElement(tag);
  for (const [k, v] of Object.entries(attrs)) {
    if (v === undefined || v === false) continue;
    if (typeof v === "function") el.addEventListener(k.slice(2), v as EventListener);
    else if (k === "class") el.className = String(v);
    else if (v === true) el.setAttribute(k, "");
    else el.setAttribute(k, String(v));
  }
  for (const c of kids) {
    if (!c) continue;
    if (typeof c === "string") el.append(...textNodes(c));
    else el.append(c);
  }
  return el;
}

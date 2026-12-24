import { readFileSync } from "node:fs";
import { createRequire } from "node:module";
import type { Machine } from "./schema";

// Diagram palette. The SVG carries its own background so it reads the same on any page.
export const THEME = {
  bg: "#0a1130",
  panel: "#121c46",
  panelHi: "#1b2860",
  ink: "#f3ead2",
  muted: "#98a2c6",
  gold: "#e3b44b",
  line: "#5a669a",
  seal: "#d8463f",
  verdigris: "#4dff7a",
};

const SANS = "'IBM Plex Sans','Segoe UI',system-ui,-apple-system,'Helvetica Neue',Arial,sans-serif";
const SERIF = "'Almendra','Palatino Linotype',Palatino,'Book Antiqua',Georgia,serif";
const MONO = "'IBM Plex Mono',ui-monospace,'SF Mono',Menlo,Consolas,monospace";

export const esc = (s: string): string =>
  s.replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;").replace(/"/g, "&quot;");

const clip = (s: string, n: number): string => (s.length > n ? `${s.slice(0, n - 1)}…` : s);
const sansW = (s: string, px: number): number => s.length * px * 0.58;
const monoW = (s: string, px: number): number => s.length * px * 0.61;

type Pt = { x: number; y: number };

const f1 = (n: number): string => n.toFixed(1);

// ELK spline sections list cubic control points after the start point.
function curvePath(pts: Pt[]): string {
  let d = `M${f1(pts[0].x)},${f1(pts[0].y)}`;
  const rest = pts.slice(1);
  if (rest.length % 3 === 0) {
    for (let i = 0; i < rest.length; i += 3) {
      d += ` C${f1(rest[i].x)},${f1(rest[i].y)} ${f1(rest[i + 1].x)},${f1(rest[i + 1].y)} ${f1(rest[i + 2].x)},${f1(rest[i + 2].y)}`;
    }
    return d;
  }
  if (rest.length === 1) return `${d} L${f1(rest[0].x)},${f1(rest[0].y)}`;
  // Fallback: smooth through the midpoints.
  for (let i = 0; i < rest.length - 1; i++) {
    const mx = (rest[i].x + rest[i + 1].x) / 2;
    const my = (rest[i].y + rest[i + 1].y) / 2;
    const end = i === rest.length - 2 ? rest[i + 1] : { x: mx, y: my };
    d += ` Q${f1(rest[i].x)},${f1(rest[i].y)} ${f1(end.x)},${f1(end.y)}`;
  }
  return d;
}

export function edgeLabel(m: Machine, i: number): string[] {
  const t = m.transitions[i];
  const lines: string[] = [];
  if (t.event) lines.push(clip(t.event, 30));
  if (t.guard) lines.push(`[${clip(t.guard, 34)}]`);
  const acts = [...(t.actions ?? []), ...(t.returns ? [`return ${t.returns}`] : [])];
  if (acts.length) lines.push(`/ ${clip(acts[0], acts.length > 1 ? 30 : 32)}${acts.length > 1 ? " …" : ""}`);
  return lines;
}

// Polyline with rounded corners, for wrapped chains (ELK cannot wrap spline routes).
function roundedPath(pts: Pt[], r: number): string {
  let d = `M${f1(pts[0].x)},${f1(pts[0].y)}`;
  for (let i = 1; i < pts.length - 1; i++) {
    const p = pts[i];
    const a = pts[i - 1];
    const b = pts[i + 1];
    const la = Math.hypot(p.x - a.x, p.y - a.y);
    const lb = Math.hypot(b.x - p.x, b.y - p.y);
    const k = Math.min(r, la / 2, lb / 2);
    if (k < 0.5) {
      d += ` L${f1(p.x)},${f1(p.y)}`;
      continue;
    }
    d += ` L${f1(p.x + ((a.x - p.x) * k) / la)},${f1(p.y + ((a.y - p.y) * k) / la)} Q${f1(p.x)},${f1(p.y)} ${f1(p.x + ((b.x - p.x) * k) / lb)},${f1(p.y + ((b.y - p.y) * k) / lb)}`;
  }
  const last = pts[pts.length - 1];
  return `${d} L${f1(last.x)},${f1(last.y)}`;
}

// The cog from the project logo's divider.
export function gear(cx: number, cy: number, r: number, color: string): string {
  const teeth: string[] = [];
  for (let i = 0; i < 8; i++) {
    const a = (i * Math.PI) / 4;
    teeth.push(`<line x1="${f1(cx + Math.cos(a) * r)}" y1="${f1(cy + Math.sin(a) * r)}" x2="${f1(cx + Math.cos(a) * (r + 3))}" y2="${f1(cy + Math.sin(a) * (r + 3))}"/>`);
  }
  return `<g fill="none" stroke="${color}" stroke-width="1.6" stroke-linecap="round" opacity=".85"><circle cx="${f1(cx)}" cy="${f1(cy)}" r="${r}"/><circle cx="${f1(cx)}" cy="${f1(cy)}" r="${(r * 0.35).toFixed(1)}"/>${teeth.join("")}</g>`;
}

const KIND_LABEL: Record<string, string> = {
  fsm: "State machine",
  dispatcher: "Dispatcher",
  sequence: "Sequence",
  lifecycle: "Lifecycle",
  protocol: "Protocol",
  flags: "Flags",
};

type ElkNode = { id: string; width: number; height: number; x?: number; y?: number };
type ElkLabel = { text: string; width: number; height: number; x?: number; y?: number; layoutOptions?: Record<string, string> };
type ElkEdge = {
  id: string;
  sources: string[];
  targets: string[];
  labels?: ElkLabel[];
  sections?: { startPoint: Pt; endPoint: Pt; bendPoints?: Pt[] }[];
};

type Elk = { layout(graph: unknown): Promise<unknown> };

// elkjs picks its in-process worker only when `self` is undefined; Bun defines it.
function loadElk(): Elk {
  const g = globalThis as { self?: unknown };
  const saved = g.self;
  try {
    delete g.self;
    const Ctor = createRequire(import.meta.url)("elkjs/lib/elk.bundled.js") as new () => Elk;
    return new Ctor();
  } finally {
    g.self = saved;
  }
}
let elkInstance: Elk | undefined;
const DRAWING_CODE = readFileSync(import.meta.path, "utf8");

/** Changes with everything a drawing shows and with the code that draws it. */
export function drawingKey(m: Machine): string {
  const shown = { ...m, sources: undefined, variables: undefined, events: undefined, notes: undefined, findings: undefined, stateVar: undefined, transitions: m.transitions.map((t) => ({ ...t, src: undefined, doc: undefined })), states: m.states.map((s) => ({ ...s, doc: undefined })) };
  return new Bun.CryptoHasher("sha256").update(DRAWING_CODE).update(JSON.stringify(shown)).digest("hex").slice(0, 12);
}

export async function renderSvg(m: Machine, key = drawingKey(m)): Promise<string> {
  elkInstance ??= loadElk();
  const elk = elkInstance;
  const nodes: ElkNode[] = [{ id: "__init", width: 16, height: 16 }];
  const usesAny = m.transitions.some((t) => t.from === "*");
  if (usesAny) nodes.push({ id: "__any", width: 84, height: 30 });
  for (const s of m.states) {
    const label = clip(s.label, 40);
    const sub = s.machine ? 18 : 0;
    nodes.push({ id: s.id, width: Math.max(104, Math.ceil(sansW(label, 13.5)) + 48), height: 44 + sub });
  }
  const edges: ElkEdge[] = [{ id: "__e_init", sources: ["__init"], targets: [m.initial] }];
  m.transitions.forEach((t, i) => {
    const lines = edgeLabel(m, i);
    const e: ElkEdge = { id: `e${i}`, sources: [t.from === "*" ? "__any" : t.from], targets: [t.to === "*" ? "__any" : t.to] };
    if (lines.length) {
      const w = Math.max(...lines.map((l, k) => (k === 0 && t.event ? sansW(l, 11.5) : monoW(l, 10.5))));
      e.labels = [
        {
          text: lines.join("\n"),
          width: Math.ceil(w) + 14,
          height: lines.length * 14 + 6,
          layoutOptions: { "elk.edgeLabels.inline": "true" },
        },
      ];
    }
    edges.push(e);
  });
  // A plain chain is wrapped into rows; anything branching keeps its natural layering.
  const chain = m.states.length > 9 && m.transitions.length <= m.states.length + 1;
  const direction = m.kind === "dispatcher" || m.states.length > 14 ? "RIGHT" : "DOWN";
  type Graph = { width: number; height: number; children: ElkNode[]; edges: ElkEdge[] };
  const layout = async (dir: "RIGHT" | "DOWN", wrap: boolean): Promise<Graph> =>
    (await elk.layout({
      id: "root",
      layoutOptions: {
        "elk.algorithm": "layered",
        "elk.direction": dir,
        "elk.edgeRouting": wrap ? "ORTHOGONAL" : "SPLINES",
        "elk.layered.spacing.nodeNodeBetweenLayers": "44",
        "elk.layered.wrapping.strategy": wrap ? "MULTI_EDGE" : "OFF",
        "elk.layered.wrapping.additionalEdgeSpacing": "18",
        "elk.aspectRatio": "1.5",
        "elk.spacing.nodeNode": "30",
        "elk.spacing.edgeNode": "22",
        "elk.spacing.edgeEdge": "14",
        "elk.spacing.edgeLabel": "6",
        "elk.layered.spacing.edgeNodeBetweenLayers": "22",
        "elk.layered.spacing.edgeEdgeBetweenLayers": "14",
        "elk.layered.nodePlacement.strategy": "NETWORK_SIMPLEX",
        "elk.layered.thoroughness": "12",
        "elk.padding": "[top=24,left=24,bottom=24,right=24]",
      },
      // ELK writes positions into its input.
      children: structuredClone(nodes),
      edges: structuredClone(edges),
    })) as Graph;
  let graph = await layout(direction, chain);
  // A diagram that would shrink to an unreadable strip turns the other way when that is more compact.
  const scale = (g: Graph): number => Math.min(1, 1000 / g.width, 700 / g.height);
  if (!chain && scale(graph) < 0.4) {
    const turned = await layout(direction === "DOWN" ? "RIGHT" : "DOWN", false);
    if (scale(turned) > scale(graph) * 1.25) graph = turned;
  }

  const headH = 74;
  const W = Math.max(Math.ceil(graph.width), 420);
  const H = Math.ceil(graph.height) + headH;
  const ox = (W - graph.width) / 2;
  const T = THEME;
  const out: string[] = [];
  out.push(
    `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 ${W} ${H}" width="${W}" height="${H}" role="img" aria-labelledby="t d" data-machine="${esc(m.id)}" data-key="${key}" data-body="0 ${headH} ${W} ${H - headH}">`,
    `<title id="t">${esc(m.title)}</title><desc id="d">${esc(m.summary)}</desc>`,
    `<style>
.fa-bg{fill:${T.bg}}
.fa-title{font:700 22px ${SERIF};fill:${T.gold}}
.fa-header .fa-sub{font:500 10.5px ${SANS};fill:${T.muted};letter-spacing:.12em;text-transform:uppercase}
.fa-rule{stroke:${T.gold};stroke-width:1;opacity:.45}
.fa-state rect{fill:${T.panel};stroke:${T.line};stroke-width:1.2}
.fa-state text{font:500 13.5px ${SANS};fill:${T.ink}}
.fa-state .fa-child{font:500 9.5px ${SANS};fill:${T.gold};letter-spacing:.1em;text-transform:uppercase}
.fa-state.fa-initial rect{stroke:${T.gold}}
.fa-state.fa-final rect{stroke:${T.seal}}
.fa-state.fa-final .fa-inner{fill:none;stroke:${T.seal};stroke-width:1;opacity:.7}
.fa-state.fa-choice rect{stroke-dasharray:5 3}
.fa-state.fa-sub rect{fill:${T.panelHi}}
.fa-any rect{fill:none;stroke:${T.muted};stroke-dasharray:3 3}
.fa-any text{font:italic 500 11px ${SANS};fill:${T.muted}}
.fa-dot{fill:${T.gold}}
.fa-edge path{fill:none;stroke:${T.line};stroke-width:1.3}
.fa-edge .fa-hit{stroke:transparent;stroke-width:12}
.fa-edge .fa-lbg{fill:${T.bg}}
.fa-edge .fa-ev{font:600 11.5px ${SANS};fill:${T.gold}}
.fa-edge .fa-gd{font:400 10.5px ${MONO};fill:${T.verdigris};opacity:.85}
.fa-edge .fa-ac{font:400 10.5px ${MONO};fill:${T.ink};opacity:.82}
.fa-head{fill:${T.line};fill:context-stroke}
</style>`,
    `<defs><marker id="fa-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse"><path class="fa-head" d="M0,0 L10,5 L0,10 z"/></marker></defs>`,
    `<rect class="fa-bg" width="${W}" height="${H}" rx="10"/>`,
    `<g class="fa-header"><text class="fa-sub" x="24" y="27">${esc(`${KIND_LABEL[m.kind]} · level ${m.level} · ${m.subsystem} · ${m.states.length} states · ${m.transitions.length} transitions`)}</text>`,
    `<text class="fa-title" x="24" y="53">${esc(clip(m.title, Math.floor((W - 48) / 10.5)))}</text>`,
    `<line class="fa-rule" x1="24" y1="${headH - 8}" x2="${W / 2 - 16}" y2="${headH - 8}"/><line class="fa-rule" x1="${W / 2 + 16}" y1="${headH - 8}" x2="${W - 24}" y2="${headH - 8}"/>${gear(W / 2, headH - 8, 7, T.gold)}</g>`,
    `<g class="fa-body" transform="translate(${ox.toFixed(1)},${headH})">`,
  );
  // Lines, then labels, then nodes, so no line crosses a label.
  const labels: string[] = [];
  for (const e of graph.edges) {
    const sec = e.sections?.[0];
    if (!sec) continue;
    const pts = [sec.startPoint, ...(sec.bendPoints ?? []), sec.endPoint];
    const d = chain ? roundedPath(pts, 26) : curvePath(pts);
    const idx = e.id.startsWith("e") ? e.id.slice(1) : "";
    out.push(`<g class="fa-edge" ${idx ? `data-i="${idx}"` : `data-init="1"`}>`);
    out.push(`<path class="fa-line" d="${d}" marker-end="url(#fa-arrow)"/><path class="fa-hit" d="${d}"/></g>`);
    const l = e.labels?.[0];
    if (l && l.x !== undefined && l.y !== undefined) {
      const lx = l.x;
      const ly = l.y;
      const t = m.transitions[Number(idx)];
      const lines = l.text.split("\n");
      labels.push(`<g class="fa-edge" data-i="${idx}">`, `<rect class="fa-lbg" x="${l.x.toFixed(1)}" y="${l.y.toFixed(1)}" width="${l.width}" height="${l.height}" rx="4"/>`);
      lines.forEach((line, k) => {
        const cls = k === 0 && t.event ? "fa-ev" : line.startsWith("/") ? "fa-ac" : "fa-gd";
        labels.push(`<text class="${cls}" x="${(lx + l.width / 2).toFixed(1)}" y="${(ly + 14 + k * 14).toFixed(1)}" text-anchor="middle">${esc(line)}</text>`);
      });
      labels.push("</g>");
    }
  }
  out.push(...labels);
  for (const n of graph.children) {
    const x = n.x ?? 0;
    const y = n.y ?? 0;
    if (n.id === "__init") {
      out.push(`<circle class="fa-dot" cx="${x + 8}" cy="${y + 8}" r="6"/>`);
      continue;
    }
    if (n.id === "__any") {
      out.push(`<g class="fa-any"><rect x="${x}" y="${y}" width="${n.width}" height="${n.height}" rx="15"/><text x="${x + n.width / 2}" y="${y + 19}" text-anchor="middle">any state</text></g>`);
      continue;
    }
    const s = m.states.find((q) => q.id === n.id);
    if (!s) continue;
    const cls = ["fa-state"];
    if (s.id === m.initial) cls.push("fa-initial");
    if (s.kind === "final") cls.push("fa-final");
    if (s.kind === "choice") cls.push("fa-choice");
    if (s.machine) cls.push("fa-sub");
    out.push(`<g class="${cls.join(" ")}" data-id="${esc(s.id)}"${s.machine ? ` data-child="${esc(s.machine)}"` : ""}>`);
    out.push(`<rect x="${x}" y="${y}" width="${n.width}" height="${n.height}" rx="${n.height / 2}"/>`);
    if (s.kind === "final") out.push(`<rect class="fa-inner" x="${x + 3.5}" y="${y + 3.5}" width="${n.width - 7}" height="${n.height - 7}" rx="${(n.height - 7) / 2}"/>`);
    out.push(`<text x="${x + n.width / 2}" y="${y + 27}" text-anchor="middle">${esc(clip(s.label, 40))}</text>`);
    if (s.machine) out.push(`<text class="fa-child" x="${x + n.width / 2}" y="${y + 45}" text-anchor="middle">▸ sub-machine</text>`);
    out.push("</g>");
  }
  out.push("</g></svg>");
  return `${out.join("\n")}\n`;
}

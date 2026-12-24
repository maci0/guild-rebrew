import { type CoverageReport, isHub, loadReviewed } from "./coverage";
import { mermaidOf } from "./mermaid";
import type { Curiosity, Machine } from "./schema";
import { THEME, esc } from "./svg";

export const SITE_URL = "https://maci0.github.io/guild-rebrew/";

const LEVELS = ["Process", "Slice overview", "Feature", "Component", "Micro"];
const cell = (s: string | undefined): string => (s ?? "").replace(/\|/g, "\\|").replace(/\n/g, " ");
const code = (s: string | undefined): string => (s ? `\`${s.replace(/`/g, "'").replace(/\|/g, "\\|")}\`` : "");
const link = (m: Machine, from: Machine | null): string =>
  `[${m.title}](${from && from.subsystem === m.subsystem ? "" : `${from ? "../" : "machines/"}${m.subsystem}/`}${m.id}.md)`;

export function machineMarkdown(m: Machine, all: Machine[], report: CoverageReport): string {
  const byId = new Map(all.map((x) => [x.id, x]));
  const children = all.filter((x) => x.parent === m.id).sort((a, b) => a.title.localeCompare(b.title));
  const chain: Machine[] = [];
  for (let p = m.parent ? byId.get(m.parent) : undefined; p; p = p.parent ? byId.get(p.parent) : undefined) chain.unshift(p);
  const L: string[] = [];
  L.push(`# ${m.title}`, "");
  L.push(`Generated from [\`data/${m.subsystem}/${m.id}.json\`](../../data/${m.subsystem}/${m.id}.json). Do not edit.`, "");
  L.push(`[Atlas](../../README.md) / [${m.subsystem}](README.md)${chain.map((c) => ` / ${link(c, m)}`).join("")}`, "");
  L.push(m.summary, "");
  L.push(`[Open in the simulator](${SITE_URL}#/m/${m.id})`, "");
  L.push("| Kind | Level | States | Transitions | State variable |", "| --- | --- | ---: | ---: | --- |");
  L.push(`| ${m.kind} | ${m.level} (${LEVELS[m.level]}) | ${m.states.length} | ${m.transitions.length} | ${code(m.stateVar)} |`, "");
  if (!isHub(m.id)) L.push(loadReviewed().has(m.id) ? "Reviewed: a second reader compared every transition with the code." : "Not yet reviewed by a second reader.", "");
  L.push(`![${m.title}](../../svg/${m.subsystem}/${m.id}.svg)`, "");
  L.push("```mermaid", mermaidOf(m), "```", "");
  L.push("## States", "", "| State | Value | Kind | Meaning | Sub-machine |", "| --- | --- | --- | --- | --- |");
  for (const s of m.states) {
    const child = s.machine ? byId.get(s.machine) : undefined;
    const kind = s.id === m.initial ? `initial${s.kind && s.kind !== "normal" ? `, ${s.kind}` : ""}` : (s.kind ?? "normal");
    const entry = s.entry?.length ? ` Entry: ${s.entry.map(code).join(", ")}.` : "";
    L.push(`| ${cell(s.label)} | ${code(s.value)} | ${kind} | ${cell(s.doc)}${entry} | ${child ? link(child, m) : ""} |`);
  }
  L.push("");
  const label = new Map(m.states.map((s) => [s.id, s.label]));
  L.push("## Transitions", "", "| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |", "| ---: | --- | --- | --- | --- | --- | --- | --- | --- |");
  m.transitions.forEach((t, i) => {
    const acts = [...(t.actions ?? []).map(code), ...(t.returns ? [`returns ${code(t.returns)}`] : [])].join("<br>");
    L.push(
      `| ${i} | ${cell(t.from === "*" ? "any state" : label.get(t.from))} | ${cell(t.event ?? "automatic")} | ${code(t.guard)} | ${cell(t.to === "*" ? "same state" : label.get(t.to))} | ${cell(t.doc)} | ${acts} | ${(t.calls ?? []).map(code).join(" ")} | ${code(t.src)} |`,
    );
  });
  L.push("");
  if (m.events.length) {
    L.push("## Events", "", "| Event | Label | Notes |", "| --- | --- | --- |");
    for (const e of m.events) L.push(`| ${code(e.id)} | ${cell(e.label)} | ${cell(e.doc)} |`);
    L.push("");
  }
  if (m.variables.length) {
    L.push("## Variables", "", "| Variable | Role | Type | Initial | Range or values | Notes |", "| --- | --- | --- | ---: | --- | --- |");
    for (const v of m.variables) {
      const range = v.values
        ? Object.entries(v.values).map(([k, x]) => `${k} = ${x}`).join(", ")
        : v.min !== undefined || v.max !== undefined
          ? `${v.min ?? ""}..${v.max ?? ""}`
          : "";
      L.push(`| ${code(v.name)} | ${v.role} | ${v.type} | ${v.init} | ${cell(range)} | ${cell(v.doc)} |`);
    }
    L.push("");
  }
  L.push("## Sources", "", "| Function | Evidence | Byte verdict | Address | File |", "| --- | --- | --- | --- | --- |");
  for (const s of m.sources) {
    const path = report.paths[s.function];
    const file = path ? `[\`${path.split("/").pop()}\`](../../../../${path})` : "";
    L.push(`| ${code(s.function)} | ${s.basis === "native" ? "native disassembly" : "C source"} | ${report.status[s.function] ?? ""} | ${s.module && s.va ? `${s.module} ${code(s.va)}` : ""} | ${file} |`);
  }
  L.push("");
  if (children.length) {
    L.push("## Sub-machines", "");
    for (const c of children) L.push(`- ${link(c, m)}: ${c.summary}`);
    L.push("");
  }
  if (m.findings?.length) {
    L.push("## Findings", "", "Native code differs from the recovered C source here.", "");
    for (const n of m.findings) L.push(`- ${n}`);
    L.push("");
  }
  if (m.notes?.length) {
    L.push("## Notes", "");
    for (const n of m.notes) L.push(`- ${n}`);
    L.push("");
  }
  return L.join("\n");
}

export function sliceMarkdown(slice: string, list: Machine[], report: CoverageReport): string {
  const sc = report.slices.find((s) => s.slice === slice);
  const L = [`# ${slice}: state machines`, "", "Generated. Do not edit.", "", "[Atlas](../../README.md) · [Coverage](../../coverage.md)", ""];
  if (sc) L.push(`${sc.machines} machines, ${sc.states} states, ${sc.transitions} transitions. ${sc.ruled} of ${sc.candidates} functions ruled on.`, "");
  const ids = new Set(list.map((m) => m.id));
  const kids = (id: string): Machine[] => list.filter((m) => m.parent === id).sort((a, b) => a.level - b.level || a.title.localeCompare(b.title));
  const walk = (m: Machine, depth: number): void => {
    L.push(`${"  ".repeat(depth)}- [${m.title}](${m.id}.md) (${m.kind}, level ${m.level}, ${m.states.length} states)`);
    for (const c of kids(m.id)) walk(c, depth + 1);
  };
  L.push("## Hierarchy", "");
  for (const m of list.filter((x) => !x.parent || !ids.has(x.parent)).sort((a, b) => a.level - b.level || a.title.localeCompare(b.title))) walk(m, 0);
  L.push("", "## All machines", "", "| Machine | Kind | Level | States | Transitions | Evidence | Summary |", "| --- | --- | ---: | ---: | ---: | --- | --- |");
  for (const m of [...list].sort((a, b) => a.title.localeCompare(b.title))) {
    const native = m.sources.some((s) => s.basis === "native");
    L.push(`| [${cell(m.title)}](${m.id}.md) | ${m.kind} | ${m.level} | ${m.states.length} | ${m.transitions.length} | ${native ? "native" : "source"} | ${cell(m.summary)} |`);
  }
  return `${L.join("\n")}\n`;
}

export function indexMarkdown(machines: Machine[], report: CoverageReport): string {
  const roots = machines.filter((m) => m.level <= 1).sort((a, b) => a.level - b.level || a.title.localeCompare(b.title));
  const L = [
    "# Game state machine atlas",
    "",
    "Every state machine, dispatcher and sequenced flow recovered from the game",
    "binaries, from process lifecycle down to single flags. Scope is the game's",
    "code under `src/Develop/`.",
    "",
    `**[Interactive simulator](${SITE_URL})** · **[Knowledge graph](${SITE_URL}#/graph)** · [Coverage](coverage.md) · [Function index](functions.md) · [Open questions](open-questions.md) · [Curiosities](curiosities.md) · [Glossary](GLOSSARY.md) · [Authoring guide](AUTHORING.md)`,
    "",
    "![Atlas](svg/atlas.svg)",
    "",
    `${report.machines} machines, ${report.states} states, ${report.transitions} transitions. ${report.ruled} of ${report.candidates} functions ruled on (${report.pct.toFixed(1)}%).`,
    "",
    "Each machine page has a rendered SVG, a Mermaid chart, and tables of states,",
    "transitions, events, variables and sources. The simulator runs the same",
    "definitions: set inputs and internal variables, fire events, and watch the",
    "state, outputs and called functions.",
    "",
    "## Top of the hierarchy",
    "",
    "```mermaid",
    "flowchart LR",
  ];
  const node = (id: string): string => id.replace(/-/g, "_");
  for (const m of roots) L.push(`    ${node(m.id)}["${m.title.replace(/"/g, "'")}"]`);
  for (const m of roots) if (m.parent && roots.some((r) => r.id === m.parent)) L.push(`    ${node(m.parent)} --> ${node(m.id)}`);
  for (const m of roots) L.push(`    click ${node(m.id)} "machines/${m.subsystem}/${m.id}.md"`);
  L.push("```", "", "## Slices", "", "| Slice | Machines | States | Transitions | Overview |", "| --- | ---: | ---: | ---: | --- |");
  for (const s of report.slices) {
    const ov = machines.find((m) => m.id === `${s.slice}-overview`);
    L.push(`| ${s.machines ? `[${s.slice}](machines/${s.slice}/README.md)` : s.slice} | ${s.machines} | ${s.states} | ${s.transitions} | ${ov ? `[${ov.title}](machines/${s.slice}/${ov.id}.md)` : ""} |`);
  }
  L.push(
    "",
    "## Regenerate",
    "",
    "```sh",
    "cd tools/fsm-atlas && bun install --frozen-lockfile",
    "bun run refs     # references follow the C sources",
    "bun run check    # definitions and references valid, every function ruled on",
    "bun run build    # Markdown, SVG, coverage and tools/fsm-atlas/dist/",
    "```",
    "",
    "Edit only `data/`, `coverage/*.json`, `native.json`, `glossary.json` and `curiosities.json`. Everything else here is generated.",
  );
  return `${L.join("\n")}\n`;
}

const KIND_COLORS: Record<string, string> = {
  fsm: THEME.gold,
  sequence: "#ef8aa0",
  dispatcher: "#3fbf68",
  lifecycle: "#7fa2ff",
  protocol: "#c58cff",
  flags: "#98a2c6",
};

export function atlasSvg(machines: Machine[], report: CoverageReport): string {
  const T = THEME;
  const slices = report.slices.filter((s) => s.machines > 0);
  const cols = 4;
  const cw = 222;
  const ch = 96;
  const gap = 14;
  const W = 32 * 2 + cols * cw + (cols - 1) * gap;
  const top = 118;
  const rows = Math.ceil(slices.length / cols);
  const H = top + rows * (ch + gap) + 46;
  const out = [
    `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 ${W} ${H}" width="${W}" height="${H}" role="img" aria-label="Game state machine atlas">`,
    `<style>.t{font:600 28px 'Almendra','Palatino Linotype',Palatino,'Book Antiqua',Georgia,serif;fill:${T.ink}}.k{font:500 10.5px 'IBM Plex Sans','Segoe UI',system-ui,sans-serif;fill:${T.muted};letter-spacing:.12em;text-transform:uppercase}.h{font:600 15px 'Almendra','Palatino Linotype',Palatino,'Book Antiqua',Georgia,serif;fill:${T.ink}}.n{font:600 22px 'Almendra','Palatino Linotype',Palatino,'Book Antiqua',Georgia,serif;fill:${T.gold}}.s{font:400 11px 'IBM Plex Sans','Segoe UI',system-ui,sans-serif;fill:${T.muted}}</style>`,
    `<rect width="${W}" height="${H}" rx="10" fill="${T.bg}"/>`,
    `<text class="k" x="32" y="36">Europa 1400 · The Guild Gold · recovered game logic</text>`,
    `<text class="t" x="32" y="72">State machine atlas</text>`,
    `<text class="s" x="32" y="94">${report.machines} machines · ${report.states} states · ${report.transitions} transitions · ${report.pct.toFixed(1)}% of the code ruled on</text>`,
  ];
  slices.forEach((s, i) => {
    const x = 32 + (i % cols) * (cw + gap);
    const y = top + Math.floor(i / cols) * (ch + gap);
    const ms = machines.filter((m) => m.subsystem === s.slice);
    out.push(`<rect x="${x}" y="${y}" width="${cw}" height="${ch}" rx="8" fill="${T.panel}" stroke="${T.line}" stroke-width="1"/>`);
    out.push(`<text class="h" x="${x + 14}" y="${y + 26}">${esc(s.slice)}</text>`);
    out.push(`<text class="n" x="${x + cw - 14}" y="${y + 29}" text-anchor="end">${s.machines}</text>`);
    out.push(`<text class="s" x="${x + 14}" y="${y + 48}">${s.states} states · ${s.transitions} transitions</text>`);
    let bx = x + 14;
    const bw = cw - 28;
    for (const k of Object.keys(KIND_COLORS)) {
      const n = ms.filter((m) => m.kind === k).length;
      if (!n) continue;
      const w = (bw * n) / ms.length;
      out.push(`<rect x="${bx.toFixed(1)}" y="${y + 62}" width="${Math.max(w - 1.5, 1).toFixed(1)}" height="8" rx="2" fill="${KIND_COLORS[k]}"><title>${k}: ${n}</title></rect>`);
      bx += w;
    }
    out.push(`<text class="s" x="${x + 14}" y="${y + 86}">${s.nativeMachines} with native evidence</text>`);
  });
  let lx = 32;
  for (const [k, c] of Object.entries(KIND_COLORS)) {
    out.push(`<rect x="${lx}" y="${H - 30}" width="10" height="10" rx="2" fill="${c}"/><text class="s" x="${lx + 15}" y="${H - 21}">${k}</text>`);
    lx += 104;
  }
  out.push("</svg>");
  return `${out.join("\n")}\n`;
}

export function functionsMarkdown(machines: Machine[], report: CoverageReport): string {
  const rows = machines.flatMap((m) => m.sources.map((s) => ({ s, m }))).sort((a, b) => a.s.function.localeCompare(b.s.function) || a.m.title.localeCompare(b.m.title));
  const L = ["# Function index", "", "Generated. Do not edit.", "", "Game functions cited as the source of a machine.", "", "| Function | Machine | Evidence | Byte verdict |", "| --- | --- | --- | --- |"];
  for (const { s, m } of rows) L.push(`| ${code(s.function)} | ${link(m, null)} | ${s.basis === "native" ? "native" : "source"} | ${report.status[s.function] ?? ""} |`);
  return `${L.join("\n")}\n`;
}

export function questionsMarkdown(machines: Machine[]): string {
  const L = [
    "# Open questions",
    "",
    "Generated. Do not edit.",
    "",
    "Findings are places where the native code behaves differently from the",
    "recovered C source. Notes list parts not verified instruction by",
    "instruction, and edition differences.",
    "",
    "## Findings",
    "",
  ];
  const sorted = [...machines].sort((a, b) => a.subsystem.localeCompare(b.subsystem) || a.title.localeCompare(b.title));
  for (const m of sorted) for (const f of m.findings ?? []) L.push(`- ${link(m, null)}: ${f}`);
  L.push("", "## Notes and unverified parts", "");
  for (const m of sorted) {
    if (!m.notes?.length) continue;
    L.push(`### ${link(m, null)}`, "");
    for (const n of m.notes) L.push(`- ${n}`);
    L.push("");
  }
  return `${L.join("\n")}\n`;
}

export function glossaryMarkdown(terms: { term: string; meaning: string }[]): string {
  const L = ["# Glossary", "", "Generated from [`glossary.json`](glossary.json). Do not edit.", "", "German game terms kept as the code spells them.", "", "| Term | Meaning |", "| --- | --- |"];
  for (const t of terms) L.push(`| ${cell(t.term)} | ${cell(t.meaning)} |`);
  return `${L.join("\n")}\n`;
}

export const CURIOSITY_HEADINGS: Record<Curiosity["category"], string> = {
  exploit: "Exploits",
  bug: "Bugs",
  dead: "Dead code and content",
  odd: "Oddities",
};
export const BASIS_LABELS: Record<Curiosity["basis"], string> = {
  native: "read in the shipped program's code",
  source: "byte-verified C source",
  observed: "seen in a recorded game",
};

export function curiositiesMarkdown(list: Curiosity[], machines: Machine[]): string {
  const byId = new Map(machines.map((m) => [m.id, m]));
  const L = [
    "# Curiosities",
    "",
    "Generated from [`curiosities.json`](curiosities.json). Do not edit.",
    "",
    "Funny, strange, dead or broken things the atlas work found in the game code, and logic bugs a player",
    "can use. Each entry cites the code that shows it. Basis: native means read in the shipped program's",
    "code, source means byte-verified C, observed means seen in a recorded game.",
    "",
  ];
  for (const [cat, heading] of Object.entries(CURIOSITY_HEADINGS)) {
    const items = list.filter((c) => c.category === cat);
    if (!items.length) continue;
    L.push(`## ${heading} (${items.length})`, "");
    for (const c of items) {
      const links = [c.machine, ...(c.machines ?? [])].flatMap((id) => {
        const m = byId.get(id);
        return m ? [link(m, null)] : [];
      });
      L.push(`### ${c.title}`, "", c.text, "", `Machine: ${links.join(", ")} · Evidence: ${c.evidence.map(code).join(", ")} · Basis: ${BASIS_LABELS[c.basis]}`, "");
    }
  }
  return `${L.join("\n")}\n`;
}

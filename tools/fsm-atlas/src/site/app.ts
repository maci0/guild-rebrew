import type { CoverageReport } from "../coverage";
import { type FunctionData, type KnowledgeGraph, withFunctions } from "../graph";
import { mermaidOf } from "../mermaid";
import type { Curiosity, Machine, State, Transition } from "../schema";
import { Sim, type Step } from "../sim";
import { type Child, KIND_COLORS, LEVELS, REPO, h, plural } from "./dom";
import { type GraphEntry, functionEntry, renderGraphView } from "./graph-view";
import { recordRecentMachine, setupPalette } from "./palette";
import { lifecyclePreview } from "./preview";

type Entry = {
  id: string;
  title: string;
  level: number;
  parent: string | null;
  subsystem: string;
  kind: string;
  summary: string;
  states: number;
  transitions: number;
  native: boolean;
  reviewed: boolean | null;
  functions: string[];
};
const VERDICT_COLORS: Record<string, string> = {
  machine: "#e3b44b",
  "part-of": "#9a7a33",
  twin: "#4f7fd6",
  lookup: "#3fbf68",
  stateless: "#2f3b6e",
  library: "#5b6485",
  unruled: "#e2554c",
};

const main = document.getElementById("main") as HTMLElement;
const side = document.getElementById("side") as HTMLElement;
const q = document.getElementById("q") as HTMLInputElement;
const results = document.getElementById("results") as HTMLUListElement;
const menu = document.getElementById("menu") as HTMLButtonElement;
const compact = matchMedia("(max-width: 860px)");

let index: Entry[] = [];
const byId = new Map<string, Entry>();
const kids = new Map<string, Entry[]>();
let coverage: CoverageReport | undefined;
let knowledgeGraph: KnowledgeGraph | undefined;
let cleanupView: (() => void) | undefined;
const fnMachine = new Map<string, string>();

function toast(text: string): void {
  const el = h("div", { class: "toast", role: "status" }, text);
  document.body.append(el);
  setTimeout(() => el.remove(), 1600);
}

// A called function links to the machine that documents it, when one exists.
function fnLinks(names: string[], self: string): Child[] {
  return names.flatMap((n, i) => {
    const target = fnMachine.get(n);
    const el = target && target !== self ? h("a", { href: `#/m/${target}`, title: byId.get(target)?.title }, n) : n;
    return i ? [", ", el] : [el];
  });
}

async function getJson<T>(url: string): Promise<T> {
  const r = await fetch(url);
  if (!r.ok) throw new Error(`${url}: ${r.status}`);
  return (await r.json()) as T;
}

const pct = (n: number): string => `${n.toFixed(1).replace(/\.0$/, "")}%`;

const slices = (): string[] => [...new Set(index.map((e) => e.subsystem))].sort();
const rootsOf = (slice: string): Entry[] =>
  index
    .filter((e) => e.subsystem === slice && !(e.parent && byId.get(e.parent)?.subsystem === slice))
    .sort((a, b) => a.level - b.level || a.title.localeCompare(b.title));
const childrenOf = (id: string): Entry[] => kids.get(id) ?? [];

// ---------- sidebar tree ----------

function setTreeOpen(open: boolean): void {
  const expanded = compact.matches && open;
  side.classList.toggle("open", expanded);
  side.inert = compact.matches && !expanded;
  menu.setAttribute("aria-expanded", String(expanded));
}

function treeNode(e: Entry, slice: string): HTMLElement {
  const ch = childrenOf(e.id).filter((c) => c.subsystem === slice);
  const row = h("a", { class: `row${ch.length ? "" : " leaf"}`, href: `#/m/${e.id}`, "data-id": e.id, title: e.summary }, e.title.replaceAll("_", "_\u200b"));
  if (!ch.length) return h("li", {}, row);
  row.prepend(h("span", { class: "caret", "aria-hidden": "true" }));
  row.append(h("span", { class: "count" }, String(ch.length)));
  return h("li", {}, h("details", { "data-id": e.id }, h("summary", {}, row), h("ul", {}, ...ch.map((c) => treeNode(c, slice)))));
}

function renderSide(): void {
  const tree = h("ul", { class: "tree" });
  for (const s of slices()) {
    const n = index.filter((e) => e.subsystem === s).length;
    const head = h("a", { class: "row", href: `#/s/${s}`, "data-slice": s }, h("span", { class: "caret", "aria-hidden": "true" }), s, h("span", { class: "count" }, String(n)));
    tree.append(h("li", {}, h("details", { class: "slice", "data-slice": s }, h("summary", {}, head), h("ul", {}, ...rootsOf(s).map((e) => treeNode(e, s))))));
  }
  side.replaceChildren(h("h2", {}, "Machines"), tree);
  // A summary link navigates; the caret toggles.
  side.addEventListener("click", (ev) => {
    const t = ev.target as HTMLElement;
    const sum = t.closest("summary");
    if (!sum) return;
    const det = sum.parentElement as HTMLDetailsElement;
    ev.preventDefault();
    if (t.classList.contains("caret")) {
      det.open = !det.open;
      return;
    }
    det.open = true;
    const a = sum.querySelector("a") as HTMLAnchorElement;
    location.hash = a.getAttribute("href") as string;
  });
}

function markSide(id: string | null, slice: string | null): void {
  for (const el of side.querySelectorAll(".row.on")) {
    el.classList.remove("on");
    el.removeAttribute("aria-current");
  }
  const sel = id ? `.row[data-id="${CSS.escape(id)}"]` : slice ? `.row[data-slice="${CSS.escape(slice)}"]` : null;
  const row = sel ? side.querySelector(sel) : null;
  if (!row) return;
  row.classList.add("on");
  row.setAttribute("aria-current", "page");
  for (let p = row.parentElement; p && p !== side; p = p.parentElement) if (p instanceof HTMLDetailsElement) p.open = true;
  row.scrollIntoView({ block: "nearest" });
}

// ---------- search ----------

function search(text: string): Entry[] {
  const query = text.trim().toLowerCase();
  const terms = query.split(/\s+/).filter(Boolean);
  if (!terms.length) return [];
  const scored: [number, Entry][] = [];
  for (const e of index) {
    const title = e.title.toLowerCase();
    const functions = e.functions.map((name) => name.toLowerCase());
    const hay = `${title} ${e.id} ${e.subsystem} ${functions.join(" ")} ${e.summary.toLowerCase()}`;
    if (!terms.every((t) => hay.includes(t))) continue;
    let score = e.level;
    if (title === query || e.id === query) score -= 40;
    if (functions.includes(query)) score -= 30;
    for (const t of terms) if (title.includes(t) || e.id.includes(t)) score -= 10;
    scored.push([score, e]);
  }
  return scored.sort((a, b) => a[0] - b[0]).slice(0, 30).map((s) => s[1]);
}

function setupSearch(): void {
  let active = -1;
  const close = (): void => {
    results.hidden = true;
    q.setAttribute("aria-expanded", "false");
    q.removeAttribute("aria-activedescendant");
  };
  const show = (): void => {
    const query = q.value.trim().toLowerCase();
    const found = search(query);
    active = -1;
    q.removeAttribute("aria-activedescendant");
    results.replaceChildren(
      ...found.map((e, i) => {
        const match = e.functions.find((name) => name.toLowerCase() === query);
        return h("li", { role: "presentation" }, h("a", { href: `#/m/${e.id}`, role: "option", id: `search-result-${i}`, tabindex: "-1", "aria-selected": "false" }, e.title, h("small", {}, `${e.subsystem} · ${plural(e.states, "state")}`, match ? h("code", {}, match) : null)));
      }),
    );
    if (query && !found.length) results.replaceChildren(h("li", { class: "search-empty", role: "presentation" }, h("span", { role: "status" }, "No machines found. Try a title or a function name.")));
    results.hidden = !query;
    q.setAttribute("aria-expanded", String(!results.hidden));
  };
  q.addEventListener("input", show);
  q.addEventListener("focus", show);
  q.addEventListener("keydown", (ev) => {
    const links = [...results.querySelectorAll("a[href]")] as HTMLAnchorElement[];
    if ((ev.key === "ArrowDown" || ev.key === "ArrowUp") && links.length) {
      ev.preventDefault();
      if (results.hidden) show();
      const visible = [...results.querySelectorAll<HTMLAnchorElement>("a[href]")];
      const direction = ev.key === "ArrowDown" ? 1 : -1;
      active = active < 0 ? (direction > 0 ? 0 : visible.length - 1) : (active + direction + visible.length) % visible.length;
      visible.forEach((l, i) => {
        l.classList.toggle("on", i === active);
        l.setAttribute("aria-selected", String(i === active));
      });
      q.setAttribute("aria-activedescendant", visible[active].id);
      visible[active].scrollIntoView({ block: "nearest" });
    } else if (ev.key === "Enter" && links.length && !results.hidden) {
      location.hash = links[Math.max(active, 0)].getAttribute("href") as string;
      close();
      main.focus({ preventScroll: true });
    } else if (ev.key === "Escape") {
      close();
    }
  });
  q.addEventListener("blur", (ev) => {
    if (ev.relatedTarget instanceof Node && !results.contains(ev.relatedTarget)) close();
  });
  document.addEventListener("click", (ev) => {
    if (!(ev.target as HTMLElement).closest(".search") || (ev.target as HTMLElement).closest("a")) close();
  });
  document.addEventListener("keydown", (ev) => {
    const target = ev.target instanceof Element ? ev.target : null;
    if (ev.key === "/" && !ev.ctrlKey && !ev.altKey && !ev.metaKey && !target?.closest('input, select, textarea, [contenteditable]:not([contenteditable="false"])')) {
      ev.preventDefault();
      q.focus();
    }
  });
}

// ---------- shared pieces ----------

function kindBar(list: Entry[]): HTMLElement {
  const bar = h("div", { class: "bar" });
  for (const [k, c] of Object.entries(KIND_COLORS)) {
    const n = list.filter((e) => e.kind === k).length;
    if (n) bar.append(h("i", { style: `flex:${n};background:${c}`, title: `${k}: ${n}` }));
  }
  return bar;
}

function kindLegend(): HTMLElement {
  return h("div", { class: "legend" }, ...Object.entries(KIND_COLORS).map(([k, c]) => h("span", {}, h("i", { style: `background:${c}` }), k)));
}

function machineList(list: Entry[]): HTMLElement {
  return h(
    "div",
    { class: "list" },
    ...list.map((e) =>
      h(
        "a",
        { href: `#/m/${e.id}` },
        h("b", {}, e.title),
        h("span", { class: "tags" }, h("span", { class: "tag" }, e.kind), h("span", { class: "tag" }, `L${e.level}`), e.native ? h("span", { class: "tag teal" }, "native") : null),
        h("small", {}, `${plural(e.states, "state")} · ${plural(e.transitions, "transition")} · ${e.summary}`),
      ),
    ),
  );
}

function page(...content: Child[]): void {
  main.replaceChildren(h("div", { class: "page" }, ...content));
  main.scrollTo?.(0, 0);
  window.scrollTo(0, 0);
}

// ---------- home ----------

async function viewHome(): Promise<void> {
  const hash = location.hash;
  const client = byId.get("game-client");
  const [cov, preview] = await Promise.all([
    loadCoverage(),
    client ? getJson<Machine>(`data/m/${client.id}.json`).catch(() => null) : null,
  ]);
  if (location.hash !== hash) return;
  const num = (n: number): string => n.toLocaleString("en-US");
  const total = (f: (e: Entry) => number): number => index.reduce((a, e) => a + f(e), 0);
  const stat = (n: string, label: string): HTMLElement => h("div", { class: "stat" }, h("b", {}, n), h("span", {}, label));
  const top = index.filter((e) => e.level === 0).sort((a, b) => a.title.localeCompare(b.title));
  const playable = index.filter((e) => e.states > 1 && e.transitions > 1 && e.level > 0);
  const surprise = playable[Math.floor(Math.random() * playable.length)];
  page(
    h(
      "section",
      { class: "atlas-intro" },
      h(
        "div",
        { class: "atlas-intro-copy" },
        h("p", { class: "atlas-edition" }, "Europa 1400 · The Guild Gold"),
        h("h1", {}, "State Machine Atlas"),
        h("p", { class: "atlas-deck" }, "Run the recovered game logic, follow its transitions, and trace each state back to the source."),
        h(
          "div",
          { class: "controls" },
          h("button", { class: "btn primary", type: "button", onclick: () => q.focus() }, "Find a machine"),
          h("a", { class: "btn", href: "#/graph" }, "Knowledge graph"),
          surprise ? h("a", { class: "btn", href: `#/m/${surprise.id}` }, "Surprise me") : null,
        ),
      ),
      preview ? lifecyclePreview(preview) : null,
    ),
    h(
      "div",
      { class: "stats" },
      stat(num(index.length), "machines"),
      stat(num(total((e) => e.states)), "states"),
      stat(num(total((e) => e.transitions)), "transitions"),
      h("a", { class: "stat", href: "#/coverage" }, h("b", {}, pct(cov.pct)), h("span", {}, "functions ruled on")),
    ),
    h("div", { class: "section-h" }, h("h2", {}, "Subsystems"), kindLegend()),
    h(
      "div",
      { class: "cards" },
      ...slices().map((s) => {
        const list = index.filter((e) => e.subsystem === s);
        const sc = cov.slices.find((x) => x.slice === s);
        return h(
          "a",
          { class: "card", href: `#/s/${s}` },
          h("h3", {}, s, h("b", {}, String(list.length))),
          h("p", {}, `${list.reduce((a, e) => a + e.states, 0)} states · ${list.reduce((a, e) => a + e.transitions, 0)} transitions`),
          kindBar(list),
          h("p", {}, sc ? `${sc.ruled}/${sc.candidates} functions ruled on · ${sc.nativeMachines} native` : ""),
        );
      }),
    ),
    top.length ? h("div", { class: "section-h" }, h("h2", {}, "System overviews")) : null,
    top.length ? machineList(top) : null,
  );
}

// ---------- slice ----------

function viewSlice(slice: string): void {
  const list = index.filter((e) => e.subsystem === slice);
  if (!list.length) {
    notFound();
    return;
  }
  const groups = [0, 1, 2, 3, 4].map((l) => list.filter((e) => e.level === l).sort((a, b) => a.title.localeCompare(b.title)));
  page(
    h("div", { class: "crumbs" }, h("a", { href: "#/" }, "Atlas"), h("span", {}, slice)),
    h("div", { class: "page-h" }, h("h1", {}, slice), h("a", { class: "btn", href: `#/graph?slice=${encodeURIComponent(slice)}` }, "View slice in graph")),
    h("p", { class: "empty" }, `${list.length} machines · ${list.reduce((a, e) => a + e.states, 0)} states · ${list.reduce((a, e) => a + e.transitions, 0)} transitions`),
    h("div", { class: "kinds" }, kindBar(list), kindLegend()),
    ...groups.flatMap((g, l) => (g.length ? [h("div", { class: "section-h" }, h("h2", {}, `Level ${l}: ${LEVELS[l]}`), h("span", { class: "count" }, plural(g.length, "machine"))), machineList(g)] : [])),
  );
}

// ---------- coverage ----------

async function loadCoverage(): Promise<CoverageReport> {
  coverage ??= await getJson<CoverageReport>("data/coverage.json");
  return coverage;
}

async function loadGraph(): Promise<KnowledgeGraph> {
  knowledgeGraph ??= await getJson<KnowledgeGraph>("data/graph.json");
  return knowledgeGraph;
}

let functionData: FunctionData | undefined;
async function loadFunctionData(): Promise<FunctionData> {
  functionData ??= await getJson<FunctionData>("data/functions.json");
  return functionData;
}

async function viewGraph(query: URLSearchParams): Promise<void> {
  const detailed = query.get("nodes") !== "machines";
  const [graph, curios, functions] = await Promise.all([loadGraph(), loadCuriosities(), detailed ? loadFunctionData() : undefined]);
  if (!location.hash.startsWith("#/graph")) return;
  const nodes = new Map<string, GraphEntry>(byId);
  for (const f of functions?.nodes ?? []) nodes.set(f.id, functionEntry(f));
  cleanupView = renderGraphView({
    main,
    byId: nodes,
    graph: functions ? withFunctions(graph, functions) : graph,
    detailed,
    onDetail: (next) => {
      history.replaceState(null, "", `#/graph${next.size ? `?${next}` : ""}`);
      void route();
    },
    curiosities: curios,
    query,
  });
}

async function viewCoverage(): Promise<void> {
  const cov = await loadCoverage();
  const tip = h("div", { class: "tip", hidden: true });
  const r = 70;
  const c = 2 * Math.PI * r;
  const ring = document.createElementNS("http://www.w3.org/2000/svg", "svg");
  ring.setAttribute("viewBox", "0 0 170 170");
  const mk = (stroke: string, dash: string): SVGCircleElement => {
    const el = document.createElementNS("http://www.w3.org/2000/svg", "circle");
    for (const [k, v] of Object.entries({ cx: "85", cy: "85", r: String(r), fill: "none", stroke, "stroke-width": "14", "stroke-dasharray": dash, transform: "rotate(-90 85 85)", "stroke-linecap": "round" })) el.setAttribute(k, v);
    return el;
  };
  const txt = document.createElementNS("http://www.w3.org/2000/svg", "text");
  for (const [k, v] of Object.entries({ x: "85", y: "95", "text-anchor": "middle", fill: "#f8d980", "font-family": "IBM Plex Sans, sans-serif", "font-size": "30", "font-weight": "600" })) txt.setAttribute(k, v);
  txt.textContent = pct(cov.pct);
  ring.append(mk("#18245a", `${c} ${c}`), mk("#e3b44b", `${(c * cov.pct) / 100} ${c}`), txt);
  const p = (a: number, b: number): string => (b ? pct((100 * a) / b) : "n/a");
  const rows = cov.slices
    .filter((s) => s.candidates)
    .map((s) => {
      const cells = h("div", { class: "cells" });
      const order = Object.keys(VERDICT_COLORS);
      const files = cov.verdicts.filter((f) => f.slice === s.slice).sort((a, b) => order.indexOf(a.verdict) - order.indexOf(b.verdict));
      for (const f of files) {
        const cellEl = h("i", { style: `background:${VERDICT_COLORS[f.verdict]}`, tabindex: f.machine ? 0 : undefined });
        cellEl.addEventListener("mouseenter", (ev) => {
          tip.replaceChildren(h("b", {}, f.name), h("small", {}, f.machine ? `${f.verdict}: ${byId.get(f.machine)?.title ?? f.machine}` : `${f.verdict}${f.reason ? `: ${f.reason}` : ""}`));
          tip.hidden = false;
          const me = ev as MouseEvent;
          tip.style.left = `${Math.max(8, Math.min(me.clientX + 14, innerWidth - 440))}px`;
          tip.style.top = `${me.clientY + 16}px`;
        });
        cellEl.addEventListener("mouseleave", () => {
          tip.hidden = true;
        });
        if (f.machine) {
          cellEl.style.cursor = "pointer";
          cellEl.addEventListener("click", () => {
            location.hash = `#/m/${f.machine}`;
          });
        }
        cells.append(cellEl);
      }
      return h("div", { class: "covrow" }, s.machines ? h("a", { href: `#/s/${s.slice}` }, s.slice) : h("span", { class: "name" }, s.slice), cells, h("span", { class: "n" }, `${s.ruled}/${s.candidates}`));
    });
  page(
    h("div", { class: "crumbs" }, h("a", { href: "#/" }, "Atlas"), h("span", {}, "Coverage")),
    h("div", { class: "page-h" }, h("h1", {}, "Coverage map")),
    h(
      "div",
      { class: "ring" },
      ring,
      h(
        "dl",
        { class: "kv" },
        h("dt", {}, "Functions ruled on"), h("dd", {}, `${cov.ruled} of ${cov.candidates}`),
        h("dt", {}, "Native functions without C source"), h("dd", {}, String(cov.unboundNative)),
        h("dt", {}, "Functions with C source"), h("dd", {}, String(cov.functions)),
        h("dt", {}, "Machines, states, transitions"), h("dd", {}, `${cov.machines}, ${cov.states}, ${cov.transitions}`),
        h("dt", {}, "Transitions with a source reference"), h("dd", {}, `${cov.transitionsWithSrc} (${p(cov.transitionsWithSrc, cov.transitions)})`),
        h("dt", {}, "Machines independently reviewed"), h("dd", {}, `${cov.reviewed} of ${cov.reviewable} (${p(cov.reviewed, cov.reviewable)})`),
        h("dt", {}, "Functions cited from byte-verified C"), h("dd", {}, `${cov.verifiedFunctions} of ${cov.sourceFunctions} (${p(cov.verifiedFunctions, cov.sourceFunctions)})`),
        h("dt", {}, "Functions cited from native disassembly"), h("dd", {}, `${cov.nativeFunctions} (${p(cov.nativeFunctions, cov.sourceFunctions)})`),
      ),
    ),
    h("p", { class: "empty", style: "margin-top:18px;max-width:80ch" }, "Counted are all functions of the C sources, the data tables the ledger names, and every function of a shipped program that has no C source yet (row native). One is ruled on when the ledger names its machine, its counterpart in another edition (twin), or the reason why it has none. The percentage measures the ledger, not the completeness of each machine; unverified parts are listed in each machine's notes."),
    h("div", { class: "section-h" }, h("h2", {}, "One cell per function"), h("div", { class: "legend" }, ...Object.entries(VERDICT_COLORS).map(([k, col]) => h("span", {}, h("i", { style: `background:${col}` }), `${k} ${cov.verdicts.filter((f) => f.verdict === k).length}`)))),
    h("div", { class: "covgrid" }, ...rows),
    tip,
  );
}

type NoteEntry = { id: string; title: string; subsystem: string; notes: string[]; findings: string[] };

async function viewFunctions(): Promise<void> {
  const users = new Map<string, Entry[]>();
  for (const e of index) for (const f of new Set(e.functions)) users.set(f, [...(users.get(f) ?? []), e]);
  const rows = [...users.entries()].sort((a, b) => a[0].localeCompare(b[0]));
  for (const [, es] of rows) es.sort((a, b) => a.title.localeCompare(b.title));
  const list = h("ul", { class: "fnlist" });
  const fill = (text: string): void => {
    const t = text.toLowerCase();
    const shown = rows.filter(([f]) => f.toLowerCase().includes(t));
    list.replaceChildren(
      ...shown.map(([f, es]) => h("li", {}, h("code", {}, f), ...es.map((e) => h("a", { href: `#/m/${e.id}` }, e.title)))),
    );
    if (!shown.length) list.replaceChildren(h("li", { class: "empty" }, "No function matches."));
  };
  fill("");
  page(
    h("div", { class: "crumbs" }, h("a", { href: "#/" }, "Atlas"), h("span", {}, "Functions")),
    h("div", { class: "page-h" }, h("h1", {}, "Function index")),
    h("p", { class: "empty", style: "margin-bottom:14px" }, `${rows.length} game functions are cited as sources. Each is listed with the machines that cite it.`),
    h("input", { class: "filter", type: "search", placeholder: "Filter functions", "aria-label": "Filter functions", oninput: (e) => fill((e.target as HTMLInputElement).value) }),
    list,
  );
}

async function viewQuestions(): Promise<void> {
  const all = await getJson<NoteEntry[]>("data/notes.json");
  const findings = all.filter((e) => e.findings.length);
  const block = (e: NoteEntry, items: string[]): HTMLElement =>
    h("section", {}, h("h3", {}, h("a", { href: `#/m/${e.id}` }, e.title), h("span", { class: "tag" }, e.subsystem)), h("ul", { class: "notes" }, ...items.map((n) => h("li", {}, n))));
  page(
    h("div", { class: "crumbs" }, h("a", { href: "#/" }, "Atlas"), h("span", {}, "Open questions")),
    h("div", { class: "page-h" }, h("h1", {}, "Open questions")),
    h("p", { class: "empty", style: "max-width:80ch" }, "What the atlas does not claim. Findings are places where the native code behaves differently from the recovered C source. Notes list parts of a machine that were not verified instruction by instruction, and edition differences."),
    h("div", { class: "section-h" }, h("h2", {}, `Findings (${findings.reduce((a, e) => a + e.findings.length, 0)})`)),
    findings.length ? h("div", { class: "qa" }, ...findings.map((e) => block(e, e.findings))) : h("p", { class: "empty" }, "None recorded."),
    h("div", { class: "section-h" }, h("h2", {}, `Notes and unverified parts (${all.reduce((a, e) => a + e.notes.length, 0)})`)),
    h("div", { class: "qa" }, ...all.filter((e) => e.notes.length).map((e) => block(e, e.notes))),
  );
}

const CURIOSITY_LABELS: Record<Curiosity["category"], string> = { exploit: "Exploit", bug: "Bug", dead: "Dead", odd: "Odd" };
const CURIOSITY_TAGS: Record<Curiosity["category"], string> = { exploit: "tag gold", bug: "tag seal", dead: "tag", odd: "tag teal" };
const BASIS_TEXT: Record<Curiosity["basis"], string> = {
  native: "read in the shipped program's code",
  source: "byte-verified C source",
  observed: "seen in a recorded game",
};
let curiosities: Curiosity[] | undefined;

async function loadCuriosities(): Promise<Curiosity[]> {
  curiosities ??= await getJson<Curiosity[]>("data/curiosities.json");
  return curiosities;
}

const machinesOf = (c: Curiosity): string[] => [c.machine, ...(c.machines ?? [])];

function curiosityCard(c: Curiosity): HTMLElement {
  const links = machinesOf(c).flatMap((id, i) => {
    const el = h("a", { href: `#/m/${id}` }, byId.get(id)?.title ?? id);
    return i ? [", ", el] : [el];
  });
  return h(
    "section",
    { class: "curio" },
    h("h3", {}, c.title, " ", h("span", { class: CURIOSITY_TAGS[c.category] }, CURIOSITY_LABELS[c.category])),
    h("p", {}, c.text),
    h(
      "dl",
      { class: "kv" },
      h("dt", {}, "Machine"), h("dd", {}, ...links),
      h("dt", {}, "Evidence"), h("dd", {}, ...c.evidence.flatMap((e, i) => (i ? [" · ", h("code", {}, e)] : [h("code", {}, e)]))),
      h("dt", {}, "Basis"), h("dd", {}, BASIS_TEXT[c.basis]),
    ),
  );
}

async function viewCuriosities(): Promise<void> {
  const all = await loadCuriosities();
  const list = h("div", { class: "qa" });
  const chips = h("div", { class: "chips", role: "group", "aria-label": "Filter by category" });
  const show = (cat: string): void => {
    list.replaceChildren(...all.filter((c) => cat === "all" || c.category === cat).map(curiosityCard));
    for (const b of chips.querySelectorAll("button")) b.setAttribute("aria-pressed", String(b.dataset.cat === cat));
  };
  const chip = (cat: string, text: string, n: number): HTMLElement => {
    const b = h("button", { class: "chip", type: "button", onclick: () => show(cat) }, text, h("b", {}, String(n)));
    b.dataset.cat = cat;
    return b;
  };
  chips.append(chip("all", "All", all.length));
  for (const [cat, text] of Object.entries(CURIOSITY_LABELS)) {
    const n = all.filter((c) => c.category === cat).length;
    if (n) chips.append(chip(cat, text, n));
  }
  page(
    h("div", { class: "crumbs" }, h("a", { href: "#/" }, "Atlas"), h("span", {}, "Curiosities")),
    h("div", { class: "page-h" }, h("h1", {}, "Curiosities")),
    h(
      "p",
      { class: "empty", style: "max-width:80ch;margin-bottom:18px" },
      "Funny, strange, dead or broken things found in the game code while building the atlas, and logic bugs a player can use. Every entry cites the code that shows it. Exploits name only the steps the code shows; none was tried in a running game unless its basis says so.",
    ),
    chips,
    all.length ? list : h("p", { class: "empty" }, "None recorded yet."),
  );
  show("all");
}

async function viewGlossary(): Promise<void> {
  const terms = await getJson<{ term: string; meaning: string }[]>("data/glossary.json");
  page(
    h("div", { class: "crumbs" }, h("a", { href: "#/" }, "Atlas"), h("span", {}, "Glossary")),
    h("div", { class: "page-h" }, h("h1", {}, "Glossary")),
    h("p", { class: "empty", style: "max-width:80ch;margin-bottom:22px" }, "German game terms kept as the code spells them in state, event and function names."),
    terms.length ? h("dl", { class: "gloss" }, ...terms.flatMap((t) => [h("dt", {}, t.term), h("dd", {}, t.meaning)])) : h("p", { class: "empty" }, "No terms recorded yet."),
  );
}

function notFound(): void {
  page(h("div", { class: "hero" }, h("h1", {}, "Not in the atlas"), h("p", {}, "That page does not exist. Use the tree or the search box."), h("p", {}, h("a", { href: "#/" }, "Back to the atlas"))));
}

// ---------- machine view and simulator ----------

type View = { x: number; y: number; w: number; h: number };

async function viewMachine(id: string, query: URLSearchParams): Promise<void> {
  const entry = byId.get(id);
  if (!entry) {
    notFound();
    return;
  }
  const [m, svgText, cov, curios] = await Promise.all([
    getJson<Machine>(`data/m/${id}.json`),
    fetch(`svg/${id}.svg`).then((r) => r.text()),
    loadCoverage(),
    loadCuriosities(),
  ]);
  const ownCurios = curios.filter((c) => machinesOf(c).includes(id));
  if (!location.hash.startsWith(`#/m/${id}`)) return;
  const sim = new Sim(m);
  const stateById = new Map(m.states.map((s) => [s.id, s]));
  const label = (sid: string): string => (sid === "*" ? "any state" : (stateById.get(sid)?.label ?? sid));
  const eventLabel = (eid: string | undefined): string => (eid ? (m.events.find((e) => e.id === eid)?.label ?? eid) : "automatic");

  type Snap = { state: string; env: Record<string, number>; visited: string[]; log: number };
  type LogItem = { step?: Step; error?: string; n: number };
  let visited = new Set<string>([sim.state]);
  let history: Snap[] = [];
  let log: LogItem[] = [];
  let counter = 0;
  let lastTaken = -1;
  let selState: string | null = null;
  let selEdge: number | null = null;
  let timer: number | undefined;
  let changed = new Set<string>();
  const startState = query.get("s");
  if (startState && stateById.has(startState)) {
    sim.state = startState;
    visited = new Set([startState]);
  }
  for (const pair of (query.get("v") ?? "").split(",")) {
    const [name, value] = pair.split(":");
    if (name in sim.env && /^-?\d+$/.test(value ?? "")) sim.env[name] = Number(value) | 0;
  }

  // --- diagram ---
  const doc = new DOMParser().parseFromString(svgText, "image/svg+xml");
  const svg = document.importNode(doc.documentElement, true) as unknown as SVGSVGElement;
  svg.removeAttribute("width");
  svg.removeAttribute("height");
  const body = (svg.getAttribute("data-body") ?? "0 0 100 100").split(" ").map(Number);
  const home: View = { x: body[0], y: body[1], w: body[2], h: body[3] };
  let view: View = { ...home };
  const canvas = h("div", { class: "canvas sim-on" });
  canvas.append(svg as unknown as Node);
  const applyView = (): void => svg.setAttribute("viewBox", `${view.x} ${view.y} ${view.w} ${view.h}`);
  // Controls and hint float over the bottom of the canvas; the diagram stays above them.
  const FOOT = 56;
  const setScale = (k: number, cx: number, cy: number): void => {
    const r = canvas.getBoundingClientRect();
    const w = r.width / k;
    const hh = r.height / k;
    view = { x: cx - w / 2, y: cy - hh / 2 + FOOT / 2 / k, w, h: hh };
    applyView();
  };
  const fitScale = (): number => {
    const r = canvas.getBoundingClientRect();
    // Do not blow small machines up past 1.4x.
    return Math.min(1.4, r.width / home.w, Math.max(r.height - FOOT, 80) / home.h);
  };
  const fit = (): void => setScale(fitScale(), home.x + home.w / 2, home.y + home.h / 2);
  // A diagram too large to read as a whole opens at reading size on its current state.
  const READABLE = 0.6;
  const openView = (): void => {
    const c = fitScale() < READABLE ? centerOf(sim.state) : null;
    if (!c) {
      fit();
      return;
    }
    const r = canvas.getBoundingClientRect();
    const w = r.width / 0.8;
    const hh = (r.height - FOOT) / 0.8;
    const clamp = (at: number, start: number, size: number, span: number): number => (size <= span ? start + size / 2 : Math.min(Math.max(at, start + span / 2), start + size - span / 2));
    setScale(0.8, clamp(c.x, home.x, home.w, w), clamp(c.y, home.y, home.h, hh));
  };
  const zoom = (f: number, cx = 0.5, cy = 0.5): void => {
    const w = Math.min(Math.max(view.w * f, 120), Math.max(home.w, home.h) * 6);
    const k = w / view.w;
    view = { x: view.x + view.w * cx * (1 - k), y: view.y + view.h * cy * (1 - k), w, h: view.h * k };
    applyView();
  };
  canvas.addEventListener(
    "wheel",
    (ev) => {
      ev.preventDefault();
      const r = canvas.getBoundingClientRect();
      zoom(ev.deltaY > 0 ? 1.12 : 0.89, (ev.clientX - r.left) / r.width, (ev.clientY - r.top) / r.height);
    },
    { passive: false },
  );
  let drag: { x: number; y: number; moved: boolean } | null = null;
  canvas.addEventListener("pointerdown", (ev) => {
    drag = { x: ev.clientX, y: ev.clientY, moved: false };
  });
  canvas.addEventListener("pointermove", (ev) => {
    if (!drag) return;
    const dx = ev.clientX - drag.x;
    const dy = ev.clientY - drag.y;
    if (!drag.moved && Math.hypot(dx, dy) < 4) return;
    if (!drag.moved) {
      drag.moved = true;
      canvas.classList.add("drag");
      canvas.setPointerCapture(ev.pointerId);
    }
    const r = canvas.getBoundingClientRect();
    view.x -= (dx * view.w) / r.width;
    view.y -= (dy * view.h) / r.height;
    drag.x = ev.clientX;
    drag.y = ev.clientY;
    applyView();
  });
  const endDrag = (): void => {
    canvas.classList.remove("drag");
    // Keep `moved` readable by the click handler that follows pointerup.
    setTimeout(() => {
      drag = null;
    }, 0);
  };
  canvas.addEventListener("pointerup", endDrag);
  canvas.addEventListener("pointercancel", endDrag);
  canvas.addEventListener("click", (ev) => {
    if (drag?.moved) return;
    const t = ev.target as Element;
    const st = t.closest(".fa-state");
    const ed = t.closest(".fa-edge[data-i]");
    if (st) select(st.getAttribute("data-id"), null);
    else if (ed) select(null, Number(ed.getAttribute("data-i")));
    else select(null, null);
  });
  canvas.addEventListener("dblclick", (ev) => {
    const st = (ev.target as Element).closest(".fa-state");
    const child = st?.getAttribute("data-child");
    if (child && byId.has(child)) location.hash = `#/m/${child}`;
  });
  for (const g of svg.querySelectorAll(".fa-state")) {
    g.setAttribute("tabindex", "0");
    g.setAttribute("role", "button");
    g.setAttribute("aria-label", `State ${label(g.getAttribute("data-id") as string)}`);
    g.addEventListener("keydown", (ev) => {
      if ((ev as KeyboardEvent).key === "Enter" || (ev as KeyboardEvent).key === " ") {
        ev.preventDefault();
        select(g.getAttribute("data-id"), null);
      }
    });
  }
  const centerOf = (sid: string): { x: number; y: number } | null => {
    const g = svg.querySelector(`.fa-state[data-id="${CSS.escape(sid)}"]`) as SVGGraphicsElement | null;
    if (!g) return null;
    const b = g.getBBox();
    const tr = (svg.querySelector(".fa-body") as SVGGElement).transform.baseVal.consolidate()?.matrix;
    return { x: b.x + b.width / 2 + (tr?.e ?? 0), y: b.y + b.height / 2 + (tr?.f ?? 0) };
  };
  const centerOn = (sid: string): void => {
    const c = centerOf(sid);
    if (!c) return;
    const { x: cx, y: cy } = c;
    const pad = 40;
    if (cx < view.x + pad || cx > view.x + view.w - pad || cy < view.y + pad || cy > view.y + view.h - pad) {
      view.x = cx - view.w / 2;
      view.y = cy - view.h / 2;
      applyView();
    }
  };

  // --- simulator actions ---
  const snap = (): Snap => ({ state: sim.state, env: { ...sim.env }, visited: [...visited], log: log.length });
  const stop = (): void => {
    if (timer !== undefined) clearInterval(timer);
    timer = undefined;
  };
  const record = (before: Record<string, number>): void => {
    changed = new Set(Object.keys(sim.env).filter((k) => sim.env[k] !== before[k]));
  };
  const fire = (event: string | undefined): boolean => {
    const before = { ...sim.env };
    const s = snap();
    const res = sim.fire(event);
    if (res.steps.length) history.push(s);
    for (const st of res.steps) {
      log.unshift({ step: st, n: ++counter });
      visited.add(st.to);
      lastTaken = st.index;
    }
    if (res.error) log.unshift({ error: res.error, n: ++counter });
    record(before);
    selState = null;
    selEdge = null;
    update();
    centerOn(sim.state);
    return res.steps.length > 0;
  };
  const undo = (): void => {
    const s = history.pop();
    if (!s) return;
    stop();
    const before = { ...sim.env };
    sim.state = s.state;
    sim.env = { ...s.env };
    visited = new Set(s.visited);
    log = log.slice(log.length - s.log);
    lastTaken = -1;
    record(before);
    update();
  };
  const reset = (): void => {
    stop();
    sim.reset();
    visited = new Set([sim.state]);
    history = [];
    log = [];
    counter = 0;
    lastTaken = -1;
    changed = new Set();
    selState = null;
    selEdge = null;
    update();
  };
  const jump = (sid: string): void => {
    stop();
    history.push(snap());
    sim.state = sid;
    visited.add(sid);
    lastTaken = -1;
    log.unshift({ error: `Jumped to ${label(sid)}`, n: ++counter });
    update();
  };
  const run = (): void => {
    if (timer !== undefined) {
      stop();
      update();
      return;
    }
    const tick = (): void => {
      const next = sim.enabled(undefined) >= 0 ? undefined : sim.availableEvents().find((e) => e.enabled)?.id;
      if ((next === undefined && sim.enabled(undefined) < 0) || !fire(next) || counter > 400) {
        stop();
        update();
      }
    };
    timer = window.setInterval(tick, 650);
    tick();
    update();
  };
  const share = (): void => {
    const vars = m.variables.filter((v) => sim.env[v.name] !== v.init).map((v) => `${v.name}:${sim.env[v.name]}`);
    const qs = new URLSearchParams({ s: sim.state, ...(vars.length ? { v: vars.join(",") } : {}) });
    const url = `${location.origin}${location.pathname}#/m/${m.id}?${qs}`;
    navigator.clipboard?.writeText(url).then(
      () => toast("Link copied"),
      () => toast(url),
    );
  };
  const select = (sid: string | null, edge: number | null): void => {
    selState = sid;
    selEdge = edge;
    if (sid || edge !== null) setTab("sim");
    update();
  };

  // --- panel ---
  const pane = h("div", { class: "pane", role: "tabpanel" });
  let tab: "sim" | "details" | "table" = "sim";
  const tabButtons = (["sim", "details", "table"] as const).map((t) =>
    h("button", { type: "button", role: "tab", "data-tab": t, onclick: () => setTab(t) }, t === "sim" ? "Simulate" : t === "details" ? "Details" : "Transitions"),
  );
  const setTab = (t: typeof tab): void => {
    if (tab === t) return;
    tab = t;
    update();
  };

  const transitionCard = (t: Transition, i: number): HTMLElement => {
    const canFire = sim.enabled(t.event) === i;
    return h(
      "div",
      { class: "sel" },
      h("span", { class: "eyebrow" }, `Transition ${i}`),
      h("b", {}, `${label(t.from)} → ${label(t.to)}`),
      t.doc ? h("p", {}, t.doc) : null,
      h(
        "dl",
        { class: "kv" },
        h("dt", {}, "Event"), h("dd", {}, eventLabel(t.event)),
        t.guard ? h("dt", {}, "Guard") : null, t.guard ? h("dd", {}, h("code", {}, t.guard)) : null,
        t.actions?.length ? h("dt", {}, "Actions") : null, t.actions?.length ? h("dd", {}, h("code", {}, t.actions.join("; "))) : null,
        t.calls?.length ? h("dt", {}, "Calls") : null, t.calls?.length ? h("dd", {}, h("code", {}, ...fnLinks(t.calls, m.id))) : null,
        t.returns ? h("dt", {}, "Returns") : null, t.returns ? h("dd", {}, h("code", {}, t.returns)) : null,
        t.src ? h("dt", {}, "Source") : null, t.src ? h("dd", {}, h("code", {}, t.src)) : null,
      ),
      h("div", { class: "controls" }, h("button", { class: "btn primary", type: "button", disabled: !canFire, onclick: () => fire(t.event) }, canFire ? "Fire this transition" : "Not enabled now")),
    );
  };

  // Shortest transition path between two states, ignoring guards.
  const pathTo = (target: string): number[] | null => {
    if (target === sim.state) return [];
    const prev = new Map<string, { from: string; i: number }>();
    const queue = [sim.state];
    const seen = new Set(queue);
    while (queue.length) {
      const cur = queue.shift() as string;
      if (stateById.get(cur)?.kind === "final") continue;
      for (let i = 0; i < m.transitions.length; i++) {
        const t = m.transitions[i];
        if (t.to === "*" || (t.from !== cur && t.from !== "*") || seen.has(t.to)) continue;
        seen.add(t.to);
        prev.set(t.to, { from: cur, i });
        if (t.to === target) {
          const out: number[] = [];
          for (let at = target; at !== sim.state; at = (prev.get(at) as { from: string }).from) out.unshift((prev.get(at) as { i: number }).i);
          return out;
        }
        queue.push(t.to);
      }
    }
    return null;
  };

  const stateCard = (s: State): HTMLElement => {
    const path = pathTo(s.id);
    return h(
      "div",
      { class: "sel" },
      h("span", { class: "eyebrow" }, "Selected state"),
      h("b", {}, s.label),
      s.doc ? h("p", {}, s.doc) : null,
      path === null
        ? h("p", {}, "Not reachable from the current state.")
        : path.length
          ? h("div", {}, h("span", { class: "eyebrow" }, `How to get here: ${path.length} step${path.length > 1 ? "s" : ""} (guards not checked)`), h("ol", { class: "path" }, ...path.map((i) => h("li", {}, `${eventLabel(m.transitions[i].event)} → ${label(m.transitions[i].to)}`))))
          : null,
      h(
        "dl",
        { class: "kv" },
        s.value !== undefined ? h("dt", {}, "Value") : null, s.value !== undefined ? h("dd", {}, h("code", {}, s.value)) : null,
        s.entry?.length ? h("dt", {}, "On entry") : null, s.entry?.length ? h("dd", {}, h("code", {}, s.entry.join("; "))) : null,
        h("dt", {}, "Arcs"), h("dd", {}, `${m.transitions.filter((t) => t.to === s.id).length} in, ${m.transitions.filter((t) => t.from === s.id).length} out`),
      ),
      h(
        "div",
        { class: "controls" },
        h("button", { class: "btn", type: "button", disabled: sim.state === s.id, onclick: () => jump(s.id) }, "Make current"),
        s.machine && byId.has(s.machine) ? h("a", { class: "btn primary", href: `#/m/${s.machine}` }, "Open sub-machine") : null,
      ),
    );
  };

  const varEditor = (name: string): HTMLElement => {
    const v = m.variables.find((x) => x.name === name) as Machine["variables"][number];
    const set = (n: number): void => {
      if (!Number.isFinite(n)) return;
      const before = { ...sim.env };
      sim.env[name] = n | 0;
      record(before);
      update();
    };
    let input: HTMLElement;
    if (v.type === "bool") {
      input = h("input", { type: "checkbox", class: "switch", id: `v-${name}`, onchange: (e) => set((e.target as HTMLInputElement).checked ? 1 : 0) });
      (input as HTMLInputElement).checked = sim.env[name] !== 0;
    } else if (v.values) {
      const keys = Object.keys(v.values);
      if (!keys.includes(String(sim.env[name]))) keys.push(String(sim.env[name]));
      input = h("select", { id: `v-${name}`, onchange: (e) => set(Number((e.target as HTMLSelectElement).value)) }, ...keys.map((k) => h("option", { value: k, selected: Number(k) === sim.env[name] }, `${k}  ${v.values?.[k] ?? ""}`)));
    } else {
      input = h("input", { type: "number", id: `v-${name}`, value: sim.env[name], min: v.min, max: v.max, step: 1, onchange: (e) => set(Number((e.target as HTMLInputElement).value)) });
    }
    return h("div", { class: `var${changed.has(name) ? " flash" : ""}` }, h("label", { for: `v-${name}`, title: name }, name), input, v.doc ? h("small", {}, v.doc) : null);
  };

  const simPane = (): Child[] => {
    const cur = stateById.get(sim.state) as State;
    const events = sim.availableEvents();
    const auto = sim.enabled(undefined);
    const out: Child[] = [];
    out.push(
      h(
        "div",
        { class: "now", "aria-live": "polite" },
        h("span", { class: "eyebrow" }, cur.kind === "final" ? "Final state" : "Current state"),
        h("b", {}, cur.label),
        cur.doc ? h("p", {}, cur.doc) : null,
        h(
          "div",
          { class: "row" },
          cur.value !== undefined ? h("span", { class: "tag gold" }, `value ${cur.value}`) : null,
          cur.machine && byId.has(cur.machine) ? h("a", { class: "btn", href: `#/m/${cur.machine}` }, "Open sub-machine") : null,
        ),
      ),
    );
    out.push(
      h(
        "div",
        { class: "controls" },
        h("button", { class: "btn primary", type: "button", onclick: run, disabled: !events.some((e) => e.enabled) && auto < 0 && timer === undefined }, timer !== undefined ? "Pause" : "Run"),
        h("button", { class: "btn", type: "button", onclick: undo, disabled: !history.length }, "Undo"),
        h("button", { class: "btn", type: "button", onclick: reset }, "Reset"),
        h("button", { class: "btn", type: "button", onclick: share, title: "Copy a link to this state and these variable values" }, "Copy link"),
      ),
    );
    const picked = selState ? stateById.get(selState) : undefined;
    if (picked) out.push(stateCard(picked));
    if (selEdge !== null && m.transitions[selEdge]) out.push(transitionCard(m.transitions[selEdge], selEdge));

    const evBox = h("div", { class: "events" });
    if (auto >= 0) {
      const t = m.transitions[auto];
      evBox.append(h("button", { class: "event", type: "button", onclick: () => fire(undefined) }, "Continue (automatic)", h("span", { class: "to" }, `→ ${label(t.to)}`), t.guard ? h("small", {}, h("code", {}, t.guard)) : null));
    }
    for (const ev of events) {
      const i = sim.enabled(ev.id);
      const def = m.events.find((e) => e.id === ev.id);
      if (i >= 0) {
        const t = m.transitions[i];
        evBox.append(h("button", { class: "event", type: "button", onclick: () => fire(ev.id), title: def?.doc }, def?.label ?? ev.id, h("span", { class: "to" }, `→ ${label(t.to)}`), t.doc ? h("small", {}, t.doc) : null, t.guard ? h("small", {}, h("code", {}, `[${t.guard}]`)) : null));
      } else {
        const guards = m.transitions.filter((t) => t.event === ev.id && (t.from === sim.state || t.from === "*")).map((t) => t.guard ?? "true");
        evBox.append(h("button", { class: "event", type: "button", disabled: true }, def?.label ?? ev.id, h("span", { class: "to" }, "blocked"), h("small", {}, "Needs ", h("code", {}, guards.join("  or  ")))));
      }
    }
    if (!evBox.children.length) evBox.append(h("p", { class: "empty" }, cur.kind === "final" ? "This is a final state. Reset, undo, or jump to another state." : "No event leaves this state. Reset, undo, or click a state and make it current."));
    out.push(h("section", {}, h("h3", {}, "Events"), evBox));

    if (m.variables.length) {
      const box = h("div", { class: "vars" });
      for (const role of ["input", "internal", "output"] as const) {
        const vs = m.variables.filter((v) => v.role === role);
        if (!vs.length) continue;
        box.append(h("div", { class: "role" }, role === "input" ? "Inputs" : role === "internal" ? "Internal state" : "Outputs"), ...vs.map((v) => varEditor(v.name)));
      }
      out.push(h("section", {}, h("h3", {}, "Variables"), box));
    }

    const list = h("ol", { class: "log" });
    for (const item of log.slice(0, 200)) {
      if (item.error) {
        list.append(h("li", { class: "err" }, item.error));
        continue;
      }
      const st = item.step as Step;
      const t = st.transition;
      const li = h(
        "li",
        { onclick: () => select(null, st.index) },
        h("div", { class: "hd" }, h("b", {}, `${label(st.from)} → ${label(st.to)}`), h("i", {}, `#${item.n} ${st.auto ? "auto" : (t.event ?? "")}`)),
        t.doc ? h("p", {}, t.doc) : null,
        t.guard ? h("code", {}, `[${t.guard}]`) : null,
        t.actions?.length ? h("code", {}, t.actions.join("; ")) : null,
        t.calls?.length ? h("code", { class: "calls" }, "calls ", ...fnLinks(t.calls, m.id)) : null,
        t.returns ? h("code", {}, `returns ${t.returns}`) : null,
      );
      list.append(li);
    }
    out.push(h("section", {}, h("h3", {}, "Trace", h("span", {}, log.length ? `${log.length} entries` : "")), log.length ? list : h("p", { class: "empty" }, "Fire an event to start the trace.")));
    return out;
  };

  const detailsPane = (): Child[] => {
    const parent = m.parent ? byId.get(m.parent) : undefined;
    const ch = childrenOf(m.id);
    return [
      h(
        "dl",
        { class: "kv" },
        h("dt", {}, "Kind"), h("dd", {}, m.kind),
        h("dt", {}, "Level"), h("dd", {}, `${m.level} (${LEVELS[m.level]})`),
        h("dt", {}, "Slice"), h("dd", {}, h("a", { href: `#/s/${m.subsystem}` }, m.subsystem)),
        m.stateVar ? h("dt", {}, "State variable") : null, m.stateVar ? h("dd", {}, h("code", {}, m.stateVar)) : null,
        parent ? h("dt", {}, "Parent") : null, parent ? h("dd", {}, h("a", { href: `#/m/${parent.id}` }, parent.title)) : null,
        h("dt", {}, "Markdown page"), h("dd", {}, h("a", { href: `${REPO}docs/statemachines/machines/${m.subsystem}/${m.id}.md`, rel: "noopener" }, `${m.id}.md`)),
        h("dt", {}, "Export"),
        h(
          "dd",
          { class: "controls" },
          h("a", { class: "btn", href: `data/m/${m.id}.json`, download: `${m.id}.json` }, "JSON"),
          h("a", { class: "btn", href: `svg/${m.id}.svg`, download: `${m.id}.svg` }, "SVG"),
          h("button", { class: "btn", type: "button", onclick: () => navigator.clipboard?.writeText(mermaidOf(m)).then(() => toast("Mermaid copied"), () => toast("Clipboard unavailable")) }, "Copy Mermaid"),
        ),
      ),
      h(
        "section",
        {},
        h("h3", {}, "Sources"),
        h(
          "table",
          { class: "tbl" },
          h("thead", {}, h("tr", {}, h("th", {}, "Function"), h("th", {}, "Evidence"), h("th", {}, "Bytes"))),
          h(
            "tbody",
            {},
            ...m.sources.map((s) =>
              h(
                "tr",
                {},
                h("td", {}, s.file ? h("a", { href: REPO + s.file, rel: "noopener" }, h("code", {}, s.function)) : h("code", {}, s.function), s.va ? h("div", { class: "mono", style: "color:var(--muted)" }, `${s.module ?? ""} ${s.va}`) : null),
                h("td", {}, s.basis === "native" ? "native" : "C source"),
                h("td", {}, cov.status[s.function] ?? ""),
              ),
            ),
          ),
        ),
      ),
      ch.length ? h("section", {}, h("h3", {}, "Sub-machines"), machineList(ch)) : null,
      m.events.length
        ? h("section", {}, h("h3", {}, "Events"), h("dl", { class: "kv" }, ...m.events.flatMap((e) => [h("dt", {}, h("code", {}, e.id)), h("dd", {}, e.doc ? `${e.label}. ${e.doc}` : e.label)])))
        : null,
      m.findings?.length ? h("section", {}, h("h3", {}, "Findings: native code differs from the recovered C"), h("ul", { class: "notes" }, ...m.findings.map((n) => h("li", {}, n)))) : null,
      m.notes?.length ? h("section", {}, h("h3", {}, "Notes and unverified parts"), h("ul", { class: "notes" }, ...m.notes.map((n) => h("li", {}, n)))) : null,
    ];
  };

  const tablePane = (): Child[] => [
    h(
      "table",
      { class: "tbl" },
      h("thead", {}, h("tr", {}, h("th", {}, "#"), h("th", {}, "From → To"), h("th", {}, "Event, guard, meaning"))),
      h(
        "tbody",
        {},
        ...m.transitions.map((t, i) =>
          h(
            "tr",
            { class: `click${selEdge === i ? " on" : ""}`, onclick: () => select(null, i) },
            h("td", {}, String(i)),
            h("td", {}, `${label(t.from)} → ${label(t.to)}`),
            h("td", {}, eventLabel(t.event), t.guard ? h("div", {}, h("code", {}, `[${t.guard}]`)) : null, t.doc ? h("div", { style: "color:var(--ink-2)" }, t.doc) : null),
          ),
        ),
      ),
    ),
  ];

  function update(): void {
    for (const g of svg.querySelectorAll(".fa-state")) {
      const sid = g.getAttribute("data-id") as string;
      g.classList.toggle("is-current", sid === sim.state);
      g.classList.toggle("is-visited", visited.has(sid) && sid !== sim.state);
      g.classList.toggle("is-selected", sid === selState);
    }
    const path = (selState ? pathTo(selState) : null) ?? [];
    const enabled = new Set<number>();
    const auto = sim.enabled(undefined);
    if (auto >= 0) enabled.add(auto);
    for (const ev of sim.availableEvents()) {
      const i = sim.enabled(ev.id);
      if (i >= 0) enabled.add(i);
    }
    for (const g of svg.querySelectorAll(".fa-edge[data-i]")) {
      const i = Number(g.getAttribute("data-i"));
      const t = m.transitions[i];
      const leaves = t.from === sim.state || (t.from === "*" && !sim.isFinal());
      g.classList.toggle("is-enabled", enabled.has(i));
      g.classList.toggle("is-blocked", leaves && !enabled.has(i));
      g.classList.toggle("is-taken", i === lastTaken);
      g.classList.toggle("is-selected", i === selEdge);
      g.classList.toggle("is-path", path.includes(i));
    }
    for (const b of tabButtons) b.setAttribute("aria-selected", String(b.getAttribute("data-tab") === tab));
    const scroll = pane.scrollTop;
    pane.replaceChildren(...((tab === "sim" ? simPane() : tab === "details" ? detailsPane() : tablePane()).filter(Boolean) as Node[]));
    pane.scrollTop = scroll;
    changed = new Set();
  }

  // --- assemble ---
  const chain: Entry[] = [];
  for (let p = entry.parent ? byId.get(entry.parent) : undefined; p; p = p.parent ? byId.get(p.parent) : undefined) chain.unshift(p);
  const head = h(
    "div",
    { class: "mhead" },
    h("div", { class: "crumbs" }, h("a", { href: "#/" }, "Atlas"), h("span", {}, h("a", { href: `#/s/${m.subsystem}` }, m.subsystem)), ...chain.map((c) => h("span", {}, h("a", { href: `#/m/${c.id}` }, c.title)))),
    h(
      "div",
      { class: "mtitle" },
      h("h1", {}, m.title),
      h("a", { class: "btn", href: `#/graph?focus=${encodeURIComponent(m.id)}`, title: "Inspect this machine's callers, callees, and neighborhood in the knowledge graph" }, "View in graph"),
    ),
    h(
      "div",
      { class: "mmeta" },
      h("span", {}, [m.kind, `level ${m.level}, ${LEVELS[m.level].toLowerCase()}`, plural(m.states.length, "state"), plural(m.transitions.length, "transition")].join(" · ")),
      entry.reviewed ? h("span", { class: "tag teal", title: "A second reader compared every transition with the code" }, "reviewed") : entry.reviewed === false ? h("span", { class: "tag", title: "No second reader has compared this machine with the code yet" }, "not yet reviewed") : null,
      m.sources.some((s) => s.basis === "native") ? h("span", { class: "tag teal", title: "Parts were read from native disassembly" }, "native evidence") : null,
    ),
    h("p", {}, m.summary),
    ownCurios.length
      ? h(
          "details",
          { class: "curios", ontoggle: () => openView() },
          h("summary", {}, `Curiosities (${ownCurios.length})`),
          h("ul", { class: "notes" }, ...ownCurios.map((c) => h("li", {}, h("b", {}, c.title), " ", h("span", { class: CURIOSITY_TAGS[c.category] }, CURIOSITY_LABELS[c.category]), " ", c.text))),
          h("a", { href: "#/curiosities" }, "All curiosities"),
        )
      : null,
  );
  canvas.append(
    h("div", { class: "hint" }, "Drag to pan · scroll to zoom · click a state or arc · double-click a sub-machine"),
    h(
      "div",
      { class: "zoom" },
      h("button", { class: "btn icon", type: "button", "aria-label": "Zoom in", onclick: () => zoom(0.8) }, "+"),
      h("button", { class: "btn icon", type: "button", "aria-label": "Zoom out", onclick: () => zoom(1.25) }, "−"),
      h("button", { class: "btn", type: "button", onclick: fit }, "Fit"),
    ),
  );
  main.replaceChildren(h("div", { class: "machine" }, h("div", { class: "stage" }, head, canvas), h("aside", { class: "panel", "aria-label": "Simulator" }, h("div", { class: "tabs", role: "tablist" }, ...tabButtons), pane)));
  openView();
  update();
  const onResize = (): void => {
    if (!canvas.isConnected) {
      window.removeEventListener("resize", onResize);
      stop();
      return;
    }
    openView();
  };
  window.addEventListener("resize", onResize);
  window.addEventListener("hashchange", stop, { once: true });
}

// ---------- router ----------

async function route(): Promise<void> {
  cleanupView?.();
  cleanupView = undefined;
  const [path, qs = ""] = location.hash.replace(/^#\/?/, "").split("?");
  const [kind, arg] = path.split("/");
  const pages: Record<string, () => Promise<void>> = { coverage: viewCoverage, functions: viewFunctions, questions: viewQuestions, curiosities: viewCuriosities, glossary: viewGlossary };
  setTreeOpen(false);
  results.hidden = true;
  q.setAttribute("aria-expanded", "false");
  q.removeAttribute("aria-activedescendant");
  for (const a of document.querySelectorAll(".nav a[data-nav]")) a.classList.toggle("on", a.getAttribute("data-nav") === (kind === "graph" || kind in pages ? kind : kind ? "" : "home"));
  document.querySelector(".nav a.on")?.scrollIntoView({ block: "nearest", inline: "center" });
  try {
    if (!kind) {
      markSide(null, null);
      await viewHome();
    } else if (kind === "graph") {
      markSide(null, null);
      await viewGraph(new URLSearchParams(qs));
    } else if (kind === "m" && arg) {
      const id = decodeURIComponent(arg);
      if (byId.has(id)) recordRecentMachine(id);
      markSide(id, null);
      await viewMachine(id, new URLSearchParams(qs));
    } else if (kind === "s" && arg) {
      markSide(null, decodeURIComponent(arg));
      viewSlice(decodeURIComponent(arg));
    } else if (kind in pages) {
      markSide(null, null);
      await pages[kind]();
    } else notFound();
  } catch (err) {
    page(h("div", { class: "hero" }, h("h1", {}, "Could not load this page"), h("p", {}, (err as Error).message)));
  }
  document.title =
    kind === "graph"
      ? "Knowledge Graph · State Machine Atlas"
      : kind === "m" && arg && byId.has(arg)
        ? `${byId.get(arg)?.title} · State Machine Atlas`
        : "The Guild: State Machine Atlas";
}

async function boot(): Promise<void> {
  index = await getJson<Entry[]>("data/index.json");
  for (const e of index) byId.set(e.id, e);
  for (const e of index) if (e.parent) kids.set(e.parent, [...(kids.get(e.parent) ?? []), e]);
  for (const e of [...index].sort((a, b) => b.level - a.level)) for (const f of e.functions) if (!fnMachine.has(f)) fnMachine.set(f, e.id);
  for (const list of kids.values()) list.sort((a, b) => a.level - b.level || a.title.localeCompare(b.title));
  renderSide();
  setupSearch();
  setupPalette({
    entries: () => index,
    loadCuriosities: () => getJson<Curiosity[]>("data/curiosities.json"),
    toggleTree: () => setTreeOpen(!side.classList.contains("open")),
    copyLink: () => {
      navigator.clipboard?.writeText(location.href).then(
        () => toast("Link copied"),
        () => toast("Clipboard unavailable"),
      );
    },
    navigate: (hash) => {
      location.hash = hash;
    },
  });
  document.querySelector(".skip")?.addEventListener("click", (event) => {
    event.preventDefault();
    main.focus();
  });
  compact.addEventListener("change", () => setTreeOpen(false));
  menu.addEventListener("click", () => setTreeOpen(!side.classList.contains("open")));
  main.addEventListener("click", () => setTreeOpen(false));
  document.addEventListener("keydown", (event) => {
    if (event.key === "Escape" && !event.defaultPrevented && side.classList.contains("open")) {
      setTreeOpen(false);
      menu.focus();
    }
  });
  window.addEventListener("hashchange", route);
  await route();
}

boot().catch((err) => {
  main.replaceChildren(h("div", { class: "page" }, h("h1", {}, "Could not load the atlas"), h("p", {}, (err as Error).message)));
});

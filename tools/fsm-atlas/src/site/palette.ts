import type { Curiosity } from "../schema";
import { type Child, KIND_COLORS, h, plural } from "./dom";

export type PaletteEntry = {
  id: string;
  title: string;
  level: number;
  subsystem: string;
  kind: string;
  summary: string;
  states: number;
  transitions: number;
  native: boolean;
  reviewed: boolean | null;
  functions: string[];
};

export type PaletteOptions = {
  entries: () => PaletteEntry[];
  loadCuriosities: () => Promise<Curiosity[]>;
  toggleTree: () => void;
  copyLink: () => void;
  navigate: (hash: string) => void;
};

type Scope = "all" | "machines" | "slices" | "curiosities" | "actions";

type Item = {
  id: string;
  group: string;
  scope: Exclude<Scope, "all">;
  title: string;
  serif?: boolean;
  sub: string;
  matchedFn?: string;
  dot: string;
  meta: string;
  badge?: { text: string; tone: "" | "teal" | "gold" | "seal" };
  machineId?: string;
  run: () => void;
  score: number;
};

const RECENT_KEY = "fsm-atlas:recent-machines";
const MAX_RECENT = 6;
const SCOPES: { id: Scope; label: string }[] = [
  { id: "all", label: "All" },
  { id: "machines", label: "Machines" },
  { id: "slices", label: "Slices" },
  { id: "curiosities", label: "Curiosities" },
  { id: "actions", label: "Actions" },
];

const CURIO_TONE: Record<Curiosity["category"], "gold" | "seal" | "teal"> = {
  bug: "seal",
  exploit: "gold",
  dead: "teal",
  odd: "gold",
};

function readRecent(): string[] {
  try {
    const raw = localStorage.getItem(RECENT_KEY);
    if (!raw) return [];
    const parsed: unknown = JSON.parse(raw);
    return Array.isArray(parsed) ? parsed.filter((x): x is string => typeof x === "string").slice(0, MAX_RECENT) : [];
  } catch {
    return [];
  }
}

export function recordRecentMachine(id: string): void {
  try {
    const next = [id, ...readRecent().filter((x) => x !== id)].slice(0, MAX_RECENT);
    localStorage.setItem(RECENT_KEY, JSON.stringify(next));
  } catch {
    // Ignore storage quota or private browsing errors.
  }
}

function highlight(text: string, terms: string[]): Child[] {
  if (!terms.length) return [text];
  const escaped = terms.map((t) => t.replace(/[.*+?^${}()|[\]\\]/g, "\\$&"));
  const re = new RegExp(`(${escaped.join("|")})`, "ig");
  const parts = text.split(re);
  return parts.filter(Boolean).map((part, i) => (i % 2 === 1 ? h("mark", {}, part) : part));
}

function matchesTerms(hay: string, terms: string[]): boolean {
  return terms.every((t) => hay.includes(t));
}

function searchIcon(): SVGSVGElement {
  const svg = document.createElementNS("http://www.w3.org/2000/svg", "svg");
  svg.setAttribute("viewBox", "0 0 20 20");
  svg.setAttribute("width", "18");
  svg.setAttribute("height", "18");
  svg.setAttribute("fill", "none");
  svg.setAttribute("stroke", "currentColor");
  svg.setAttribute("stroke-width", "1.8");
  svg.setAttribute("stroke-linecap", "round");
  svg.setAttribute("aria-hidden", "true");
  const c = document.createElementNS("http://www.w3.org/2000/svg", "circle");
  c.setAttribute("cx", "9");
  c.setAttribute("cy", "9");
  c.setAttribute("r", "5.5");
  const l = document.createElementNS("http://www.w3.org/2000/svg", "path");
  l.setAttribute("d", "M13.2 13.2 17 17");
  svg.append(c, l);
  return svg;
}

export function setupPalette(opts: PaletteOptions): void {
  const isMac = /mac/i.test(navigator.platform || navigator.userAgent);
  const modLabel = isMac ? "⌘K" : "Ctrl K";

  const trigger = document.getElementById("palette-btn");
  if (trigger) {
    trigger.replaceChildren(h("span", {}, "Command"), h("kbd", {}, modLabel));
    trigger.setAttribute("title", `Open command palette (${modLabel})`);
  }

  let scope: Scope = "all";
  let active = 0;
  let visible: Item[] = [];
  let curiosities: Curiosity[] = [];
  let curiosLoaded = false;
  let prevFocus: HTMLElement | null = null;

  const input = h("input", {
    class: "palette-input",
    type: "text",
    placeholder: "Jump to a machine, C function, slice, curiosity, or action...",
    autocomplete: "off",
    spellcheck: "false",
    role: "combobox",
    "aria-expanded": "true",
    "aria-controls": "palette-list",
    "aria-autocomplete": "list",
  }) as HTMLInputElement;

  const list = h("ul", { class: "palette-list", id: "palette-list", role: "listbox" });
  const tabsBox = h("div", { class: "palette-tabs", role: "group", "aria-label": "Filter results" });

  const escBtn = h("button", { class: "palette-esc", type: "button", "aria-label": "Close command palette" }, "Esc");
  const dialog = h(
    "div",
    { class: "palette-dialog", role: "dialog", "aria-modal": "true", "aria-label": "Command palette" },
    h("div", { class: "palette-head" }, h("span", { class: "palette-icon" }, searchIcon()), input, escBtn),
    tabsBox,
    list,
    h(
      "div",
      { class: "palette-foot" },
      h("span", {}, h("kbd", {}, "↑"), h("kbd", {}, "↓"), "move", h("kbd", {}, "Enter"), "open", h("kbd", {}, "Tab"), "filter"),
      h("span", { class: "palette-graph-hint" }, h("kbd", {}, isMac ? "⌘↩" : "Ctrl+↩"), "open in graph"),
    ),
  );
  const backdrop = h("div", { class: "palette-backdrop", hidden: true }, dialog);
  document.body.append(backdrop);

  const pickSurprise = (): void => {
    const playable = opts.entries().filter((e) => e.states > 1 && e.transitions > 1 && e.level > 0);
    const pool = playable.length ? playable : opts.entries();
    const pick = pool[Math.floor(Math.random() * pool.length)];
    if (pick) opts.navigate(`#/m/${encodeURIComponent(pick.id)}`);
  };

  const buildItems = (query: string): { items: Item[]; counts: Record<Scope, number> } => {
    const terms = query.toLowerCase().trim().split(/\s+/).filter(Boolean);
    const entries = opts.entries();
    const byId = new Map(entries.map((e) => [e.id, e]));
    const all: Item[] = [];

    const actions: Omit<Item, "score" | "scope" | "group">[] = [
      { id: "act:surprise", title: "Surprise me", sub: "Jump to a random playable state machine", dot: "#f8d980", meta: "random", run: pickSurprise },
      { id: "act:graph", title: "Explore knowledge graph", sub: "Interactive node-link map of machines and functions", dot: "#4dff7a", meta: "#/graph", run: () => opts.navigate("#/graph") },
      { id: "act:home", title: "Atlas home", sub: "Overview, statistics, and top-level machines", dot: "#e3b44b", meta: "#/", run: () => opts.navigate("#/") },
      { id: "act:coverage", title: "Coverage report", sub: "Verdict counts across recovered functions", dot: "#3fbf68", meta: "#/coverage", run: () => opts.navigate("#/coverage") },
      { id: "act:functions", title: "Browse functions", sub: "All scanned functions and their rulings", dot: "#7fa2ff", meta: "#/functions", run: () => opts.navigate("#/functions") },
      { id: "act:questions", title: "Open questions", sub: "Notes, findings, and unverified transitions", dot: "#e2554c", meta: "#/questions", run: () => opts.navigate("#/questions") },
      { id: "act:curiosities", title: "Browse curiosities", sub: "Bugs, quirks, and unused game logic", dot: "#c58cff", meta: "#/curiosities", run: () => opts.navigate("#/curiosities") },
      { id: "act:glossary", title: "Glossary", sub: "Domain terms from Europa 1400", dot: "#98a2c6", meta: "#/glossary", run: () => opts.navigate("#/glossary") },
      { id: "act:tree", title: "Toggle machine tree", sub: "Show or hide the subsystem sidebar", dot: "#8f9ac0", meta: "sidebar", run: () => opts.toggleTree() },
      { id: "act:copy", title: "Copy current link", sub: "Copy the URL of the active view", dot: "#e3b44b", meta: "clipboard", run: () => opts.copyLink() },
    ];
    for (const a of actions) {
      const hay = `${a.title} ${a.sub} ${a.meta}`.toLowerCase();
      if (terms.length && !matchesTerms(hay, terms)) continue;
      let score = 5;
      for (const t of terms) if (a.title.toLowerCase().includes(t)) score -= 8;
      all.push({ ...a, group: "Actions", scope: "actions", score });
    }

    if (!terms.length) {
      for (const id of readRecent()) {
        const e = byId.get(id);
        if (!e) continue;
        all.push({
          id: `recent:${e.id}`,
          group: "Recent",
          scope: "machines",
          title: e.title,
          serif: true,
          sub: `${e.subsystem} · ${e.kind} · ${e.summary}`,
          dot: KIND_COLORS[e.kind] ?? "#e3b44b",
          meta: plural(e.states, "state"),
          badge: e.reviewed ? { text: "reviewed", tone: "teal" } : e.native ? { text: "native", tone: "gold" } : undefined,
          machineId: e.id,
          score: -100,
          run: () => opts.navigate(`#/m/${encodeURIComponent(e.id)}`),
        });
      }
    }

    const sliceCounts = new Map<string, number>();
    for (const e of entries) sliceCounts.set(e.subsystem, (sliceCounts.get(e.subsystem) ?? 0) + 1);
    for (const [slice, count] of [...sliceCounts.entries()].sort((a, b) => a[0].localeCompare(b[0]))) {
      const hay = `${slice} slice subsystem`.toLowerCase();
      if (terms.length && !matchesTerms(hay, terms)) continue;
      let score = 15;
      for (const t of terms) if (slice.toLowerCase().includes(t)) score -= 6;
      all.push({
        id: `slice:${slice}`,
        group: "Slices",
        scope: "slices",
        title: slice,
        serif: true,
        sub: `Subsystem overview with ${plural(count, "machine")}`,
        dot: "#e3b44b",
        meta: String(count),
        score,
        run: () => opts.navigate(`#/s/${encodeURIComponent(slice)}`),
      });
    }

    for (const e of entries) {
      const titleLow = e.title.toLowerCase();
      const idLow = e.id.toLowerCase();
      const fnLow = e.functions.map((f) => f.toLowerCase());
      const hay = `${titleLow} ${idLow} ${e.subsystem.toLowerCase()} ${e.kind.toLowerCase()} ${fnLow.join(" ")} ${e.summary.toLowerCase()}`;
      if (terms.length && !matchesTerms(hay, terms)) continue;
      let score = e.level * 2;
      let matchedFn: string | undefined;
      for (const t of terms) {
        if (titleLow === t || idLow === t) score -= 24;
        else if (titleLow.startsWith(t)) score -= 16;
        else if (titleLow.includes(t) || idLow.includes(t)) score -= 11;
        const hitFn = e.functions.find((f) => f.toLowerCase().includes(t));
        if (hitFn && !matchedFn) {
          matchedFn = hitFn;
          score -= 7;
        }
      }
      all.push({
        id: `m:${e.id}`,
        group: "Machines",
        scope: "machines",
        title: e.title,
        serif: true,
        sub: `${e.subsystem} · ${e.kind} · ${e.summary}`,
        matchedFn,
        dot: KIND_COLORS[e.kind] ?? "#e3b44b",
        meta: `${e.states}s / ${e.transitions}t`,
        badge: e.reviewed ? { text: "reviewed", tone: "teal" } : e.native ? { text: "native", tone: "gold" } : undefined,
        machineId: e.id,
        score,
        run: () => opts.navigate(`#/m/${encodeURIComponent(e.id)}`),
      });
    }

    curiosities.forEach((c, idx) => {
      const machines = c.machines ?? [];
      const hay = `${c.title} ${c.category} ${c.text} ${machines.join(" ")}`.toLowerCase();
      if (terms.length && !matchesTerms(hay, terms)) return;
      let score = 20;
      for (const t of terms) if (c.title.toLowerCase().includes(t)) score -= 9;
      const target = machines[0];
      all.push({
        id: `curio:${idx}:${c.title}`,
        group: "Curiosities",
        scope: "curiosities",
        title: c.title,
        sub: c.text,
        dot: c.category === "bug" ? "#e2554c" : c.category === "dead" ? "#4dff7a" : c.category === "exploit" ? "#e3b44b" : "#c58cff",
        meta: c.category,
        badge: { text: c.category, tone: CURIO_TONE[c.category] },
        machineId: target && byId.has(target) ? target : undefined,
        score,
        run: () => opts.navigate(target && byId.has(target) ? `#/m/${encodeURIComponent(target)}` : "#/curiosities"),
      });
    });

    const counts: Record<Scope, number> = { all: 0, machines: 0, slices: 0, curiosities: 0, actions: 0 };
    for (const item of all) {
      if (item.group === "Recent") continue;
      counts[item.scope]++;
      counts.all++;
    }

    const filtered = scope === "all" ? all : all.filter((item) => item.scope === scope);
    const groupOrder = terms.length ? ["Machines", "Actions", "Slices", "Curiosities"] : ["Recent", "Actions", "Slices", "Machines", "Curiosities"];
    const cap = (g: string): number => {
      if (scope !== "all") return 40;
      if (g === "Recent") return MAX_RECENT;
      if (g === "Machines") return terms.length ? 22 : 10;
      if (g === "Actions") return terms.length ? 6 : 6;
      if (g === "Slices") return terms.length ? 6 : 5;
      return terms.length ? 8 : 4;
    };

    const grouped: Item[] = [];
    for (const g of groupOrder) {
      const part = filtered
        .filter((x) => x.group === g)
        .sort((a, b) => a.score - b.score || a.title.localeCompare(b.title))
        .slice(0, cap(g));
      grouped.push(...part);
    }
    return { items: grouped, counts };
  };

  const renderSelection = (): void => {
    const nodes = list.querySelectorAll<HTMLLIElement>(".palette-item");
    nodes.forEach((node, idx) => {
      const on = idx === active;
      node.setAttribute("aria-selected", String(on));
      if (on) {
        input.setAttribute("aria-activedescendant", node.id);
        node.scrollIntoView({ block: "nearest" });
      }
    });
    if (!nodes.length) input.removeAttribute("aria-activedescendant");
  };

  const render = (): void => {
    const terms = input.value.toLowerCase().trim().split(/\s+/).filter(Boolean);
    const { items, counts } = buildItems(input.value);
    visible = items;
    if (active >= visible.length) active = 0;

    tabsBox.replaceChildren(
      ...SCOPES.map((s) =>
        h(
          "button",
          {
            class: "palette-tab",
            type: "button",
            "aria-pressed": String(scope === s.id),
            onclick: () => {
              scope = s.id;
              active = 0;
              render();
              input.focus();
            },
          },
          s.label,
          h("b", {}, String(counts[s.id])),
        ),
      ),
    );

    if (!visible.length) {
      list.replaceChildren(h("li", { class: "palette-empty", role: "presentation" }, "No matching machines, functions, slices, or curiosities."));
      input.removeAttribute("aria-activedescendant");
      return;
    }

    const children: HTMLElement[] = [];
    let lastGroup = "";
    visible.forEach((item, idx) => {
      if (item.group !== lastGroup) {
        lastGroup = item.group;
        children.push(h("li", { class: "palette-group", role: "presentation" }, lastGroup));
      }
      const subKids: Child[] = item.matchedFn ? [h("code", {}, ...highlight(item.matchedFn, terms)), " · ", ...highlight(item.sub, terms)] : highlight(item.sub, terms);
      const metaKids: Child[] = [];
      if (item.badge) metaKids.push(h("span", { class: `palette-badge${item.badge.tone ? ` ${item.badge.tone}` : ""}` }, item.badge.text));
      metaKids.push(item.meta);
      children.push(
        h(
          "li",
          {
            class: "palette-item",
            id: `pal-opt-${idx}`,
            role: "option",
            "aria-selected": String(idx === active),
            onmouseenter: () => {
              active = idx;
              renderSelection();
            },
            onclick: () => {
              close();
              item.run();
            },
          },
          h("span", { class: "palette-dot", style: `background:${item.dot}`, "aria-hidden": "true" }),
          h("span", { class: `palette-title${item.serif ? " serif" : ""}` }, ...highlight(item.title, terms)),
          h("span", { class: "palette-meta" }, ...metaKids),
          h("span", { class: "palette-sub" }, ...subKids),
        ),
      );
    });
    list.replaceChildren(...children);
    renderSelection();
  };

  const open = (): void => {
    if (!backdrop.hidden) return;
    prevFocus = document.activeElement instanceof HTMLElement ? document.activeElement : null;
    backdrop.hidden = false;
    active = 0;
    render();
    input.focus();
    input.select();
    if (!curiosLoaded) {
      curiosLoaded = true;
      opts
        .loadCuriosities()
        .then((data) => {
          curiosities = data;
          if (!backdrop.hidden) render();
        })
        .catch(() => {
          curiosLoaded = false;
        });
    }
  };

  const close = (): void => {
    if (backdrop.hidden) return;
    backdrop.hidden = true;
    prevFocus?.focus();
    prevFocus = null;
  };

  trigger?.addEventListener("click", open);
  escBtn.addEventListener("click", close);
  backdrop.addEventListener("click", (ev) => {
    if (ev.target === backdrop) close();
  });

  input.addEventListener("input", () => {
    active = 0;
    render();
  });

  input.addEventListener("keydown", (ev) => {
    if (ev.key === "ArrowDown" || (ev.ctrlKey && ev.key.toLowerCase() === "n")) {
      if (!visible.length) return;
      ev.preventDefault();
      active = (active + 1) % visible.length;
      renderSelection();
    } else if (ev.key === "ArrowUp" || (ev.ctrlKey && ev.key.toLowerCase() === "p")) {
      if (!visible.length) return;
      ev.preventDefault();
      active = (active - 1 + visible.length) % visible.length;
      renderSelection();
    } else if (ev.key === "Tab") {
      ev.preventDefault();
      const idx = SCOPES.findIndex((s) => s.id === scope);
      scope = SCOPES[(idx + (ev.shiftKey ? SCOPES.length - 1 : 1)) % SCOPES.length].id;
      active = 0;
      render();
    } else if (ev.key === "Enter" && visible[active]) {
      ev.preventDefault();
      const item = visible[active];
      close();
      if ((ev.metaKey || ev.ctrlKey) && item.machineId) opts.navigate(`#/graph?focus=${encodeURIComponent(item.machineId)}`);
      else item.run();
    } else if (ev.key === "Escape") {
      ev.preventDefault();
      if (input.value) {
        input.value = "";
        scope = "all";
        active = 0;
        render();
      } else {
        close();
      }
    }
  });

  document.addEventListener("keydown", (ev) => {
    if ((ev.metaKey || ev.ctrlKey) && ev.key.toLowerCase() === "k") {
      ev.preventDefault();
      if (backdrop.hidden) open();
      else close();
    }
  });
}

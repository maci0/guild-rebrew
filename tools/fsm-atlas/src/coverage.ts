import { readFileSync } from "node:fs";
import { join } from "node:path";
import { ATLAS } from "./cli";
import { nativeVerdicts, unboundFunctions } from "./native";
import { type Candidate, SRC_ROOT, sliceOf } from "./scan";
import type { LedgerRow, Machine } from "./schema";
import { type FunctionRow, type Sources, address } from "./source";
import { THEME, esc } from "./svg";

// Verdict on a function of the C sources, or on a native address without one.
export type Verdict = { name: string; slice: string; verdict: LedgerRow["verdict"] | "twin" | "library" | "unruled"; machine?: string; reason?: string; signals?: string[] };
export type SliceCoverage = {
  slice: string;
  candidates: number;
  ruled: number;
  machines: number;
  states: number;
  transitions: number;
  nativeMachines: number;
  verdicts: Record<string, number>;
};
export type CoverageReport = {
  candidates: number;
  ruled: number;
  unboundNative: number;
  pct: number;
  functions: number;
  machines: number;
  states: number;
  transitions: number;
  transitionsWithSrc: number;
  sourceFunctions: number;
  verifiedFunctions: number;
  nativeFunctions: number;
  reviewable: number;
  reviewed: number;
  slices: SliceCoverage[];
  verdicts: Verdict[];
  status: Record<string, string>;
  // File of each cited function, from its row.
  paths: Record<string, string>;
  errors: string[];
};

const VERDICTS = new Set(["machine", "part-of", "lookup", "stateless"]);
const VERDICT_ORDER = ["machine", "part-of", "twin", "lookup", "stateless", "library", "unruled"] as const;
const byVerdict = (a: Verdict, b: Verdict): number => VERDICT_ORDER.indexOf(a.verdict) - VERDICT_ORDER.indexOf(b.verdict);
const VERIFIED = new Set(["EXACT", "RELOC"]);

// Best byte verdict of each function across editions, GoldTL first.
function statuses(sources: Sources): Map<string, string> {
  const all = Map.groupBy(sources.rows.values(), (row) => row.name);
  const best = (rows: FunctionRow[]): string => (rows.find((r) => r.module === "GOLDTL") ?? rows.find((r) => VERIFIED.has(r.status)) ?? rows[0]).status || "NO_SOURCE";
  return new Map([...all].map(([name, rows]) => [name, best(rows)]));
}

// Hub machines only link to others; they are generated and need no review.
export const isHub = (id: string): boolean => /^(map|game)-|-overview$/.test(id);

// Machines a second reader compared with the code, transition by transition.
export function loadReviewed(): Set<string> {
  return new Set(JSON.parse(readFileSync(join(ATLAS, "reviewed.json"), "utf8")) as string[]);
}

export function computeCoverage(
  scanned: Candidate[],
  rows: LedgerRow[],
  machines: Machine[],
  sources: Sources,
): CoverageReport {
  const errors: string[] = [];
  const ids = new Set(machines.map((m) => m.id));
  const ruled = new Map<string, LedgerRow>();
  // Tables of a data unit can be ruled on as well; they get a cell of their own.
  const tables: Verdict[] = [];
  const names = new Set(scanned.map((c) => c.name));
  for (const r of rows) {
    if (!Array.isArray(r.functions) || !r.functions.length) {
      errors.push(`ledger: a row needs the names of its functions; \`bun run refs\` converts file rows: ${JSON.stringify(r).slice(0, 120)}`);
      continue;
    }
    const at = r.functions[0];
    if (!VERDICTS.has(r.verdict)) errors.push(`ledger: ${at}: unknown verdict ${r.verdict}`);
    else if ((r.verdict === "machine" || r.verdict === "part-of") && !(r.machine && ids.has(r.machine))) errors.push(`ledger: ${at}: machine ${r.machine} does not exist`);
    else if ((r.verdict === "lookup" || r.verdict === "stateless") && !r.reason) errors.push(`ledger: ${at}: ${r.verdict} needs a reason`);
    else {
      for (const name of r.functions) {
        if (ruled.has(name)) errors.push(`ledger: ${name}: ruled twice`);
        ruled.set(name, r);
        if (names.has(name)) continue;
        const table = sources.resolve(name);
        if (table?.path.startsWith(`${SRC_ROOT}/`)) tables.push({ name, slice: sliceOf(table.path, name), verdict: r.verdict, machine: r.machine, reason: r.reason });
        else errors.push(`ledger: ${name}: not in the C sources; run \`bun run refs\` after a rename, or remove it`);
      }
    }
  }
  const verdicts: Verdict[] = scanned.map(({ name, slice, signals }) => {
    const r = ruled.get(name);
    const base = { name, slice, signals: signals.length ? signals : undefined };
    return r ? { ...base, verdict: r.verdict, machine: r.machine, reason: r.reason } : { ...base, verdict: "unruled" };
  });
  const native = nativeVerdicts(unboundFunctions(sources), ids);
  verdicts.push(...tables, ...native.verdicts);
  errors.push(...native.errors);
  const sliceNames = [...new Set([...verdicts.map((f) => f.slice), ...machines.map((m) => m.subsystem)])].sort();
  const slices = sliceNames.map((slice): SliceCoverage => {
    const fs = verdicts.filter((f) => f.slice === slice);
    const ms = machines.filter((m) => m.subsystem === slice);
    const counts: Record<string, number> = {};
    for (const f of fs) counts[f.verdict] = (counts[f.verdict] ?? 0) + 1;
    return {
      slice,
      candidates: fs.length,
      ruled: fs.filter((f) => f.verdict !== "unruled").length,
      machines: ms.length,
      states: ms.reduce((a, m) => a + m.states.length, 0),
      transitions: ms.reduce((a, m) => a + m.transitions.length, 0),
      nativeMachines: ms.filter((m) => m.sources.some((s) => s.basis === "native")).length,
      verdicts: counts,
    };
  });
  const reviewed = loadReviewed();
  for (const id of reviewed) if (!ids.has(id)) errors.push(`reviewed.json: machine ${id} does not exist`);
  const status: Record<string, string> = {};
  const paths: Record<string, string> = {};
  const best = statuses(sources);
  const nativeCited = new Set<string>();
  for (const m of machines) {
    for (const s of m.sources) {
      status[s.function] = best.get(s.function) ?? "UNKNOWN";
      const row = s.module && s.va ? sources.rows.get(address(s.module, s.va)) : undefined;
      if (row && row.name !== s.function) errors.push(`${m.id}: ${s.module} ${s.va} is ${row.name} now, not ${s.function}; run \`bun run refs\``);
      else if (!row && s.basis === "source" && !sources.has(s.function)) errors.push(`${m.id}: source ${s.function} is not in the C sources`);
      const file = row?.file ?? sources.resolve(s.function)?.path;
      if (file) paths[s.function] = file;
      if (s.basis === "native") nativeCited.add(s.function);
    }
  }
  const fnNames = Object.keys(status);
  const count = verdicts.filter((f) => f.verdict !== "unruled").length;
  const transitions = machines.flatMap((m) => m.transitions);
  return {
    candidates: verdicts.length,
    ruled: count,
    unboundNative: native.verdicts.length,
    pct: verdicts.length ? (100 * count) / verdicts.length : 0,
    functions: scanned.length,
    machines: machines.length,
    states: machines.reduce((a, m) => a + m.states.length, 0),
    transitions: transitions.length,
    transitionsWithSrc: transitions.filter((t) => t.src).length,
    sourceFunctions: fnNames.length,
    verifiedFunctions: fnNames.filter((f) => VERIFIED.has(status[f]) && !nativeCited.has(f)).length,
    nativeFunctions: nativeCited.size,
    reviewable: machines.filter((m) => !isHub(m.id)).length,
    reviewed: machines.filter((m) => reviewed.has(m.id)).length,
    slices,
    verdicts,
    status,
    paths,
    errors,
  };
}

const pct = (a: number, b: number): string => (b ? `${((100 * a) / b).toFixed(1)}%` : "n/a");

export function coverageMarkdown(r: CoverageReport): string {
  const unruled = r.verdicts.filter((f) => f.verdict === "unruled");
  const lines = [
    "# State machine coverage",
    "",
    "Generated by `bun run tools/fsm-atlas/src/cli.ts build`. Do not edit.",
    "",
    "![Coverage map](svg/coverage.svg)",
    "",
    "## Measures",
    "",
    "| Measure | Value |",
    "| --- | --- |",
    `| Functions ruled on | ${r.ruled} of ${r.candidates} (${pct(r.ruled, r.candidates)}) |`,
    `| Functions with C source | ${r.functions} |`,
    `| Native functions without C source | ${r.unboundNative} |`,
    `| Machines | ${r.machines} |`,
    `| States | ${r.states} |`,
    `| Transitions | ${r.transitions} |`,
    `| Transitions with a source reference | ${r.transitionsWithSrc} (${pct(r.transitionsWithSrc, r.transitions)}) |`,
    `| Functions cited as machine sources | ${r.sourceFunctions} |`,
    `| Cited from byte-verified C (EXACT or RELOC) | ${r.verifiedFunctions} (${pct(r.verifiedFunctions, r.sourceFunctions)}) |`,
    `| Cited from native disassembly | ${r.nativeFunctions} (${pct(r.nativeFunctions, r.sourceFunctions)}) |`,
    `| Machines independently reviewed | ${r.reviewed} of ${r.reviewable} (${pct(r.reviewed, r.reviewable)}) |`,
    "",
    "Counted are all functions of the C files under `src/Develop/`, the data tables",
    "the ledger names, and every function of a shipped program that has no C source",
    "yet (slice `native`, 16 bytes or longer, outside the linked libraries). One is",
    "ruled on when the",
    "[ledger](coverage/) or the [native ledger](native.json) names its machine,",
    "its counterpart in another edition, or the reason why it has none. The",
    "percentage measures the ledger. It does not prove that each machine is",
    "complete; unverified parts are listed in each machine's notes. A reviewed",
    "machine was compared with the code by a second reader, transition by",
    "transition, and corrected. In the first 75 reviewed, 4 were wrong about",
    "game behaviour.",
    "",
    "## Slices",
    "",
    "| Slice | Machines | States | Transitions | Native evidence | Functions | Ruled | Machine | Part of | Twin | Lookup | Stateless | Library |",
    "| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |",
  ];
  for (const s of r.slices) {
    const v = s.verdicts;
    lines.push(
      `| ${s.machines ? `[${s.slice}](machines/${s.slice}/README.md)` : s.slice} | ${s.machines} | ${s.states} | ${s.transitions} | ${s.nativeMachines} | ${s.candidates} | ${pct(s.ruled, s.candidates)} | ${v.machine ?? 0} | ${v["part-of"] ?? 0} | ${v.twin ?? 0} | ${v.lookup ?? 0} | ${v.stateless ?? 0} | ${v.library ?? 0} |`,
    );
  }
  if (unruled.length) {
    lines.push("", "## Not ruled on", "");
    for (const f of unruled) lines.push(`- \`${f.name}\``);
  }
  return `${lines.join("\n")}\n`;
}

const COLORS: Record<string, string> = {
  machine: THEME.gold,
  "part-of": "#9a7a33",
  twin: "#4f7fd6",
  lookup: "#3fbf68",
  stateless: "#2f3b6e",
  library: "#5b6485",
  unruled: THEME.seal,
};

export function coverageSvg(r: CoverageReport): string {
  const W = 980;
  const cell = 9;
  const gap = 2;
  const perRow = 78;
  const T = THEME;
  const out: string[] = [];
  let y = 150;
  const body: string[] = [];
  for (const s of r.slices) {
    if (!s.candidates) continue;
    const fs = r.verdicts.filter((f) => f.slice === s.slice).sort(byVerdict);
    body.push(`<text class="s" x="32" y="${y + 9}">${esc(s.slice)}</text>`);
    body.push(`<text class="n" x="${W - 32}" y="${y + 9}" text-anchor="end">${s.ruled}/${s.candidates}</text>`);
    fs.forEach((f, i) => {
      const cx = 150 + (i % perRow) * (cell + gap);
      const cy = y + Math.floor(i / perRow) * (cell + gap);
      body.push(`<rect x="${cx}" y="${cy}" width="${cell}" height="${cell}" rx="1.5" fill="${COLORS[f.verdict]}"><title>${esc(f.name)}</title></rect>`);
    });
    y += Math.ceil(fs.length / perRow) * (cell + gap) + 12;
  }
  const H = y + 54;
  const barW = W - 64;
  out.push(
    `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 ${W} ${H}" width="${W}" height="${H}" role="img" aria-label="State machine coverage map">`,
    `<style>.t{font:600 24px 'Almendra','Palatino Linotype',Palatino,'Book Antiqua',Georgia,serif;fill:${T.ink}}.k{font:500 10.5px 'IBM Plex Sans','Segoe UI',system-ui,sans-serif;fill:${T.muted};letter-spacing:.12em;text-transform:uppercase}.big{font:600 44px 'Almendra','Palatino Linotype',Palatino,'Book Antiqua',Georgia,serif;fill:${T.gold}}.s{font:500 12px 'IBM Plex Sans','Segoe UI',system-ui,sans-serif;fill:${T.ink}}.n{font:400 11px ui-monospace,Menlo,Consolas,monospace;fill:${T.muted}}</style>`,
    `<rect width="${W}" height="${H}" rx="10" fill="${T.bg}"/>`,
    `<text class="k" x="32" y="34">Coverage map · one cell per function</text>`,
    `<text class="t" x="32" y="66">${r.machines} machines, ${r.states} states, ${r.transitions} transitions</text>`,
    `<text class="big" x="${W - 32}" y="72" text-anchor="end">${r.pct.toFixed(1)}%</text>`,
    `<rect x="32" y="92" width="${barW}" height="10" rx="5" fill="${T.panelHi}"/>`,
  );
  let bx = 32;
  for (const k of VERDICT_ORDER) {
    const n = r.verdicts.filter((f) => f.verdict === k).length;
    const w = r.candidates ? (barW * n) / r.candidates : 0;
    if (w > 0) out.push(`<rect x="${bx.toFixed(1)}" y="92" width="${w.toFixed(1)}" height="10" fill="${COLORS[k]}"/>`);
    bx += w;
  }
  let lx = 32;
  for (const k of VERDICT_ORDER) {
    const n = r.verdicts.filter((f) => f.verdict === k).length;
    out.push(`<rect x="${lx}" y="116" width="10" height="10" rx="2" fill="${COLORS[k]}"/><text class="s" x="${lx + 16}" y="125">${k} ${n}</text>`);
    lx += 132;
  }
  out.push(...body);
  out.push(`<text class="k" x="32" y="${H - 22}">${r.ruled} of ${r.candidates} functions ruled on</text>`, "</svg>");
  return `${out.join("\n")}\n`;
}

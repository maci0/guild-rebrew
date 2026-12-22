import { cpSync, existsSync, mkdirSync, readFileSync, readdirSync, rmSync, writeFileSync } from "node:fs";
import { dirname, join } from "node:path";
import { ATLAS, ROOT, loadLedger, loadMachines } from "./cli";
import { type CoverageReport, computeCoverage, coverageMarkdown, coverageSvg, isHub, loadReviewed } from "./coverage";
import { atlasSvg, curiositiesMarkdown, functionsMarkdown, glossaryMarkdown, indexMarkdown, machineMarkdown, questionsMarkdown, sliceMarkdown } from "./docs";
import { buildKnowledgeGraph } from "./graph";
import { scan } from "./scan";
import { type Curiosity, type Machine, validateCuriosities } from "./schema";
import { renderSvg } from "./svg";

export type FnInfo = { status: Record<string, string>; va: Record<string, string>; file?: string };

// Function verdicts by name, from the managed metadata (read only).
export function loadFunctions(): Map<string, FnInfo> {
  const out = new Map<string, FnInfo>();
  const path = join(ROOT, "rebrew-functions.toml");
  if (!existsSync(path)) return out;
  const doc = Bun.TOML.parse(readFileSync(path, "utf8")) as Record<string, Record<string, unknown>>;
  for (const [key, row] of Object.entries(doc)) {
    if (typeof row !== "object" || row === null || row.kind !== "FUNCTION" || typeof row.name !== "string") continue;
    const [mod, va] = key.split(".");
    const info = out.get(row.name) ?? { status: {}, va: {} };
    info.status[mod] = String(row.status ?? "");
    info.va[mod] = va;
    if (typeof row.file === "string") info.file = row.file;
    out.set(row.name, info);
  }
  return out;
}

export type Term = { term: string; meaning: string };

function loadGlossary(): Term[] {
  const path = join(ATLAS, "glossary.json");
  if (!existsSync(path)) return [];
  const terms = JSON.parse(readFileSync(path, "utf8")) as Term[];
  return terms.sort((a, b) => a.term.localeCompare(b.term));
}

// Hand-written list of surprising game behaviour; validated by check and build.
function loadCuriosities(): unknown {
  const path = join(ATLAS, "curiosities.json");
  return existsSync(path) ? JSON.parse(readFileSync(path, "utf8")) : [];
}

function write(path: string, text: string): void {
  mkdirSync(dirname(path), { recursive: true });
  writeFileSync(path, text);
}

// Remove generated files whose machine no longer exists.
function prune(dir: string, keep: Set<string>, ext: string): void {
  if (!existsSync(dir)) return;
  for (const slice of readdirSync(dir, { withFileTypes: true })) {
    if (!slice.isDirectory()) continue;
    for (const f of readdirSync(join(dir, slice.name))) {
      if (f.endsWith(ext) && f !== "README.md" && !keep.has(`${slice.name}/${f}`)) rmSync(join(dir, slice.name, f));
    }
  }
}

// C lines move when the source is edited. A reference past the end of its file is certainly stale.
function staleRefs(machines: Machine[]): string[] {
  const length = new Map<string, number>();
  for (const file of scan(ROOT).all) {
    const base = file.split("/").pop() as string;
    length.set(base, Math.max(length.get(base) ?? 0, readFileSync(join(ROOT, file), "utf8").split("\n").length));
  }
  return machines.flatMap((m) =>
    m.transitions.flatMap((t) => {
      const ref = /^([\w.]+\.c):(\d+)/.exec(t.src ?? "");
      const lines = ref && length.get(ref[1]);
      return lines && Number(ref[2]) > lines ? [`${m.id}: ${t.src} is past the end of the file`] : [];
    }),
  );
}

export async function main(cmd: string | undefined, args: string[]): Promise<void> {
  if (cmd !== "build" && cmd !== "check") {
    console.error("usage: cli.ts scan | validate [slice] | refs [revision] | build [--site-only] | check");
    process.exit(2);
  }
  const loaded = loadMachines();
  const { errors } = loaded;
  // With --allow-errors, machines that fail validation are left out instead of stopping the build.
  const machines = args.includes("--allow-errors") ? loaded.machines.filter((m) => !loaded.broken.has(m.id)) : loaded.machines;
  const ledger = loadLedger();
  errors.push(...ledger.errors);
  const report = computeCoverage(scan(ROOT), ledger.rows, machines, loadFunctions());
  errors.push(...report.errors);
  const curiosities = loadCuriosities();
  const curiosityErrors = validateCuriosities(curiosities, new Set(loaded.machines.map((m) => m.id)));
  errors.push(...curiosityErrors);
  const curiosityList = curiosityErrors.length ? [] : (curiosities as Curiosity[]);
  for (const e of errors) console.error(e);
  console.log(
    `${machines.length} machines, ${report.ruled}/${report.candidates} files ruled (${report.pct.toFixed(1)}%), ${errors.length} errors`,
  );
  if (cmd === "check") {
    for (const w of staleRefs(machines)) console.error(`warning: ${w}`);
    for (const f of report.files) if (f.verdict === "unruled") console.error(`unruled: ${f.file}`);
    const failed = errors.length > 0 || report.files.some((f) => f.verdict === "unruled" && (f.signals || f.slice === "native"));
    process.exit(failed ? 1 : 0);
  }
  if (errors.length && !args.includes("--allow-errors")) process.exit(1);

  const bySlice = new Map<string, Machine[]>();
  for (const m of machines) bySlice.set(m.subsystem, [...(bySlice.get(m.subsystem) ?? []), m]);
  const svgs = new Map<string, string>();
  for (const m of machines) {
    try {
      svgs.set(m.id, await renderSvg(m));
    } catch (err) {
      console.error(`${m.id}: layout failed: ${String((err as Error).message).split("\n")[0]}`);
      process.exit(1);
    }
  }

  if (!args.includes("--site-only")) {
    const keepSvg = new Set<string>();
    const keepMd = new Set<string>();
    for (const m of machines) {
      write(join(ATLAS, "svg", m.subsystem, `${m.id}.svg`), svgs.get(m.id) as string);
      write(join(ATLAS, "machines", m.subsystem, `${m.id}.md`), machineMarkdown(m, machines, report));
      keepSvg.add(`${m.subsystem}/${m.id}.svg`);
      keepMd.add(`${m.subsystem}/${m.id}.md`);
    }
    prune(join(ATLAS, "svg"), keepSvg, ".svg");
    prune(join(ATLAS, "machines"), keepMd, ".md");
    for (const [slice, list] of bySlice) write(join(ATLAS, "machines", slice, "README.md"), sliceMarkdown(slice, list, report));
    write(join(ATLAS, "README.md"), indexMarkdown(machines, report));
    write(join(ATLAS, "coverage.md"), coverageMarkdown(report));
    write(join(ATLAS, "functions.md"), functionsMarkdown(machines, report));
    write(join(ATLAS, "open-questions.md"), questionsMarkdown(machines));
    write(join(ATLAS, "GLOSSARY.md"), glossaryMarkdown(loadGlossary()));
    write(join(ATLAS, "curiosities.md"), curiositiesMarkdown(curiosityList, machines));
    write(join(ATLAS, "svg", "coverage.svg"), coverageSvg(report));
    write(join(ATLAS, "svg", "atlas.svg"), atlasSvg(machines, report));
  }
  await buildSite(machines, svgs, report, curiosityList);
}

async function buildSite(machines: Machine[], svgs: Map<string, string>, report: CoverageReport, curiosities: Curiosity[]): Promise<void> {
  const dist = join(ROOT, "tools/fsm-atlas/dist");
  rmSync(dist, { recursive: true, force: true });
  mkdirSync(join(dist, "data/m"), { recursive: true });
  mkdirSync(join(dist, "svg"), { recursive: true });
  const site = join(ROOT, "tools/fsm-atlas/src/site");
  const result = await Bun.build({ entrypoints: [join(site, "app.ts")], outdir: dist, minify: true, target: "browser" });
  if (!result.success) {
    for (const l of result.logs) console.error(l);
    process.exit(1);
  }
  cpSync(join(site, "style.css"), join(dist, "style.css"));
  // Pages caches assets for 10 minutes; content-hashed URLs keep a new page from loading an old script.
  const hash = (f: string): string => new Bun.CryptoHasher("sha256").update(readFileSync(join(dist, f), "utf8")).digest("hex").slice(0, 12);
  const html = readFileSync(join(site, "index.html"), "utf8")
    .replace('href="style.css"', `href="style.css?v=${hash("style.css")}"`)
    .replace('src="app.js"', `src="app.js?v=${hash("app.js")}"`);
  if (!html.includes("style.css?v=") || !html.includes("app.js?v=")) throw new Error("index.html: style.css or app.js reference not found");
  writeFileSync(join(dist, "index.html"), html);
  cpSync(join(site, "favicon.svg"), join(dist, "favicon.svg"));
  writeFileSync(join(dist, ".nojekyll"), "");
  const mods = join(ROOT, "tools/fsm-atlas/node_modules");
  const fontFiles: [string, string][] = [
    ["@fontsource/almendra/files/almendra-latin-400-normal.woff2", "almendra-400.woff2"],
    ["@fontsource/almendra/files/almendra-latin-700-normal.woff2", "almendra-700.woff2"],
    ["@fontsource/almendra/files/almendra-latin-400-italic.woff2", "almendra-400-italic.woff2"],
    ["@fontsource/almendra/LICENSE", "almendra-LICENSE.txt"],
    ["@fontsource-variable/ibm-plex-sans/files/ibm-plex-sans-latin-wght-normal.woff2", "plex-sans.woff2"],
    ["@fontsource-variable/ibm-plex-sans/LICENSE", "plex-sans-LICENSE.txt"],
    ["@fontsource-variable/jetbrains-mono/files/jetbrains-mono-latin-wght-normal.woff2", "mono.woff2"],
    ["@fontsource-variable/jetbrains-mono/LICENSE", "mono-LICENSE.txt"],
  ];
  mkdirSync(join(dist, "fonts"), { recursive: true });
  for (const [src, dst] of fontFiles) cpSync(join(mods, src), join(dist, "fonts", dst));
  cpSync(join(site, "banner.jpg"), join(dist, "banner.jpg"));
  const reviewed = loadReviewed();
  const index = machines.map((m) => ({
    id: m.id,
    title: m.title,
    level: m.level,
    parent: m.parent,
    subsystem: m.subsystem,
    kind: m.kind,
    summary: m.summary,
    states: m.states.length,
    transitions: m.transitions.length,
    native: m.sources.some((s) => s.basis === "native"),
    reviewed: isHub(m.id) ? null : reviewed.has(m.id),
    functions: m.sources.map((s) => s.function),
  }));
  writeFileSync(join(dist, "data/index.json"), JSON.stringify(index));
  writeFileSync(join(dist, "data/coverage.json"), JSON.stringify(report));
  const noted = machines.filter((m) => m.notes?.length || m.findings?.length);
  writeFileSync(join(dist, "data/notes.json"), JSON.stringify(noted.map((m) => ({ id: m.id, title: m.title, subsystem: m.subsystem, notes: m.notes ?? [], findings: m.findings ?? [] }))));
  writeFileSync(join(dist, "data/glossary.json"), JSON.stringify(loadGlossary()));
  writeFileSync(join(dist, "data/curiosities.json"), JSON.stringify(curiosities));
  writeFileSync(join(dist, "data/graph.json"), JSON.stringify(buildKnowledgeGraph(machines, curiosities)));
  for (const m of machines) {
    writeFileSync(join(dist, "data/m", `${m.id}.json`), JSON.stringify(m));
    writeFileSync(join(dist, "svg", `${m.id}.svg`), svgs.get(m.id) as string);
  }
  console.log(`site: ${dist}`);
}

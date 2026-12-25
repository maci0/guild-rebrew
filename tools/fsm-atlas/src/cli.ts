import { existsSync, mkdirSync, readFileSync, readdirSync, writeFileSync } from "node:fs";
import { join, resolve } from "node:path";
import { scan } from "./scan";
import { loadSources } from "./source";
import { type LedgerRow, type Machine, validateMachine } from "./schema";

export const ROOT = resolve(import.meta.dir, "../../..");
export const ATLAS = join(ROOT, "docs/statemachines");

export function loadMachines(): { machines: Machine[]; errors: string[]; broken: Set<string> } {
  const broken = new Set<string>();
  const machines: Machine[] = [];
  const errors: string[] = [];
  const dataDir = join(ATLAS, "data");
  if (!existsSync(dataDir)) return { machines, errors, broken };
  for (const slice of readdirSync(dataDir).sort()) {
    for (const f of readdirSync(join(dataDir, slice)).sort()) {
      if (!f.endsWith(".json")) continue;
      const path = `docs/statemachines/data/${slice}/${f}`;
      try {
        const m = JSON.parse(readFileSync(join(ROOT, path), "utf8")) as Machine;
        const errs = validateMachine(m);
        if (m.id !== f.slice(0, -5)) errs.push(`id ${m.id} must equal the file name`);
        if (m.subsystem !== slice) errs.push(`subsystem ${m.subsystem} must equal the directory ${slice}`);
        for (const err of errs) errors.push(`${path}: ${err}`);
        if (errs.length) broken.add(m.id);
        machines.push(m);
      } catch (err) {
        errors.push(`${path}: ${(err as Error).message}`);
      }
    }
  }
  const ids = new Map<string, Machine>();
  for (const m of machines) {
    if (ids.has(m.id)) errors.push(`duplicate machine id ${m.id}`);
    ids.set(m.id, m);
  }
  for (const m of machines) {
    if (m.parent && !ids.has(m.parent)) errors.push(`${m.id}: parent ${m.parent} does not exist`);
    for (const s of m.states ?? []) {
      if (s.machine && !ids.has(s.machine)) errors.push(`${m.id}: state ${s.id} links to missing machine ${s.machine}`);
    }
  }
  return { machines, errors, broken };
}

export function loadLedger(): { rows: LedgerRow[]; errors: string[] } {
  const rows: LedgerRow[] = [];
  const errors: string[] = [];
  const dir = join(ATLAS, "coverage");
  if (!existsSync(dir)) return { rows, errors };
  for (const f of readdirSync(dir).sort()) {
    if (!f.endsWith(".json")) continue;
    try {
      rows.push(...(JSON.parse(readFileSync(join(dir, f), "utf8")) as LedgerRow[]));
    } catch (err) {
      errors.push(`coverage/${f}: ${(err as Error).message}`);
    }
  }
  return { rows, errors };
}

if (import.meta.main) {
  const cmd = process.argv[2];
  if (cmd === "scan") {
    const all = scan(loadSources(ROOT));
    const candidates = all.filter((c) => c.signals.length);
    const out = join(ROOT, ".scratch/fsm/candidates");
    mkdirSync(out, { recursive: true });
    const bySlice = new Map<string, typeof candidates>();
    for (const c of candidates) bySlice.set(c.slice, [...(bySlice.get(c.slice) ?? []), c]);
    for (const [slice, list] of [...bySlice].sort()) {
      writeFileSync(join(out, `${slice}.tsv`), `${list.map((c) => `${c.name}\t${c.path}\t${c.signals.join(",")}\t${c.lines}`).join("\n")}\n`);
      console.log(`${slice}\t${list.length} functions\t${list.reduce((a, c) => a + c.lines, 0)} lines`);
    }
    console.log(`${candidates.length} candidates of ${all.length} functions`);
  } else if (cmd === "validate") {
    const only = process.argv[3];
    const { machines, errors } = loadMachines();
    const { checkCitations } = await import("./citations");
    const { buildCodeGraph } = await import("./calls");
    const sources = loadSources(ROOT);
    errors.push(...checkCitations(machines, sources, buildCodeGraph(sources, machines)));
    const shown = only ? errors.filter((e) => e.includes(`/data/${only}/`) || !e.includes("/data/")) : errors;
    for (const e of shown) console.error(e);
    console.log(`${machines.length} machines, ${shown.length} errors`);
    process.exit(shown.length ? 1 : 0);
  } else if (cmd === "refs") {
    const { updateRefs } = await import("./refs");
    process.exit(updateRefs(!process.argv.includes("--check")) ? 1 : 0);
  } else if (cmd === "where") {
    const { where } = await import("./refs");
    process.exit(where(process.argv.slice(3).join(" ")) ? 1 : 0);
  } else {
    const { main } = await import("./build");
    await main(cmd, process.argv.slice(3));
  }
}

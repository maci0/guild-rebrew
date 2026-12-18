import { existsSync, readFileSync } from "node:fs";
import { join } from "node:path";
import { ATLAS, ROOT } from "./cli";
import type { FileVerdict } from "./coverage";

// Functions of the shipped programs that no source file covers.
export type NativeRow = {
  module: string;
  va: string;
  verdict: "twin" | "library" | "machine" | "part-of" | "lookup" | "stateless";
  twin?: string;
  function?: string;
  machine?: string;
  reason?: string;
  within?: string; // address of the inventory row that also holds this function
};
type Target = { module?: string; inventory_file?: string; external_ranges?: string[] };

// Shorter functions are jump thunks and unwind stubs. They cannot hold a state machine.
const MIN_SIZE = 16;
const VERDICTS = new Set(["twin", "library", "machine", "part-of", "lookup", "stateless"]);

const key = (module: string, va: number): string => `${module} 0x${va.toString(16).padStart(8, "0")}`;

export function unboundFunctions(): string[] {
  const project = Bun.TOML.parse(readFileSync(join(ROOT, "rebrew-project.toml"), "utf8")) as { targets?: Record<string, Target> };
  const rows = Bun.TOML.parse(readFileSync(join(ROOT, "rebrew-functions.toml"), "utf8")) as Record<string, { file?: unknown }>;
  const bound = new Set<string>();
  for (const [k, row] of Object.entries(rows)) {
    const [module, va] = k.split(".");
    if (va && typeof row === "object" && typeof row.file === "string") bound.add(key(module, Number(va)));
  }
  const out: string[] = [];
  for (const t of Object.values(project.targets ?? {})) {
    if (!t.module || !t.inventory_file || !existsSync(join(ROOT, t.inventory_file))) continue;
    const external = (t.external_ranges ?? []).map((r) => r.split("-").map(Number));
    const inventory = JSON.parse(readFileSync(join(ROOT, t.inventory_file), "utf8")) as { va: number; size: number }[];
    for (const f of inventory) {
      const k = key(t.module, f.va);
      if (f.size >= MIN_SIZE && !bound.has(k) && !external.some(([a, b]) => f.va >= a && f.va <= b)) out.push(k);
    }
  }
  return out;
}

export function nativeVerdicts(unbound: string[], machines: Set<string>): { files: FileVerdict[]; errors: string[] } {
  const errors: string[] = [];
  const path = join(ATLAS, "native.json");
  const rows = existsSync(path) ? (JSON.parse(readFileSync(path, "utf8")) as NativeRow[]) : [];
  const ruled = new Map<string, NativeRow>();
  const keys = [...unbound];
  const inventory = new Set(unbound);
  for (const r of rows) {
    const k = key(r.module, Number(r.va));
    if (!VERDICTS.has(r.verdict)) errors.push(`native ledger: ${k}: unknown verdict ${r.verdict}`);
    else if ((r.verdict === "machine" || r.verdict === "part-of") && !machines.has(r.machine ?? "")) errors.push(`native ledger: ${k}: machine ${r.machine} does not exist`);
    else if (r.verdict === "twin" && !r.twin) errors.push(`native ledger: ${k}: twin needs the address of its counterpart`);
    else if (r.verdict !== "machine" && !r.reason) errors.push(`native ledger: ${k}: ${r.verdict} needs a reason`);
    else {
      // A containing function that gained a C body makes its `within` rows obsolete: warn, do not fail the publish.
      if (r.within && !inventory.has(key(r.module, Number(r.within)))) {
        console.error(`warning: native ledger: ${k}: ${r.within} now has a C body; remove this within row`);
        continue;
      }
      if (r.within && !inventory.has(k)) keys.push(k);
      if (ruled.has(k)) errors.push(`native ledger: ${k}: ruled twice`);
      ruled.set(k, r);
    }
  }
  const files = keys.map((k): FileVerdict => {
    const r = ruled.get(k);
    if (!r) return { file: k, slice: "native", verdict: "unruled" };
    const reason = r.verdict === "twin" ? `same function as ${r.function ?? ""} (${r.twin}). ${r.reason}` : r.reason;
    return { file: k, slice: "native", verdict: r.verdict, machine: r.machine, reason };
  });
  return { files, errors };
}

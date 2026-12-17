import { readdirSync, readFileSync, statSync } from "node:fs";
import { join, relative } from "node:path";

export const SRC_ROOT = "src/Develop";

const SWITCH = /\bswitch\s*\(/;
const STATE_WRITE =
  /[A-Za-z_]*(state|phase|mode|status|step|stage|progress|countdown|timer|pending)[A-Za-z_0-9]*\s*(=[^=]|\+\+|--|\+=|-=|\|=|&=)/i;
const NAMED =
  /^(GOLD\.|GOLDDETL\.|SERVER\.)?[a-z0-9]+_(Run|Step|Update|Tick|Handle|Dispatch|Process|Advance|Poll|Start|Begin|Finish|End|Enter|Leave|Exit|Open|Close|Set[A-Za-z]*(State|Mode|Phase|Status))/;

export type Candidate = { file: string; signals: string[]; slice: string; lines: number };

function walk(dir: string, out: string[]): void {
  for (const name of readdirSync(dir).sort()) {
    const p = join(dir, name);
    if (statSync(p).isDirectory()) walk(p, out);
    else if (name.endsWith(".c")) out.push(p);
  }
}

// Slice = documentation chapter. Derived from path and function prefix only.
export function sliceOf(file: string): string {
  const rel = file.slice(SRC_ROOT.length + 1);
  const base = (rel.split("/").pop() as string).replace(/^(GOLD|GOLDDETL|SERVER)\./, "");
  const prefix = /^([a-z0-9]+)_/.exec(base)?.[1] ?? "";
  if (rel.startsWith("DieGildeAddOnServer/")) return "server";
  if (rel.startsWith("Units/net/")) return "network";
  if (rel.startsWith("DieGildeAddOn/command/")) return prefix === "lb" || base.startsWith("lobby") ? "lobby" : "commands";
  if (rel.startsWith("DieGildeAddOn/loadsave/")) return "loadsave";
  if (rel.startsWith("DieGildeAddOn/auxillary/")) return "plants";
  if (rel.startsWith("Units/d2.v1/") || prefix === "d2" || prefix === "gfx" || prefix === "shp") return "ui";
  if (rel.startsWith("Units/d3/") || prefix === "d3") return "engine3d";
  if (rel.startsWith("Units/Msx/") || rel.startsWith("Units/sound/")) return "audio";
  if (rel.startsWith("Units/")) return "runtime";
  if (rel.startsWith("DieGildeAddOn/game/")) {
    if (["spiel.c", "sim.c", "WinMain.c"].includes(base) || rel.includes("/spiel_c/") || prefix === "spiel" || prefix === "sim") return base === "WinMain.c" ? "app" : "game-core";
    if (base === "aemter.c") return "offices";
    if (["alchemistry_logic.c", "friedhof_logic.c"].includes(base)) return "crafts";
    if (["main", "init", "io", "sv", "am", "client", "game"].includes(prefix)) return "app";
    if (prefix === "he") return "actions";
    if (prefix === "ai") return "ai";
    if (["ch", "character", "ob", "object", "rd", "route", "entity"].includes(prefix) || rel.includes("/character_c/")) return "characters";
    if (["cut", "cutscene"].includes(prefix)) return "cutscenes";
    if (["hst", "evt", "ecmd", "event", "script"].includes(prefix)) return "events";
    if (["amt", "gs", "aemter", "tax", "trial"].includes(prefix) || rel.includes("/aemter_c/")) return "offices";
    if (["ahm", "alchemy", "alchemistry", "gv", "friedhof", "lc", "plant"].includes(prefix) || rel.includes("/friedhof_logic_c/")) return "crafts";
    return "game-rules";
  }
  return "unassigned";
}

export function scan(root: string): { all: string[]; candidates: Candidate[] } {
  const files: string[] = [];
  walk(join(root, SRC_ROOT), files);
  const all = files.map((f) => relative(root, f));
  const candidates: Candidate[] = [];
  for (const file of all) {
    const text = readFileSync(join(root, file), "utf8");
    const signals: string[] = [];
    if (SWITCH.test(text)) signals.push("switch");
    if (STATE_WRITE.test(text)) signals.push("state-write");
    if (NAMED.test(file.split("/").pop() as string)) signals.push("name");
    if (signals.length) candidates.push({ file, signals, slice: sliceOf(file), lines: text.split("\n").length });
  }
  return { all, candidates };
}

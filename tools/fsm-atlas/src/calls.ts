import { basename } from "node:path";
import { SRC_ROOT } from "./scan";
import type { Machine } from "./schema";
import { type Definition, type Sources, address } from "./source";

export type FunctionNode = { id: string; name: string; file: string; line: number; end: number; targets: string[]; machines: string[] };
export type CodeGraph = { nodes: FunctionNode[]; edges: [number, number][] };

// Names a text uses. A member of a struct and a declaration do not use the function of that name.
function wordsOf(code: string): Set<string> {
  const plain = code
    .replace(/\b_?_asm\s*\{[^}]*\}/g, (s) => s.replace(/;[^\n]*/g, ""))
    .replace(/\bextern\b[^;]*;/g, "");
  return new Set(plain.match(/(?<![\w.]|->)[A-Za-z_]\w*/g) ?? []);
}

/**
 * Functions of the game and the calls between them, joined over the programs. A function whose
 * address is taken counts as called, and one named in a table as called by the functions that use it.
 */
export function buildCodeGraph(sources: Sources, machines: readonly Pick<Machine, "id" | "sources">[]): CodeGraph {
  const functions: Definition[] = [];
  const byName = new Map<string, Definition[]>();
  const tables = new Map<string, { table: Definition; words: Set<string> }[]>();
  const macros = new Map<string, { macro: Definition; words: Set<string> }[]>();
  const local = new Set<Definition>();
  for (const [path, defs] of sources.files()) {
    if (!path.startsWith(`${SRC_ROOT}/`) || !path.endsWith(".c")) continue;
    for (const d of defs) {
      const code = sources.code(d).join("\n");
      if (d.kind === "function" && sources.bodies(d.name).includes(d)) {
        functions.push(d);
        byName.set(d.name, [...(byName.get(d.name) ?? []), d]);
        if (/\bstatic\b/.test(code.slice(0, code.indexOf("{")))) local.add(d);
      } else if (d.kind === "macro") {
        const key = `${path} ${d.name}`;
        macros.set(key, [...(macros.get(key) ?? []), { macro: d, words: wordsOf(code.replace(/^\s*#\s*define\s+\w+(\([^)]*\))?/, "")) }]);
      } else if (d.kind === "variable" && code.includes("=")) tables.set(d.name, [...(tables.get(d.name) ?? []), { table: d, words: wordsOf(code.slice(code.indexOf("="))) }]);
    }
  }
  const idOf = (d: Definition): string => sources.keyOf(d) ?? `${basename(d.path)}:${d.name}`;
  // The function a name means at a place, in one program.
  const resolve = (path: string, name: string, module: string): Definition | undefined => {
    const all = byName.get(name)?.filter((d) => d.modules.includes(module)) ?? [];
    return all.find((d) => d.path === path) ?? all.find((d) => !local.has(d));
  };
  functions.sort((a, b) => (idOf(a) < idOf(b) ? -1 : 1));
  const at = new Map(functions.map((d, i) => [d, i]));
  const edges = functions.flatMap((d, s) => {
    const own = wordsOf(sources.code(d).join("\n"));
    const called = new Set<Definition | undefined>();
    for (const module of d.modules) {
      const words = new Set(own);
      for (const word of words) {
        for (const { macro, words: inner } of macros.get(`${d.path} ${word}`) ?? []) if (macro.modules.includes(module)) for (const w of inner) words.add(w);
        called.add(resolve(d.path, word, module));
        for (const { table, words: entries } of tables.get(word) ?? []) if (table.modules.includes(module)) for (const entry of entries) called.add(resolve(table.path, entry, module));
      }
    }
    called.delete(undefined);
    called.delete(d);
    return [...called].map((c): [number, number] => [s, at.get(c as Definition) as number]).sort((a, b) => a[1] - b[1]);
  });
  const nodes = functions.map((d): FunctionNode => ({ id: idOf(d), name: d.name, file: d.path, line: d.start, end: d.end, targets: d.modules, machines: [] }));
  for (const m of machines)
    for (const s of m.sources) {
      const d = (s.module && s.va ? sources.at(address(s.module, s.va)) : undefined) ?? sources.resolve(s.function);
      const node = d && nodes[at.get(d) ?? -1];
      if (node && !node.machines.includes(m.id)) node.machines.push(m.id);
    }
  return { nodes, edges };
}

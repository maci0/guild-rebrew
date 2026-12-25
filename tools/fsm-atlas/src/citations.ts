import type { CodeGraph } from "./calls";
import { referencesIn } from "./refs";
import type { Machine } from "./schema";
import { type Definition, type Sources, address } from "./source";

const placeOf = (path: string, line: number): string => `${path}:${line}`;
const wordsOf = (sources: Sources, d: Definition): string[] => sources.code(d).join("\n").match(/[A-Za-z_]\w*/g) ?? [];

/**
 * Transition references that do not point at the code of their machine. A cited line holds code
 * that a program compiles. It lies in a function of the machine or of a machine its states link
 * to, in a function that calls one of these, or in a table, macro or type the machine's own
 * functions use. `src` that names an address only is native evidence and is not looked at.
 */
export function checkCitations(machines: readonly Machine[], sources: Sources, code: CodeGraph): string[] {
  const callers = new Map<string, string[]>();
  for (const [s, t] of code.edges) {
    const callee = placeOf(code.nodes[t].file, code.nodes[t].line);
    callers.set(callee, [...(callers.get(callee) ?? []), placeOf(code.nodes[s].file, code.nodes[s].line)]);
  }
  const owned = new Map(
    machines.map((m) => [m.id, m.sources.flatMap((s) => (s.module && s.va ? sources.at(address(s.module, s.va)) : undefined) ?? sources.resolve(s.function) ?? [])]),
  );
  const errors: string[] = [];
  for (const m of machines) {
    const own = owned.get(m.id) ?? [];
    const linked = [...own, ...m.states.flatMap((s) => (s.machine ? (owned.get(s.machine) ?? []) : []))].map((d) => placeOf(d.path, d.start));
    const near = new Set([...linked, ...linked.flatMap((place) => callers.get(place) ?? [])]);
    const used = new Set([...m.sources.map((s) => s.function), ...own.flatMap((d) => wordsOf(sources, d))]);
    const problem = (d: Definition, lines: number[]): string | undefined => {
      const empty = lines.find((n) => !sources.hasCode(d, n));
      if (empty !== undefined) return `line ${empty} holds no code that a program compiles`;
      if (d.kind === "function" ? near.has(placeOf(d.path, d.start)) : used.has(d.name)) return undefined;
      return d.kind === "function"
        ? "not a function of the machine or of a linked one, nor a caller of these; correct the line, or add the function to `sources` if the machine relies on it"
        : "the functions of the machine do not use this definition";
    };
    for (const t of m.transitions)
      for (const r of referencesIn(t.src ?? "", sources)) {
        const d = sources.resolve(r.key);
        const why = d && problem(d, r.lines.flat());
        if (why) errors.push(`docs/statemachines/data/${m.subsystem}/${m.id}.json: transition ${t.from} -> ${t.to}: ${r.ref}: ${why}`);
      }
  }
  return errors;
}

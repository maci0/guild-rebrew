import { expect, test } from "bun:test";
import { loadMachines } from "../src/cli";
import type { Machine } from "../src/schema";
import { Sim } from "../src/sim";

// Deterministic 32-bit generator, so a failure names the same step on every run.
function rng(seed: number): (n: number) => number {
  let x = seed | 1;
  return (n) => {
    x ^= x << 13;
    x ^= x >>> 17;
    x ^= x << 5;
    return (x >>> 0) % n;
  };
}

// Random events and inputs. A guard must evaluate, and a choice state must always find an exit.
export function walk(m: Machine, runs: number, steps: number): { problems: Set<string>; reached: Set<string> } {
  const problems = new Set<string>();
  const reached = new Set<string>([m.initial]);
  const rand = rng(m.id.length * 7919 + m.states.length);
  const constants = [...new Set(m.transitions.flatMap((t) => (t.guard?.match(/\b(0x[0-9a-fA-F]+|\d+)\b/g) ?? []).map(Number)))];
  const kinds = new Map(m.states.map((s) => [s.id, s.kind]));
  for (let r = 0; r < runs; r++) {
    const sim = new Sim(m);
    for (let i = 0; i < steps && !sim.isFinal(); i++) {
      for (const v of m.variables) {
        if (v.role !== "input" || rand(3) === 0) continue;
        const lo = v.min ?? 0;
        const hi = v.max ?? (v.type === "bool" ? 1 : Math.max(v.init, 8));
        const pick = v.type === "int" && constants.length && rand(2) ? constants[rand(constants.length)] + rand(3) - 1 : lo + rand(hi - lo + 1);
        sim.env[v.name] = Math.min(Math.max(pick, lo), v.max ?? Math.max(pick, lo));
      }
      for (const t of m.transitions) {
        if (t.from !== sim.state && t.from !== "*") continue;
        try {
          sim.guardHolds(t);
        } catch (err) {
          const message = (err as Error).message;
          if (message !== "division by zero") problems.add(`${m.id}: guard "${t.guard}": ${message}`);
        }
      }
      const events: (string | undefined)[] = sim.availableEvents().filter((e) => e.enabled).map((e) => e.id);
      if (sim.enabled(undefined) >= 0) events.push(undefined);
      if (!events.length) continue;
      const result = sim.fire(events[rand(events.length)]);
      for (const s of result.steps) reached.add(s.to);
      if (result.error) problems.add(`${m.id}: in ${sim.state}: ${result.error}`);
      if (kinds.get(sim.state) === "choice" && sim.enabled(undefined) < 0) problems.add(`${m.id}: choice state ${sim.state} has no exit for ${JSON.stringify(sim.env)}`);
    }
  }
  return { problems, reached };
}

test("every machine of the atlas runs without getting stuck in a choice", () => {
  const problems = loadMachines().machines.flatMap((m) => [...walk(m, 6, 40).problems].slice(0, 1));
  expect(problems).toEqual([]);
}, 120_000);

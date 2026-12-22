import { expect, test } from "bun:test";
import { evalNode, parseAction, parseExpr, runAction } from "../src/expr";
import { mermaidOf } from "../src/mermaid";
import { type Machine, validateMachine } from "../src/schema";
import { Sim } from "../src/sim";
import { renderSvg } from "../src/svg";

const ev = (src: string, env: Record<string, number> = {}): number => evalNode(parseExpr(src), env);

test("expressions follow C precedence and 32-bit arithmetic", () => {
  expect(ev("1 + 2 * 3")).toBe(7);
  expect(ev("(xb0 ? 0 : 0x20) | 9", { xb0: 0 })).toBe(0x29);
  expect(ev("a & 0x400 && !b", { a: 0x400, b: 0 })).toBe(1);
  expect(ev("1 << 31")).toBe(-2147483648);
  expect(ev("0x7fffffff + 1")).toBe(-2147483648);
  expect(ev("-7 / 2")).toBe(-3);
  expect(ev("min(3, max(1, 9)) + abs(-2)")).toBe(5);
  expect(ev("a == 1 || b / 0", { a: 1, b: 1 })).toBe(1);
});

test("expression errors are reported, not evaluated", () => {
  expect(() => parseExpr("alert(1)")).toThrow("unknown function");
  expect(() => parseExpr("a = 1")).toThrow();
  expect(() => parseExpr("1 +")).toThrow();
  expect(() => ev("x")).toThrow("undefined variable");
  expect(() => ev("1 / 0")).toThrow("division by zero");
  expect(() => parseAction("1 = 2")).toThrow();
});

test("actions assign and compound-assign", () => {
  const env = { n: 3, f: 0 };
  runAction(parseAction("n += 2"), env);
  runAction(parseAction("f |= 0x10"), env);
  runAction(parseAction("n++"), env);
  runAction(parseAction("f = n > 5 ? 1 : f"), env);
  expect(env).toEqual({ n: 6, f: 1 });
});

const door: Machine = {
  id: "door",
  title: "Door",
  level: 2,
  parent: "p",
  subsystem: "t",
  kind: "fsm",
  summary: "A door that locks after three pushes.",
  sources: [{ function: "f", file: "x.c", basis: "source" }],
  variables: [
    { name: "key", role: "input", type: "bool", init: 0, doc: "Whether the actor holds the key." },
    { name: "n", role: "internal", type: "int", init: 0, doc: "How often the door was opened." },
  ],
  events: [
    { id: "push", label: "push", doc: "Someone pushes the door." },
    { id: "lock", label: "lock", doc: "Someone turns the key." },
  ],
  initial: "closed",
  states: [
    { id: "closed", label: "Closed", doc: "The door is shut." },
    { id: "open", label: "Open", doc: "The door is open.", entry: ["n += 1"] },
    { id: "check", label: "Check", doc: "Decides whether the door jams.", kind: "choice" },
    { id: "jammed", label: "Jammed", doc: "The door no longer moves.", kind: "final" },
    { id: "locked", label: "Locked", doc: "The door is locked." },
  ],
  transitions: [
    { from: "closed", to: "locked", event: "lock", guard: "key", doc: "The key holder locks the door." },
    { from: "closed", to: "open", event: "push", doc: "Someone pushes the door open." },
    { from: "open", to: "check", event: "push", doc: "The door swings shut." },
    { from: "check", to: "jammed", guard: "n >= 3", doc: "Worn hinges give out." },
    { from: "check", to: "closed", doc: "The door closes normally." },
    { from: "locked", to: "closed", event: "lock", guard: "key", doc: "The key holder unlocks it." },
  ],
};

test("the example machine is valid", () => {
  expect(validateMachine(door)).toEqual([]);
});

test("validation rejects missing meaning, bad guards and unreachable states", () => {
  const bad = structuredClone(door);
  bad.states[0].doc = undefined;
  bad.transitions[0].guard = "nokey";
  bad.states.push({ id: "island", label: "Island", doc: "Nothing leads here." });
  const errs = validateMachine(bad).join("\n");
  expect(errs).toContain("doc must say what the state means");
  expect(errs).toContain("undeclared nokey");
  expect(errs).toContain("island is unreachable");
});

test("simulation takes the first enabled transition and follows automatic ones", () => {
  const sim = new Sim(door);
  expect(sim.enabled("lock")).toBe(-1);
  expect(sim.fire("lock").error).toContain("not enabled");
  sim.env.key = 1;
  expect(sim.fire("lock").steps.map((s) => s.to)).toEqual(["locked"]);
  sim.fire("lock");
  for (let i = 0; i < 2; i++) {
    expect(sim.fire("push").steps.map((s) => s.to)).toEqual(["open"]);
    expect(sim.fire("push").steps.map((s) => s.to)).toEqual(["check", "closed"]);
  }
  sim.fire("push");
  expect(sim.env.n).toBe(3);
  expect(sim.fire("push").steps.map((s) => s.to)).toEqual(["check", "jammed"]);
  expect(sim.isFinal()).toBe(true);
  expect(sim.availableEvents()).toEqual([]);
  sim.reset();
  expect([sim.state, sim.env.n]).toEqual(["closed", 0]);
});

test("an internal transition runs its actions and keeps the state", () => {
  const m = structuredClone(door);
  m.transitions.push({ from: "*", to: "*", event: "lock", actions: ["n = 0"], doc: "A wrong key only resets the count." });
  expect(validateMachine(m)).toEqual([]);
  const sim = new Sim(m);
  sim.fire("push");
  expect(sim.env.n).toBe(1);
  expect(sim.fire("lock").steps[0].to).toBe("open");
  expect([sim.state, sim.env.n]).toEqual(["open", 0]);
  m.transitions.push({ from: "closed", to: "*", event: "push", doc: "Not allowed from a named state." });
  expect(validateMachine(m).join()).toContain("unknown to");
});

test("Mermaid labels keep comparison operators", () => {
  const m = structuredClone(door);
  m.transitions[0].guard = "n < 3 && key >= 1";
  const text = mermaidOf(m);
  expect(text).toContain("lock [n ＜ 3 && key ≥ 1]");
  expect(text).toContain("s3 --> [*]");
});

test("diagrams paint every line before the first label and link labels to their transition", async () => {
  const m = structuredClone(door);
  const svg = await renderSvg(m);
  expect(svg.lastIndexOf('class="fa-line"')).toBeLessThan(svg.indexOf('class="fa-lbg"'));
  m.transitions.forEach((t, i) => {
    if (t.event || t.guard) expect(svg).toContain(`<g class="fa-edge" data-i="${i}">\n<rect class="fa-lbg"`);
  });
});

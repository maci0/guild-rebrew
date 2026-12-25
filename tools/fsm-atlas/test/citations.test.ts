import { expect, test } from "bun:test";
import { buildCodeGraph } from "../src/calls";
import { checkCitations } from "../src/citations";
import type { Machine } from "../src/schema";
import { type Builds, Sources } from "../src/source";

const TEXT = `static const int gate_Limits[2] = { 1, 2 };
static const int gate_Other[2] = { 3, 4 };
void gate_Open(int a)
{
	/* opens the gate */
	int limit = gate_Limits[0];
#ifdef NOASM
	limit = 9;
#elif defined(__clang__)
	limit = 8;
#endif

	gate_State = a < limit;
}
void gate_Key(void) { gate_Open(1); }
void gate_Far(void) { gate_Key(); }
void gate_Child(void)
{
	gate_Log("step"
		"done");
}
`;
const builds: Builds = new Map([
  ["GOLDTL", new Set<string>()],
  ["SERVER", new Set(["SERVER"])],
]);
const sources = new Sources([["src/Develop/gate.c", TEXT]], builds, {});

const machine = (id: string, functions: string[], src: string, child?: string): Machine => ({
  id,
  title: id,
  level: 2,
  parent: null,
  subsystem: "app",
  kind: "fsm",
  summary: "",
  sources: functions.map((name) => ({ function: name, basis: "source" })),
  variables: [],
  events: [],
  initial: "a",
  states: [{ id: "a", label: "A", machine: child }, { id: "b", label: "B" }],
  transitions: [{ from: "a", to: "b", src }],
});
const errors = (src: string, child?: string): string[] => {
  const machines = [machine("gate", ["gate_Open"], src, child), machine("child", ["gate_Child"], "gate_Child:3")];
  return checkCitations(machines, sources, buildCodeGraph(sources, machines));
};

test("a line in the machine's function, in its caller or in a table it reads is right", () => {
  for (const src of ["gate_Open:11", "gate_Open:4-11", "gate_Key:1", "gate_Limits:1", "0x00401000"]) expect(errors(src)).toEqual([]);
});

test("a line in another function or table is wrong", () => {
  expect(errors("gate_Far:1")).toEqual([expect.stringContaining("app/gate.json: transition a -> b: gate_Far:1: not a function of the machine")]);
  expect(errors("gate_Open:11, gate_Other:1")).toEqual([expect.stringContaining("gate_Other:1: the functions of the machine do not use")]);
});

test("a function of a linked machine counts, with a line that holds only a string", () => {
  expect(errors("gate_Child:4")).toHaveLength(1);
  expect(errors("gate_Child:4", "child")).toEqual([]);
});

test("comments, blank lines, directives and lines no program compiles are wrong", () => {
  for (const line of [3, 5, 6, 8, 10]) expect(errors(`gate_Open:${line}`)).toEqual([expect.stringContaining(`line ${line} holds no code`)]);
});

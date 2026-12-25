import { expect, test } from "bun:test";
import { buildCodeGraph } from "../src/calls";
import { ROOT, loadMachines } from "../src/cli";
import { buildKnowledgeGraph, withFunctions } from "../src/graph";
import { type Builds, Sources, loadSources } from "../src/source";

const ALPHA = `#include "beta.h"
#define RUN(x) alpha_Run(x)
extern int (*alpha_Table[2])(int);
/* alpha_Hidden() { */
static int alpha_Helper(int a)
{
	return a; // beta_Close
}

#if defined(ONE) && \\
	!defined(TWO)
int alpha_Run(int a)
#else
long alpha_Run(int a)
#endif
{
	extern void beta_Never(void);
	char brace = '}';
#ifdef ONE
	beta_Open("beta_Close }");
#else
	beta_Set(beta_Close);
#endif
	return alpha_Helper(a);
}

void __stdcall alpha_Start(struct item* p) {
	p->beta_Close = 1;
	RUN(2);
	__asm {
		call beta_Asm ; beta_Close is not called }
	}
}

int alpha_Dispatch(int i) { return alpha_Table[i](i); }
`;
const BETA = `void beta_Open(const char* s) {}
void beta_Close(void) {}
void beta_Set(void (*fn)(void)) {}
void beta_Never(void) {}
void beta_Asm(void) {}
static int alpha_Helper(int a) { return a; }
int (*alpha_Table[2])(int) = {
	alpha_Helper,
	(int (*)(int)) beta_Late,
};
int beta_Late(int a) { return a; }
`;
const files: [string, string][] = [
  ["src/Develop/alpha.c", ALPHA],
  ["src/Develop/beta.c", BETA],
];
const builds: Builds = new Map([
  ["GOLDTL", new Set(["ONE"])],
  ["SERVER", new Set(["ONE", "TWO"])],
]);
const calls = (sources: Sources): string[] => {
  const { nodes, edges } = buildCodeGraph(sources, []);
  return edges.map(([s, t]) => `${nodes[s].id} > ${nodes[t].id}`).sort();
};

test("calls resolve through handlers, macros, tables and static functions", () => {
  expect(calls(new Sources(files, builds, {}))).toEqual(
    [
      "alpha_Dispatch > beta.c:alpha_Helper",
      "alpha_Dispatch > beta_Late",
      "alpha_Run > alpha.c:alpha_Helper",
      "alpha_Run > beta_Close",
      "alpha_Run > beta_Open",
      "alpha_Run > beta_Set",
      "alpha_Start > alpha_Run",
      "alpha_Start > beta_Asm",
    ].sort(),
  );
});

test("a macro and a body with one definition per program call only what that program has", () => {
  const text = `#ifdef TWO
#define OPEN gamma_Server
#else
#define OPEN gamma_Client
#endif
void gamma_Server(void) {}
void gamma_Client(void) {}
#ifdef TWO
void gamma_Run(void) { OPEN(); }
#else
void gamma_Run(int a) { OPEN(); }
#endif
`;
  const rows = {
    "GOLDTL.0x00401000": { name: "gamma_Run", file: "src/Develop/gamma.c" },
    "SERVER.0x10001000": { name: "gamma_Run", file: "src/Develop/gamma.c" },
  };
  const sources = new Sources([["src/Develop/gamma.c", text]], builds, rows);
  expect(calls(sources)).toEqual(["SERVER.gamma_Run > gamma_Server", "gamma_Run > gamma_Client"]);
  const source = { function: "gamma_Run", module: "SERVER", va: "0x10001000", basis: "source" as const };
  const { nodes } = buildCodeGraph(sources, [{ id: "server-machine", sources: [source] }]);
  expect(nodes.filter((n) => n.machines.length).map((n) => [n.id, n.line, n.end, n.targets])).toEqual([["SERVER.gamma_Run", 9, 9, ["SERVER"]]]);
});

test("the graph of the game holds its functions, calls and models", () => {
  const { machines } = loadMachines();
  const code = buildCodeGraph(loadSources(ROOT), machines);
  expect(code.nodes.length).toBeGreaterThan(5000);
  expect(code.edges.length).toBeGreaterThan(20_000);
  const base = buildKnowledgeGraph(machines, []);
  const graph = withFunctions(base, { nodes: code.nodes.map((n) => ({ ...n, slice: "app" })), edges: code.edges });
  expect(new Set(graph.nodes.map((n) => n.id)).size).toBe(machines.length + code.nodes.length);
  expect(graph.edges.filter((e) => e.k === "models").length).toBe(code.nodes.reduce((a, n) => a + n.machines.length, 0));
  expect(graph.edges.every((e) => graph.nodes[e.s] && graph.nodes[e.t])).toBe(true);
}, 30_000);

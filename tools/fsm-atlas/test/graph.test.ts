import { expect, test } from "bun:test";
import { loadMachines } from "../src/cli";
import {
  type EdgeKind,
  buildAdjacency,
  buildKnowledgeGraph,
  collectNeighborhood,
  computeSliceCoupling,
  findShortestPath,
} from "../src/graph";
import type { Curiosity, Machine } from "../src/schema";
import { ForceSimulation, computeSliceAnchors, createSimNodes } from "../src/site/graph-sim";

function stubMachine(id: string, opts: Partial<Machine> & { subsystem: string; level: Machine["level"] }): Machine {
  return {
    id,
    title: id,
    level: opts.level,
    parent: opts.parent ?? null,
    subsystem: opts.subsystem,
    kind: opts.kind ?? "fsm",
    summary: "A test state machine for verifying graph extraction.",
    sources: opts.sources ?? [{ function: `fn_${id.replace(/-/g, "_")}`, file: `${id}.c`, basis: "source" }],
    variables: [],
    events: [{ id: "go", label: "go", doc: "Trigger transition." }],
    initial: "a",
    states: opts.states ?? [
      { id: "a", label: "Start", doc: "Initial state." },
      { id: "b", label: "End", doc: "Final state.", kind: "final" },
    ],
    transitions: opts.transitions ?? [{ from: "a", to: "b", event: "go", doc: "Step forward." }],
    notes: opts.notes,
    findings: opts.findings,
  };
}

test("buildKnowledgeGraph extracts hierarchy, state links, call edges, shared functions, and metadata", () => {
  const root = stubMachine("app-overview", {
    level: 1,
    parent: null,
    subsystem: "app",
    sources: [{ function: "fn_shared", file: "shared.c", basis: "source" }],
    states: [
      { id: "a", label: "Loop", doc: "Runs main loop.", machine: "main-loop" },
      { id: "b", label: "Combat", doc: "Opens combat.", machine: "combat-duel" },
    ],
  });
  const loop = stubMachine("main-loop", {
    level: 2,
    parent: "app-overview",
    subsystem: "app",
    sources: [{ function: "fn_loop", file: "loop.c", basis: "source" }],
    transitions: [{ from: "a", to: "b", event: "go", calls: ["fn_duel"], doc: "Starts duel." }],
    findings: ["Native returns 1 instead of 0."],
  });
  const duel = stubMachine("combat-duel", {
    level: 2,
    parent: "game-rules-overview",
    subsystem: "game-rules",
    sources: [{ function: "fn_duel", file: "duel.c", basis: "source" }],
  });
  const duelSub = stubMachine("combat-duel-hit", {
    level: 3,
    parent: "combat-duel",
    subsystem: "game-rules",
    sources: [{ function: "fn_duel", file: "duel.c", basis: "source" }],
  });
  const curios: Curiosity[] = [
    {
      title: "Duel skip",
      category: "bug",
      machine: "combat-duel",
      machines: ["main-loop"],
      text: "A duel can end on frame zero.",
      evidence: ["duel.c:10"],
      basis: "source",
    },
  ];

  const g = buildKnowledgeGraph([root, loop, duel, duelSub], curios);
  const idx = new Map(g.nodes.map((n, i) => [n.id, i]));

  expect(g.nodes[idx.get("combat-duel") as number].curiosities).toBe(1);
  expect(g.nodes[idx.get("main-loop") as number].curiosities).toBe(1);
  expect(g.nodes[idx.get("main-loop") as number].findings).toBe(1);

  // Hierarchy edge annotated with state label from app-overview -> main-loop
  const hier = g.edges.find((e) => e.k === "hierarchy" && e.s === idx.get("app-overview") && e.t === idx.get("main-loop"));
  expect(hier?.w).toEqual(["Loop"]);

  // Cross-hierarchy state.machine link from app-overview -> combat-duel
  const link = g.edges.find((e) => e.k === "link" && e.s === idx.get("app-overview") && e.t === idx.get("combat-duel"));
  expect(link?.w).toEqual(["Combat"]);

  // Call edge resolves fn_duel to the most specific owner (level 3 combat-duel-hit)
  const call = g.edges.find((e) => e.k === "calls" && e.s === idx.get("main-loop") && e.t === idx.get("combat-duel-hit"));
  expect(call?.w).toEqual(["fn_duel"]);

  // Shared source function edge between non-hub combat-duel and combat-duel-hit
  const shared = g.edges.find((e) => e.k === "shared");
  expect(shared?.w).toEqual(["fn_duel"]);
});

test("neighborhood, shortest path, and slice coupling work over filtered edge kinds", () => {
  const m0 = stubMachine("m-a", { level: 2, parent: null, subsystem: "alpha" });
  const m1 = stubMachine("m-b", { level: 2, parent: "m-a", subsystem: "beta" });
  const m2 = stubMachine("m-c", {
    level: 2,
    parent: "m-b",
    subsystem: "gamma",
    transitions: [{ from: "a", to: "b", event: "go", calls: ["fn_m_a"], doc: "Calls back." }],
  });
  const g = buildKnowledgeGraph([m0, m1, m2], []);
  const adjAll = buildAdjacency(g.nodes.length, g.edges, new Set<EdgeKind>(["hierarchy", "calls"]));

  const ego1 = collectNeighborhood(adjAll, 0, 1);
  expect([...ego1.entries()].sort((a, b) => a[0] - b[0])).toEqual([
    [0, 0],
    [1, 1],
    [2, 1],
  ]);

  const dirPath = findShortestPath(adjAll, 0, 2, true);
  expect(dirPath?.nodes).toEqual([0, 1, 2]);
  const undirPath = findShortestPath(adjAll, 0, 2, false);
  expect(undirPath?.nodes).toEqual([0, 2]);

  const bridges = computeSliceCoupling(g.edges, ["alpha", "beta", "gamma"], new Set<EdgeKind>(["hierarchy", "calls"]));
  expect(bridges).toEqual([
    { a: "alpha", b: "beta", count: 1 },
    { a: "alpha", b: "gamma", count: 1 },
    { a: "beta", b: "gamma", count: 1 },
  ]);
});

test("force simulation settles atlas graph cleanly without NaN coordinates", () => {
  const { machines } = loadMachines();
  const g = buildKnowledgeGraph(machines, []);
  expect(g.nodes.length).toBe(machines.length);
  expect(g.edges.length).toBeGreaterThan(4000);

  const byId = new Map(machines.map((m) => [m.id, m]));
  const subs = g.nodes.map((n) => byId.get(n.id)?.subsystem ?? "unknown");
  const anchors = computeSliceAnchors(subs);
  const nodes = createSimNodes(
    g.nodes.map((n, idx) => {
      const m = byId.get(n.id) as Machine;
      return { idx, level: m.level, subsystem: m.subsystem, radius: 5, mass: 2 };
    }),
    anchors,
  );
  const sim = new ForceSimulation(nodes);
  for (let i = 0; i < 10; i++) {
    sim.step(g.edges, { clusterPull: 0.028, repulsion: 2100, egoSeed: null, egoHops: null });
  }
  expect(nodes.every((n) => Number.isFinite(n.x) && Number.isFinite(n.y))).toBe(true);
});

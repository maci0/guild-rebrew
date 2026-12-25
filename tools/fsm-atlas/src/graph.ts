import type { Curiosity, Machine } from "./schema";

// Hub machines summarize a slice or system rather than owning individual functions.
const isHubMachine = (id: string): boolean => /^(map|game)-|-overview$/.test(id);

export type EdgeKind = "hierarchy" | "calls" | "link" | "shared" | "models" | "code";

export type GraphNodeMeta = {
  id: string;
  curiosities: number;
  findings: number;
  notes: number;
  stateVar?: string;
};

export type GraphEdge = {
  s: number;
  t: number;
  k: EdgeKind;
  w?: string[];
};

export type KnowledgeGraph = {
  nodes: GraphNodeMeta[];
  edges: GraphEdge[];
};

export type Adjacency = {
  out: GraphEdge[][];
  inc: GraphEdge[][];
};

export type GraphPath = {
  nodes: number[];
  edges: GraphEdge[];
};

export type SliceBridge = {
  a: string;
  b: string;
  count: number;
};

// One C function with the machines that model it and the programs that contain it.
export type FunctionInfo = { id: string; name: string; file: string; line: number; end: number; slice: string; targets: string[]; machines: string[] };
export type FunctionData = { nodes: FunctionInfo[]; edges: [number, number][] };

// The machine graph with the C functions behind it: "models" joins a machine to its functions, "code" is a call in the source.
export function withFunctions(graph: KnowledgeGraph, functions: FunctionData): KnowledgeGraph {
  const first = graph.nodes.length;
  const machineAt = new Map(graph.nodes.map((n, i) => [n.id, i]));
  return {
    nodes: [...graph.nodes, ...functions.nodes.map((f) => ({ id: f.id, curiosities: 0, findings: 0, notes: 0 }))],
    edges: [
      ...graph.edges,
      ...functions.nodes.flatMap((f, i) =>
        f.machines.flatMap((id): GraphEdge[] => {
          const s = machineAt.get(id);
          return s === undefined ? [] : [{ s, t: first + i, k: "models" }];
        }),
      ),
      ...functions.edges.map(([s, t]): GraphEdge => ({ s: first + s, t: first + t, k: "code" })),
    ],
  };
}

// Build the cross-machine knowledge graph from validated machines and curiosities.
export function buildKnowledgeGraph(machines: Machine[], curiosities: Curiosity[]): KnowledgeGraph {
  const sorted = [...machines].sort((a, b) => a.id.localeCompare(b.id));
  const idx = new Map<string, number>();
  sorted.forEach((m, i) => idx.set(m.id, i));

  const curioCount = new Map<string, number>();
  for (const c of curiosities) {
    const ids = new Set([c.machine, ...(c.machines ?? [])]);
    for (const id of ids) curioCount.set(id, (curioCount.get(id) ?? 0) + 1);
  }

  const nodes: GraphNodeMeta[] = sorted.map((m) => ({
    id: m.id,
    curiosities: curioCount.get(m.id) ?? 0,
    findings: m.findings?.length ?? 0,
    notes: m.notes?.length ?? 0,
    ...(m.stateVar ? { stateVar: m.stateVar } : {}),
  }));

  // Most specific machine per function (highest level first, then id) matches app.ts fnLinks.
  const fnPrimary = new Map<string, number>();
  const bySpecificity = [...sorted].sort((a, b) => b.level - a.level || a.id.localeCompare(b.id));
  for (const m of bySpecificity) {
    const mi = idx.get(m.id) as number;
    for (const s of m.sources) {
      if (!fnPrimary.has(s.function)) fnPrimary.set(s.function, mi);
    }
  }

  // Collect state.machine labels keyed by `${fromIdx}\t${toIdx}`.
  const stateLinks = new Map<string, Set<string>>();
  for (const m of sorted) {
    const si = idx.get(m.id) as number;
    for (const st of m.states) {
      if (!st.machine) continue;
      const ti = idx.get(st.machine);
      if (ti === undefined || ti === si) continue;
      const key = `${si}\t${ti}`;
      let set = stateLinks.get(key);
      if (!set) {
        set = new Set();
        stateLinks.set(key, set);
      }
      set.add(st.label);
    }
  }

  const edges: GraphEdge[] = [];
  const hierarchyPairs = new Set<string>();

  // 1. Parent -> child hierarchy edges (annotated with state labels when linked from a state).
  for (const m of sorted) {
    if (!m.parent) continue;
    const pi = idx.get(m.parent);
    const ci = idx.get(m.id);
    if (pi === undefined || ci === undefined || pi === ci) continue;
    const key = `${pi}\t${ci}`;
    hierarchyPairs.add(key);
    const labels = stateLinks.get(key);
    edges.push({
      s: pi,
      t: ci,
      k: "hierarchy",
      ...(labels?.size ? { w: [...labels].sort() } : {}),
    });
  }

  // 2. Non-hierarchy state.machine cross-links.
  for (const [key, labels] of [...stateLinks.entries()].sort((a, b) => a[0].localeCompare(b[0]))) {
    if (hierarchyPairs.has(key)) continue;
    const [s, t] = key.split("\t").map(Number);
    edges.push({ s, t, k: "link", w: [...labels].sort() });
  }

  // 3. Transition call edges (machine A calls a function whose primary owner is machine B).
  const callMap = new Map<string, Set<string>>();
  for (const m of sorted) {
    const si = idx.get(m.id) as number;
    for (const tr of m.transitions) {
      for (const fn of tr.calls ?? []) {
        const ti = fnPrimary.get(fn);
        if (ti === undefined || ti === si) continue;
        const key = `${si}\t${ti}`;
        let set = callMap.get(key);
        if (!set) {
          set = new Set();
          callMap.set(key, set);
        }
        set.add(fn);
      }
    }
  }
  for (const [key, fns] of [...callMap.entries()].sort((a, b) => a[0].localeCompare(b[0]))) {
    const [s, t] = key.split("\t").map(Number);
    edges.push({ s, t, k: "calls", w: [...fns].sort() });
  }

  // 4. Undirected shared-function edges between non-hub machines co-located in the same function.
  const fnMembers = new Map<string, number[]>();
  for (const m of sorted) {
    if (isHubMachine(m.id)) continue;
    const mi = idx.get(m.id) as number;
    const seen = new Set<string>();
    for (const s of m.sources) {
      if (seen.has(s.function)) continue;
      seen.add(s.function);
      const list = fnMembers.get(s.function);
      if (list) list.push(mi);
      else fnMembers.set(s.function, [mi]);
    }
  }
  const sharedMap = new Map<string, Set<string>>();
  for (const [fn, members] of fnMembers) {
    if (members.length < 2 || members.length > 16) continue;
    for (let i = 0; i < members.length; i++) {
      for (let j = i + 1; j < members.length; j++) {
        const a = Math.min(members[i], members[j]);
        const b = Math.max(members[i], members[j]);
        const key = `${a}\t${b}`;
        let set = sharedMap.get(key);
        if (!set) {
          set = new Set();
          sharedMap.set(key, set);
        }
        set.add(fn);
      }
    }
  }
  for (const [key, fns] of [...sharedMap.entries()].sort((a, b) => a[0].localeCompare(b[0]))) {
    const [s, t] = key.split("\t").map(Number);
    edges.push({ s, t, k: "shared", w: [...fns].sort() });
  }

  return { nodes, edges };
}

export function buildAdjacency(nodeCount: number, edges: GraphEdge[], allowedKinds?: Set<EdgeKind>): Adjacency {
  const out: GraphEdge[][] = Array.from({ length: nodeCount }, () => []);
  const inc: GraphEdge[][] = Array.from({ length: nodeCount }, () => []);
  for (const e of edges) {
    if (allowedKinds && !allowedKinds.has(e.k)) continue;
    out[e.s].push(e);
    inc[e.t].push(e);
    if (e.k === "shared") {
      out[e.t].push(e);
      inc[e.s].push(e);
    }
  }
  return { out, inc };
}

// Breadth-first ego neighborhood up to `maxHops` steps (traversing both directions).
export function collectNeighborhood(adj: Adjacency, seed: number, maxHops: number): Map<number, number> {
  const dist = new Map<number, number>([[seed, 0]]);
  if (maxHops <= 0) return dist;
  const queue: number[] = [seed];
  let head = 0;
  while (head < queue.length) {
    const cur = queue[head++];
    const d = dist.get(cur) as number;
    if (d >= maxHops) continue;
    for (const e of adj.out[cur]) {
      const next = e.s === cur ? e.t : e.s;
      if (!dist.has(next)) {
        dist.set(next, d + 1);
        queue.push(next);
      }
    }
    for (const e of adj.inc[cur]) {
      const next = e.t === cur ? e.s : e.t;
      if (!dist.has(next)) {
        dist.set(next, d + 1);
        queue.push(next);
      }
    }
  }
  return dist;
}

// Shortest path between two nodes. When directed is false, edges can be traversed either way.
export function findShortestPath(adj: Adjacency, from: number, to: number, directed: boolean): GraphPath | null {
  if (from === to) return { nodes: [from], edges: [] };
  const prev = new Map<number, { from: number; edge: GraphEdge }>();
  const seen = new Set<number>([from]);
  const queue: number[] = [from];
  let head = 0;
  while (head < queue.length) {
    const cur = queue[head++];
    const step = (e: GraphEdge, next: number): boolean => {
      if (seen.has(next)) return false;
      seen.add(next);
      prev.set(next, { from: cur, edge: e });
      if (next === to) return true;
      queue.push(next);
      return false;
    };
    for (const e of adj.out[cur]) {
      const next = e.s === cur ? e.t : e.s;
      if (step(e, next)) {
        return reconstructPath(prev, from, to);
      }
    }
    if (!directed) {
      for (const e of adj.inc[cur]) {
        const next = e.t === cur ? e.s : e.t;
        if (step(e, next)) {
          return reconstructPath(prev, from, to);
        }
      }
    }
  }
  return null;
}

function reconstructPath(prev: Map<number, { from: number; edge: GraphEdge }>, from: number, to: number): GraphPath {
  const nodes: number[] = [to];
  const edges: GraphEdge[] = [];
  let cur = to;
  while (cur !== from) {
    const p = prev.get(cur) as { from: number; edge: GraphEdge };
    edges.unshift(p.edge);
    nodes.unshift(p.from);
    cur = p.from;
  }
  return { nodes, edges };
}

// Count cross-subsystem connections for active edge kinds.
export function computeSliceCoupling(edges: GraphEdge[], subsystems: string[], allowedKinds?: Set<EdgeKind>): SliceBridge[] {
  const counts = new Map<string, number>();
  for (const e of edges) {
    if (allowedKinds && !allowedKinds.has(e.k)) continue;
    const sa = subsystems[e.s];
    const sb = subsystems[e.t];
    if (!sa || !sb || sa === sb) continue;
    const [a, b] = sa < sb ? [sa, sb] : [sb, sa];
    const key = `${a}\t${b}`;
    counts.set(key, (counts.get(key) ?? 0) + 1);
  }
  return [...counts.entries()]
    .map(([key, count]) => {
      const [a, b] = key.split("\t");
      return { a, b, count };
    })
    .sort((x, y) => y.count - x.count || x.a.localeCompare(y.a) || x.b.localeCompare(y.b));
}

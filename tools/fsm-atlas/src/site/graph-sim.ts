import type { EdgeKind, GraphEdge } from "../graph";

export type SimNode = {
  idx: number;
  x: number;
  y: number;
  vx: number;
  vy: number;
  anchorX: number;
  anchorY: number;
  radius: number;
  mass: number;
  level: number;
  subsystem: string;
  pinned: boolean;
  visible: boolean;
};

const MAX_DEPTH = 22;
// A cell acts as one body when its size over its distance is below this; coarser for very large graphs.
const THETA = 0.78;
const THETA_LARGE = 1.15;
const LARGE = 3000;
const GOLDEN_ANGLE = Math.PI * (3 - Math.sqrt(5));

export type SliceAnchor = {
  slice: string;
  x: number;
  y: number;
  count: number;
};

// Arrange subsystem anchors around a ring, allocating angular width by sqrt(machine count).
export function computeSliceAnchors(subsystems: string[]): Map<string, SliceAnchor> {
  const counts = new Map<string, number>();
  for (const s of subsystems) counts.set(s, (counts.get(s) ?? 0) + 1);
  const slices = [...counts.keys()].sort();
  const weights = slices.map((s) => Math.sqrt(counts.get(s) ?? 1) + 1.2);
  const total = weights.reduce((a, b) => a + b, 0) || 1;
  const ringRadius = 720;
  const anchors = new Map<string, SliceAnchor>();
  let angle = -Math.PI / 2;
  slices.forEach((slice, i) => {
    const span = (weights[i] / total) * Math.PI * 2;
    const mid = angle + span / 2;
    anchors.set(slice, {
      slice,
      x: Math.cos(mid) * ringRadius,
      y: Math.sin(mid) * ringRadius,
      count: counts.get(slice) ?? 0,
    });
    angle += span;
  });
  return anchors;
}

export function createSimNodes(
  specs: { idx: number; level: number; subsystem: string; radius: number; mass: number }[],
  anchors: Map<string, SliceAnchor>,
): SimNode[] {
  const perSlice = new Map<string, number>();
  return specs.map((sp) => {
    const anchor = anchors.get(sp.subsystem) ?? { x: 0, y: 0, count: 1, slice: sp.subsystem };
    const n = perSlice.get(sp.subsystem) ?? 0;
    perSlice.set(sp.subsystem, n + 1);
    let x: number;
    let y: number;
    if (sp.level === 0) {
      const a = n * ((Math.PI * 2) / 3) - Math.PI / 2;
      x = Math.cos(a) * 85;
      y = Math.sin(a) * 85;
    } else if (sp.level === 1) {
      x = anchor.x * 0.72;
      y = anchor.y * 0.72;
    } else {
      const a = n * GOLDEN_ANGLE;
      const r = 24 + Math.sqrt(n + 1) * 26 + (sp.level - 2) * 14;
      x = anchor.x + Math.cos(a) * r;
      y = anchor.y + Math.sin(a) * r;
    }
    return {
      idx: sp.idx,
      x,
      y,
      vx: 0,
      vy: 0,
      anchorX: sp.level === 0 ? 0 : anchor.x,
      anchorY: sp.level === 0 ? 0 : anchor.y,
      radius: sp.radius,
      mass: sp.mass,
      level: sp.level,
      subsystem: sp.subsystem,
      pinned: false,
      visible: true,
    };
  });
}

// Barnes-Hut quadtree in flat arrays: a full graph has thousands of nodes and rebuilds the tree every frame.
class QuadTree {
  private count = 0;
  private x0 = new Float64Array(0);
  private y0 = new Float64Array(0);
  private size = new Float64Array(0);
  private cx = new Float64Array(0);
  private cy = new Float64Array(0);
  private mass = new Float64Array(0);
  // Node held by a leaf, or -1.
  private leaf = new Int32Array(0);
  // Whether the cell has children. A child slot holds a cell number, 0 when empty.
  private split = new Uint8Array(0);
  private child = new Int32Array(0);
  private readonly stack = new Int32Array(4 * (MAX_DEPTH + 2));

  build(nodes: readonly SimNode[], x0: number, y0: number, size: number): void {
    // Every insertion opens at most MAX_DEPTH cells; the arrays grow when a deep tree needs more.
    this.reserve(Math.max(64, nodes.length * 4));
    this.count = 0;
    this.cell(x0, y0, size);
    for (let i = 0; i < nodes.length; i++) this.insert(nodes, i);
  }

  private reserve(cells: number): void {
    if (cells <= this.mass.length) return;
    const grow = <T extends Float64Array | Int32Array | Uint8Array>(old: T, length: number): T => {
      const next = new (old.constructor as new (n: number) => T)(length);
      next.set(old);
      return next;
    };
    this.x0 = grow(this.x0, cells);
    this.y0 = grow(this.y0, cells);
    this.size = grow(this.size, cells);
    this.cx = grow(this.cx, cells);
    this.cy = grow(this.cy, cells);
    this.mass = grow(this.mass, cells);
    this.leaf = grow(this.leaf, cells);
    this.split = grow(this.split, cells);
    this.child = grow(this.child, cells * 4);
  }

  private cell(x0: number, y0: number, size: number): number {
    if (this.count === this.mass.length) this.reserve(this.count * 2);
    const c = this.count++;
    this.x0[c] = x0;
    this.y0[c] = y0;
    this.size[c] = size;
    this.cx[c] = this.cy[c] = this.mass[c] = 0;
    this.leaf[c] = -1;
    this.split[c] = 0;
    this.child.fill(0, c * 4, c * 4 + 4);
    return c;
  }

  private childFor(c: number, x: number, y: number): number {
    const half = this.size[c] * 0.5;
    const east = x >= this.x0[c] + half ? 1 : 0;
    const south = y >= this.y0[c] + half ? 1 : 0;
    const slot = c * 4 + east + south * 2;
    if (!this.child[slot]) {
      const made = this.cell(this.x0[c] + east * half, this.y0[c] + south * half, half);
      this.child[slot] = made;
    }
    return this.child[slot];
  }

  private add(c: number, n: SimNode): void {
    const total = this.mass[c] + n.mass;
    this.cx[c] = (this.cx[c] * this.mass[c] + n.x * n.mass) / total;
    this.cy[c] = (this.cy[c] * this.mass[c] + n.y * n.mass) / total;
    this.mass[c] = total;
  }

  private insert(nodes: readonly SimNode[], i: number): void {
    const n = nodes[i];
    let c = 0;
    for (let depth = 0; ; depth++) {
      const empty = this.mass[c] === 0;
      this.add(c, n);
      if (empty) {
        this.leaf[c] = i;
        return;
      }
      if (depth >= MAX_DEPTH) return;
      if (!this.split[c]) {
        this.split[c] = 1;
        const held = this.leaf[c];
        this.leaf[c] = -1;
        const down = this.childFor(c, nodes[held].x, nodes[held].y);
        this.add(down, nodes[held]);
        this.leaf[down] = held;
      }
      c = this.childFor(c, n.x, n.y);
    }
  }

  // Push node `i` away from all others; a far cell acts as one body.
  repel(n: SimNode, i: number, strength: number, theta: number): void {
    const { stack, child, cx, cy, mass, size, leaf, split } = this;
    let top = 0;
    stack[top++] = 0;
    while (top > 0) {
      const c = stack[--top];
      if (leaf[c] === i) continue;
      const dx = n.x - cx[c];
      const dy = n.y - cy[c];
      const distSq = dx * dx + dy * dy + 24;
      if (!split[c] || (size[c] * size[c]) / distSq < theta * theta) {
        const force = (strength * mass[c]) / (distSq * Math.sqrt(distSq));
        n.vx += dx * force;
        n.vy += dy * force;
        continue;
      }
      for (let k = c * 4; k < c * 4 + 4; k++) if (child[k]) stack[top++] = child[k];
    }
  }
}

export type ForceConfig = {
  clusterPull: number;
  repulsion: number;
  egoSeed: number | null;
  egoHops: Map<number, number> | null;
};

const EDGE_REST: Record<EdgeKind, number> = {
  hierarchy: 58,
  shared: 48,
  link: 92,
  calls: 132,
  models: 44,
  code: 84,
};

const EDGE_STIFF: Record<EdgeKind, number> = {
  hierarchy: 0.12,
  shared: 0.09,
  link: 0.055,
  calls: 0.02,
  models: 0.07,
  code: 0.02,
};

export class ForceSimulation {
  nodes: SimNode[];
  alpha = 1;
  readonly alphaMin = 0.004;
  readonly alphaDecay = 0.988;
  readonly damping = 0.82;
  private readonly tree = new QuadTree();

  constructor(nodes: SimNode[]) {
    this.nodes = nodes;
  }

  reheat(target = 0.55): void {
    this.alpha = Math.max(this.alpha, target);
  }

  step(activeEdges: GraphEdge[], cfg: ForceConfig): boolean {
    if (this.alpha < this.alphaMin) return false;
    const vis: SimNode[] = [];
    let minX = Infinity;
    let minY = Infinity;
    let maxX = -Infinity;
    let maxY = -Infinity;
    for (const n of this.nodes) {
      if (!n.visible) continue;
      vis.push(n);
      if (n.x < minX) minX = n.x;
      if (n.y < minY) minY = n.y;
      if (n.x > maxX) maxX = n.x;
      if (n.y > maxY) maxY = n.y;
    }
    if (!vis.length) {
      this.alpha = 0;
      return false;
    }

    // Build quadtree covering visible bounds.
    const span = Math.max(maxX - minX, maxY - minY, 200) + 40;
    const cx = (minX + maxX) * 0.5;
    const cy = (minY + maxY) * 0.5;
    this.tree.build(vis, cx - span * 0.5, cy - span * 0.5, span);

    const alpha = this.alpha;
    const compact = vis.length < 180;
    const theta = vis.length > LARGE ? THETA_LARGE : THETA;
    const repStrength = cfg.repulsion * (compact ? 1.5 : 1) * alpha;

    // 1. Repulsion + cluster/radial gravity.
    for (let i = 0; i < vis.length; i++) {
      const n = vis[i];
      if (n.pinned) continue;
      this.tree.repel(n, i, repStrength, theta);
      if (cfg.egoSeed !== null && cfg.egoHops) {
        const hop = cfg.egoHops.get(n.idx);
        if (n.idx === cfg.egoSeed) {
          n.vx += (0 - n.x) * 0.16 * alpha;
          n.vy += (0 - n.y) * 0.16 * alpha;
        } else if (hop !== undefined) {
          const ringStep = vis.length > 35 ? 195 : 155;
          const targetR = hop * ringStep;
          const d = Math.hypot(n.x, n.y) || 1;
          const pull = (targetR - d) * 0.045 * alpha;
          n.vx += (n.x / d) * pull;
          n.vy += (n.y / d) * pull;
        }
      } else {
        const pull = (n.level === 0 ? 0.06 : cfg.clusterPull) * alpha;
        n.vx += (n.anchorX - n.x) * pull;
        n.vy += (n.anchorY - n.y) * pull;
        // Very light global centering so isolated clusters never drift away.
        n.vx += -n.x * 0.0025 * alpha;
        n.vy += -n.y * 0.0025 * alpha;
      }
    }

    // 2. Spring attraction along visible edges.
    const stiffBoost = compact ? 1.65 : 1;
    for (const e of activeEdges) {
      const a = this.nodes[e.s];
      const b = this.nodes[e.t];
      if (!a.visible || !b.visible) continue;
      const dx = b.x - a.x;
      const dy = b.y - a.y;
      const dist = Math.hypot(dx, dy) || 0.01;
      const rest = EDGE_REST[e.k] * (compact ? 1.15 : 1);
      const diff = (dist - rest) / dist;
      const k = EDGE_STIFF[e.k] * stiffBoost * alpha;
      const fx = dx * diff * k;
      const fy = dy * diff * k;
      if (!a.pinned) {
        a.vx += fx;
        a.vy += fy;
      }
      if (!b.pinned) {
        b.vx -= fx;
        b.vy -= fy;
      }
    }

    // 3. Integrate velocities with clamping and damping.
    const maxStep = 45;
    for (const n of vis) {
      if (n.pinned) {
        n.vx = 0;
        n.vy = 0;
        continue;
      }
      n.vx *= this.damping;
      n.vy *= this.damping;
      const spd = Math.hypot(n.vx, n.vy);
      if (spd > maxStep) {
        n.vx = (n.vx / spd) * maxStep;
        n.vy = (n.vy / spd) * maxStep;
      }
      n.x += n.vx;
      n.y += n.vy;
    }

    this.alpha *= this.alphaDecay;
    return this.alpha >= this.alphaMin;
  }
}

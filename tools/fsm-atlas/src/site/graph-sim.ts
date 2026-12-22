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

type Quad = {
  x0: number;
  y0: number;
  x1: number;
  y1: number;
  cx: number;
  cy: number;
  mass: number;
  node: SimNode | null;
  children: (Quad | null)[] | null;
};

const MAX_DEPTH = 22;
const THETA = 0.78;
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

function makeQuad(x0: number, y0: number, x1: number, y1: number): Quad {
  return { x0, y0, x1, y1, cx: 0, cy: 0, mass: 0, node: null, children: null };
}

function insertQuad(q: Quad, node: SimNode, depth: number): void {
  const totalMass = q.mass + node.mass;
  q.cx = (q.cx * q.mass + node.x * node.mass) / totalMass;
  q.cy = (q.cy * q.mass + node.y * node.mass) / totalMass;
  q.mass = totalMass;

  if (!q.children && !q.node) {
    q.node = node;
    return;
  }
  if (depth >= MAX_DEPTH) return;

  const mx = (q.x0 + q.x1) * 0.5;
  const my = (q.y0 + q.y1) * 0.5;
  const place = (n: SimNode): void => {
    const east = n.x >= mx ? 1 : 0;
    const south = n.y >= my ? 2 : 0;
    const ci = east + south;
    const kids = q.children as (Quad | null)[];
    let child = kids[ci];
    if (!child) {
      child = makeQuad(east ? mx : q.x0, south ? my : q.y0, east ? q.x1 : mx, south ? q.y1 : my);
      kids[ci] = child;
    }
    insertQuad(child, n, depth + 1);
  };

  if (!q.children) {
    q.children = [null, null, null, null];
    const prev = q.node;
    q.node = null;
    if (prev) place(prev);
  }
  place(node);
}

function applyRepulsion(q: Quad, node: SimNode, strength: number): void {
  if (q.mass === 0) return;
  if (q.node === node && !q.children) return;
  const dx = node.x - q.cx;
  const dy = node.y - q.cy;
  const distSq = dx * dx + dy * dy + 24;
  const size = q.x1 - q.x0;
  if (!q.children || (size * size) / distSq < THETA * THETA) {
    const dist = Math.sqrt(distSq);
    const force = (strength * q.mass) / distSq;
    node.vx += (dx / dist) * force;
    node.vy += (dy / dist) * force;
    return;
  }
  for (const child of q.children) {
    if (child) applyRepulsion(child, node, strength);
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
};

const EDGE_STIFF: Record<EdgeKind, number> = {
  hierarchy: 0.12,
  shared: 0.09,
  link: 0.055,
  calls: 0.02,
};

export class ForceSimulation {
  nodes: SimNode[];
  alpha = 1;
  readonly alphaMin = 0.004;
  readonly alphaDecay = 0.988;
  readonly damping = 0.82;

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
    const root = makeQuad(cx - span * 0.5, cy - span * 0.5, cx + span * 0.5, cy + span * 0.5);
    for (const n of vis) insertQuad(root, n, 0);

    const alpha = this.alpha;
    const compact = vis.length < 180;
    const repStrength = cfg.repulsion * (compact ? 1.5 : 1) * alpha;

    // 1. Repulsion + cluster/radial gravity.
    for (const n of vis) {
      if (n.pinned) continue;
      applyRepulsion(root, n, repStrength);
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

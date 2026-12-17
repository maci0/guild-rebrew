// Guard and action language shared by the validator and the site simulator.
// Integers are 32-bit signed, as in the game's C. No eval: a hand-written parser.

export type Env = Record<string, number>;

type Tok = { t: "num" | "id" | "op" | "end"; v: string; pos: number };

const OPS = [
  "<<=", ">>=", "&&", "||", "==", "!=", "<=", ">=", "<<", ">>", "+=", "-=", "*=", "/=", "%=",
  "|=", "&=", "^=", "++", "--", "+", "-", "*", "/", "%", "<", ">", "!", "~", "&", "|", "^",
  "(", ")", "?", ":", "=", ",",
];

function lex(src: string): Tok[] {
  const out: Tok[] = [];
  let i = 0;
  while (i < src.length) {
    const c = src[i];
    if (/\s/.test(c)) {
      i++;
      continue;
    }
    const num = /^(0[xX][0-9a-fA-F]+|\d+)/.exec(src.slice(i));
    if (num) {
      out.push({ t: "num", v: num[0], pos: i });
      i += num[0].length;
      continue;
    }
    const id = /^[A-Za-z_][A-Za-z0-9_.]*/.exec(src.slice(i));
    if (id) {
      out.push({ t: "id", v: id[0], pos: i });
      i += id[0].length;
      continue;
    }
    const op = OPS.find((o) => src.startsWith(o, i));
    if (!op) throw new Error(`unexpected '${c}' at ${i} in "${src}"`);
    out.push({ t: "op", v: op, pos: i });
    i += op.length;
  }
  out.push({ t: "end", v: "", pos: src.length });
  return out;
}

export type Node =
  | { k: "num"; v: number }
  | { k: "var"; name: string }
  | { k: "un"; op: string; a: Node }
  | { k: "bin"; op: string; a: Node; b: Node }
  | { k: "cond"; c: Node; a: Node; b: Node }
  | { k: "call"; fn: string; args: Node[] };

const BIN_PREC: Record<string, number> = {
  "||": 1, "&&": 2, "|": 3, "^": 4, "&": 5, "==": 6, "!=": 6,
  "<": 7, "<=": 7, ">": 7, ">=": 7, "<<": 8, ">>": 8, "+": 9, "-": 9, "*": 10, "/": 10, "%": 10,
};
const FUNCS: Record<string, number> = { min: 2, max: 2, abs: 1 };

class Parser {
  i = 0;
  constructor(private toks: Tok[], private src: string) {}
  peek(): Tok {
    return this.toks[this.i];
  }
  next(): Tok {
    return this.toks[this.i++];
  }
  isOp(v: string): boolean {
    const t = this.peek();
    return t.t === "op" && t.v === v;
  }
  expect(v: string): void {
    if (!this.isOp(v)) throw new Error(`expected '${v}' at ${this.peek().pos} in "${this.src}"`);
    this.i++;
  }
  ternary(): Node {
    const c = this.binary(1);
    if (!this.isOp("?")) return c;
    this.i++;
    const a = this.ternary();
    this.expect(":");
    const b = this.ternary();
    return { k: "cond", c, a, b };
  }
  binary(min: number): Node {
    let left = this.unary();
    for (;;) {
      const t = this.peek();
      const prec = t.t === "op" ? BIN_PREC[t.v] : undefined;
      if (prec === undefined || prec < min) return left;
      this.i++;
      const right = this.binary(prec + 1);
      left = { k: "bin", op: t.v, a: left, b: right };
    }
  }
  unary(): Node {
    const t = this.peek();
    if (t.t === "op" && (t.v === "!" || t.v === "~" || t.v === "-" || t.v === "+")) {
      this.i++;
      return { k: "un", op: t.v, a: this.unary() };
    }
    return this.primary();
  }
  primary(): Node {
    const t = this.next();
    if (t.t === "num") return { k: "num", v: Number(t.v) | 0 };
    if (t.t === "id") {
      if (this.isOp("(")) {
        const arity = FUNCS[t.v];
        if (arity === undefined) throw new Error(`unknown function '${t.v}' in "${this.src}"`);
        this.i++;
        const args: Node[] = [];
        if (!this.isOp(")")) {
          args.push(this.ternary());
          while (this.isOp(",")) {
            this.i++;
            args.push(this.ternary());
          }
        }
        this.expect(")");
        if (args.length !== arity) throw new Error(`${t.v} takes ${arity} argument(s) in "${this.src}"`);
        return { k: "call", fn: t.v, args };
      }
      return { k: "var", name: t.v };
    }
    if (t.t === "op" && t.v === "(") {
      const e = this.ternary();
      this.expect(")");
      return e;
    }
    throw new Error(`unexpected '${t.v || "end"}' at ${t.pos} in "${this.src}"`);
  }
}

export function parseExpr(src: string): Node {
  const p = new Parser(lex(src), src);
  const n = p.ternary();
  if (p.peek().t !== "end") throw new Error(`trailing '${p.peek().v}' at ${p.peek().pos} in "${src}"`);
  return n;
}

export type Action = { target: string; op: string; value: Node };

const ASSIGN = ["=", "+=", "-=", "*=", "/=", "%=", "|=", "&=", "^=", "<<=", ">>="];

export function parseAction(src: string): Action {
  const toks = lex(src);
  const p = new Parser(toks, src);
  const id = p.next();
  if (id.t !== "id") throw new Error(`action must start with a variable in "${src}"`);
  const op = p.next();
  if (op.t === "op" && (op.v === "++" || op.v === "--")) {
    if (p.peek().t !== "end") throw new Error(`trailing input in "${src}"`);
    return { target: id.v, op: op.v === "++" ? "+=" : "-=", value: { k: "num", v: 1 } };
  }
  if (op.t !== "op" || !ASSIGN.includes(op.v)) throw new Error(`expected assignment operator in "${src}"`);
  const value = p.ternary();
  if (p.peek().t !== "end") throw new Error(`trailing '${p.peek().v}' in "${src}"`);
  return { target: id.v, op: op.v, value };
}

export function evalNode(n: Node, env: Env): number {
  switch (n.k) {
    case "num":
      return n.v;
    case "var": {
      const v = env[n.name];
      if (v === undefined) throw new Error(`undefined variable '${n.name}'`);
      return v | 0;
    }
    case "un": {
      const a = evalNode(n.a, env);
      if (n.op === "!") return a === 0 ? 1 : 0;
      if (n.op === "~") return ~a;
      if (n.op === "-") return -a | 0;
      return a;
    }
    case "cond":
      return evalNode(n.c, env) !== 0 ? evalNode(n.a, env) : evalNode(n.b, env);
    case "call": {
      const a = n.args.map((x) => evalNode(x, env));
      if (n.fn === "min") return Math.min(a[0], a[1]);
      if (n.fn === "max") return Math.max(a[0], a[1]);
      return Math.abs(a[0]) | 0;
    }
    case "bin": {
      if (n.op === "&&") return evalNode(n.a, env) !== 0 && evalNode(n.b, env) !== 0 ? 1 : 0;
      if (n.op === "||") return evalNode(n.a, env) !== 0 || evalNode(n.b, env) !== 0 ? 1 : 0;
      return binop(n.op, evalNode(n.a, env), evalNode(n.b, env));
    }
  }
}

function binop(op: string, a: number, b: number): number {
  switch (op) {
    case "+": return (a + b) | 0;
    case "-": return (a - b) | 0;
    case "*": return Math.imul(a, b);
    case "/":
      if (b === 0) throw new Error("division by zero");
      return (a / b) | 0;
    case "%":
      if (b === 0) throw new Error("modulo by zero");
      return (a % b) | 0;
    case "<<": return a << (b & 31);
    case ">>": return a >> (b & 31);
    case "&": return a & b;
    case "|": return a | b;
    case "^": return a ^ b;
    case "==": return a === b ? 1 : 0;
    case "!=": return a !== b ? 1 : 0;
    case "<": return a < b ? 1 : 0;
    case "<=": return a <= b ? 1 : 0;
    case ">": return a > b ? 1 : 0;
    case ">=": return a >= b ? 1 : 0;
  }
  throw new Error(`unknown operator ${op}`);
}

export function runAction(a: Action, env: Env): void {
  const rhs = evalNode(a.value, env);
  if (a.op === "=") {
    env[a.target] = rhs;
    return;
  }
  const cur = env[a.target];
  if (cur === undefined) throw new Error(`undefined variable '${a.target}'`);
  env[a.target] = binop(a.op.slice(0, -1), cur | 0, rhs);
}

export function varsOf(n: Node, out: Set<string> = new Set()): Set<string> {
  if (n.k === "var") out.add(n.name);
  else if (n.k === "un") varsOf(n.a, out);
  else if (n.k === "bin") {
    varsOf(n.a, out);
    varsOf(n.b, out);
  } else if (n.k === "cond") {
    varsOf(n.c, out);
    varsOf(n.a, out);
    varsOf(n.b, out);
  } else if (n.k === "call") for (const a of n.args) varsOf(a, out);
  return out;
}

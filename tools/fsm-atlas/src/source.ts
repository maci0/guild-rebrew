import { readFileSync, readdirSync } from "node:fs";
import { join } from "node:path";

// Finds every definition in the C sources: where it starts and ends, and which programs
// compile it. References of the atlas count lines from the start of a definition.

// The programs, in the order in which one of them stands for a body that several share.
export const MODULES = ["GOLDTL", "GOLDDETL", "GOLD", "GOLDDE", "SERVER", "SERVERDE"] as const;

export type Definition = {
  name: string;
  kind: "function" | "variable" | "type" | "macro" | "declaration";
  path: string;
  // First and last line, from 1. Comments above are not part of it.
  start: number;
  end: number;
  // Modules whose build compiles this text, in the order of the clients given.
  modules: string[];
  // Modules and addresses named by the ADDRESS comments above, as "GOLD 0x00401000".
  addresses: string[];
};

// Macros of the compiler checks on the host; the builds of the programs never set them.
const CHECK_ONLY = ["NOASM", "__clang__"];

// Macros each module's build defines.
export type Builds = Map<string, Set<string>>;

const COMMENT_OR_STRING = /\/\*[\s\S]*?(?:\*\/|$)|\/\/[^\n]*|"(?:[^"\\\n]|\\[\s\S])*"|'(?:[^'\\\n]|\\[\s\S])*'/g;

// Blanks comments, and strings and character constants unless `keepStrings`, so that
// braces and semicolons in them do not count. Every other character keeps its place.
export function blank(text: string, keepStrings = false): string {
  return text.replace(COMMENT_OR_STRING, (s) => (keepStrings && !s.startsWith("/") ? s : s.replace(/[^\n]/g, " ")));
}

type Truth = boolean | undefined;

// Value of a preprocessor condition for one build. Undefined when it depends on a macro
// that no build sets, such as __clang__.
export function condition(expr: string, defined: Set<string>, known: Set<string>): Truth {
  const tokens = expr.match(/defined|\w+|&&|\|\||[!()]|[^\s\w]+/g) ?? [];
  let at = 0;
  const macro = (name: string): Truth => (known.has(name) ? defined.has(name) : undefined);
  const primary = (): Truth => {
    const t = tokens[at++];
    if (t === "!") {
      const v = primary();
      return v === undefined ? undefined : !v;
    }
    if (t === "(") {
      const v = either();
      at++;
      return v;
    }
    if (t === "defined") {
      const paren = tokens[at] === "(";
      if (paren) at++;
      const v = macro(tokens[at++] ?? "");
      if (paren) at++;
      return v;
    }
    if (t !== undefined && /^\d/.test(t)) return Number.parseInt(t) !== 0;
    return undefined;
  };
  const both = (): Truth => {
    let v = primary();
    while (tokens[at] === "&&") {
      at++;
      const w = primary();
      v = v === false || w === false ? false : v && w;
    }
    return v;
  };
  const either = (): Truth => {
    let v = both();
    while (tokens[at] === "||") {
      at++;
      const w = both();
      v = v === true || w === true ? true : v === false && w === false ? false : undefined;
    }
    return v;
  };
  const v = either();
  return at >= tokens.length ? v : undefined;
}

const NOT_A_NAME = new Set(["__declspec", "__attribute__", "__asm", "sizeof"]);
const TYPE_HEAD = /^(?:static\s+|const\s+)*(?:struct|union|enum)\b[^(=]*$/;

function nameOf(head: string, kind: Definition["kind"]): string | undefined {
  if (kind === "type") {
    const tag = /\b(?:struct|union|enum)\s+(\w+)/.exec(head);
    return tag?.[1];
  }
  for (const m of head.matchAll(/(\w+)\s*\(/g)) {
    if (NOT_A_NAME.has(m[1])) continue;
    const after = head.slice(m.index + m[0].length);
    // `void (*pick)(int)`: the first parenthesis follows the type, not the name.
    const pointer = /^\s*(?:(?:__\w+|WINAPI|CALLBACK|APIENTRY)\s*)?\*+\s*(?:const\s+)?(\w+)/.exec(after);
    if (pointer) return pointer[1];
    // `char(fn)(int)`: parentheses around the name suppress macro expansion.
    const grouped = /^\s*(\w+)\s*\)\s*\(/.exec(after);
    return grouped ? grouped[1] : m[1];
  }
  const plain = head.replace(/\[[\s\S]*$/, "");
  return /(\w+)\s*$/.exec(plain)?.[1];
}

type Item = { start: number; head: string; closed: boolean; body: boolean; modules: string[] };
type State = { depth: number; paren: number; item?: Item };
type Frame = { outer: State; first?: State; now: Map<string, Truth>; before: Map<string, Truth> };

/** The definitions of a file. `silent` receives the lines that no program compiles, directives included; `unset` names macros that no program sets. */
export function definitionsOf(path: string, text: string, builds: Builds, silent: Set<number> = new Set(), unset: string[] = []): Definition[] {
  const known = new Set([...[...builds.values()].flatMap((s) => [...s]), ...unset]);
  const raw = text.split("\n");
  const lines = blank(text).split("\n");
  const out: Definition[] = [];
  const frames: Frame[] = [];
  let state: State = { depth: 0, paren: 0 };
  const compiled = (): string[] => [...builds.keys()].filter((m) => frames.every((f) => f.now.get(m) !== false));
  const evaluate = (expr: string): Map<string, Truth> => new Map([...builds].map(([m, defs]) => [m, condition(expr, defs, known)]));
  const addressesAbove = (start: number): string[] => {
    const found: string[] = [];
    let comment = false;
    for (let i = start - 2; i >= 0; i--) {
      const s = raw[i].trim();
      if (lines[i].trim() !== "" || (s === "" && !comment && i < start - 2 && raw[i + 1]?.trim() === "")) break;
      comment = s !== "";
      const m = /ADDRESS:\s*([A-Z]+)\s+(0x[0-9a-fA-F]+)/.exec(s);
      if (m) found.unshift(`${m[1]} 0x${Number.parseInt(m[2], 16).toString(16).padStart(8, "0")}`);
    }
    return found;
  };
  const finish = (end: number): void => {
    const item = state.item as Item;
    state.item = undefined;
    const head = item.head.replace(/\s+/g, " ").trim();
    if (head === "" || head === ";") return;
    let kind: Definition["kind"] = "declaration";
    if (item.body) kind = "function";
    else if (/^typedef\b/.test(head)) kind = "type";
    else if (item.closed && TYPE_HEAD.test(head)) kind = "type";
    else if (!/^extern\b|^(?:struct|union|enum)\s+\w+$/.test(head) && (item.closed || !/\w\s*\((?!\s*(?:(?:__\w+|WINAPI|CALLBACK|APIENTRY)\s*)?\*)/.test(head))) kind = "variable";
    const name = kind === "type" && /^typedef\b/.test(head) ? (/(\w+)\s*$/.exec(head.replace(/\[[^\]]*\]\s*$/, ""))?.[1] ?? nameOf(head, "variable")) : nameOf(head, kind);
    if (name) out.push({ name, kind, path, start: item.start, end, modules: item.modules, addresses: addressesAbove(item.start) });
  };
  for (let i = 0; i < lines.length; i++) {
    const line = lines[i];
    const directive = /^\s*#\s*(\w+)\s*(.*)$/.exec(line);
    if (directive) {
      const first = i;
      let rest = directive[2];
      while (rest.endsWith("\\") && i + 1 < lines.length) rest = `${rest.slice(0, -1)} ${lines[++i]}`;
      const word = directive[1];
      if (word === "if" || word === "ifdef" || word === "ifndef") {
        const expr = word === "if" ? rest : word === "ifdef" ? `defined(${rest.trim()})` : `!defined(${rest.trim()})`;
        const now = evaluate(expr);
        frames.push({ outer: { ...state, item: state.item && { ...state.item } }, now, before: now });
      } else if (word === "else" || word === "elif") {
        const f = frames.at(-1);
        if (!f) continue;
        f.first ??= state;
        const here = word === "elif" ? evaluate(rest) : undefined;
        const now = new Map<string, Truth>();
        const before = new Map<string, Truth>();
        for (const m of builds.keys()) {
          const past = f.before.get(m);
          const own = here ? here.get(m) : true;
          now.set(m, past === true || own === false ? false : past === undefined || own === undefined ? undefined : true);
          before.set(m, past === true || own === true ? true : past === undefined || own === undefined ? undefined : false);
        }
        f.now = now;
        f.before = before;
        state = { ...f.outer, item: f.outer.item && { ...f.outer.item } };
      } else if (word === "endif") {
        const f = frames.pop();
        if (f?.first) {
          // Two heads for one body: the definition starts at the first, for the builds of both.
          if (f.first.item && state.item && !f.outer.item) f.first.item.modules = [...builds.keys()].filter((m) => f.first?.item?.modules.includes(m) || state.item?.modules.includes(m));
          state = f.first;
        }
      } else if (word === "define" && state.depth === 0) {
        const name = /^\w+/.exec(directive[2])?.[0];
        if (name) out.push({ name, kind: "macro", path, start: first + 1, end: i + 1, modules: compiled(), addresses: [] });
      }
      for (let n = first; n <= i; n++) silent.add(n + 1);
      continue;
    }
    if (!compiled().length) silent.add(i + 1);
    for (const ch of line) {
      if (state.item === undefined) {
        if (/\s/.test(ch) || ch === "}" || ch === ";") continue;
        state.item = { start: i + 1, head: "", closed: false, body: false, modules: compiled() };
      }
      const item = state.item;
      if (ch === "(") state.paren++;
      else if (ch === ")") state.paren = Math.max(0, state.paren - 1);
      else if (ch === "{") {
        if (state.depth === 0) {
          const head = item.head.trim();
          item.body = !item.closed && /\)[\s\w]*$/.test(head) && !head.includes("=") && !/^typedef\b/.test(head);
          item.closed = true;
        }
        state.depth++;
      } else if (ch === "}") {
        state.depth = Math.max(0, state.depth - 1);
        if (state.depth === 0 && item.body) {
          state.paren = 0;
          finish(i + 1);
        }
        continue;
      } else if (ch === "=" && state.depth === 0 && state.paren === 0) item.closed = true;
      else if (ch === ";" && state.depth === 0 && state.paren === 0) {
        finish(i + 1);
        continue;
      }
      if (state.depth === 0 && ch !== "{" && !(item.closed && item.head.includes("="))) item.head += ch;
    }
    if (state.item && state.depth === 0) state.item.head += " ";
  }
  return out;
}

export type FunctionRow = { module: string; name: string; file?: string; status: string };

// Statement text of a line: comments left out, spaces collapsed. A line that holds
// only a comment keeps the comment.
function statements(text: string): string[] {
  const code = blank(text, true).split("\n");
  return text.split("\n").map((raw, i) => (code[i].trim() || raw.trim()).replace(/\s+/g, " "));
}

const RANK: Record<Definition["kind"], number> = { function: 0, variable: 1, macro: 2, type: 3, declaration: 4 };
const rank = (id: string): number => MODULES.findIndex((m) => id.startsWith(`${m} `));
const first = (d: Definition): number => MODULES.findIndex((m) => d.modules.includes(m));

/** All definitions under `src/` with the function rows bound to them. */
export class Sources {
  readonly rows = new Map<string, FunctionRow>();
  // Name of each address that holds data.
  private readonly data = new Map<string, string>();
  private readonly dataNames = new Map<string, string>();
  private readonly names = new Map<string, Definition[]>();
  private readonly paths = new Map<string, Definition[]>();
  private readonly lines = new Map<string, string[]>();
  private readonly raw = new Map<string, string>();
  private readonly blanked = new Map<string, string[]>();
  private readonly silent = new Map<string, Set<number>>();
  private readonly bound = new Map<Definition, Set<string>>();
  private readonly fileNames = new Map<string, string | undefined>();
  private readonly distinct = new Map<string, Definition[]>();

  constructor(files: Iterable<[path: string, text: string]>, builds: Builds, rows: Record<string, unknown>, data: Record<string, unknown> = {}) {
    const functions = new Map<string, Definition[]>();
    for (const [path, text] of files) {
      const silent = new Set<number>();
      const found = definitionsOf(path, text, builds, silent);
      if (CHECK_ONLY.some((name) => text.includes(name))) definitionsOf(path, text, builds, silent, CHECK_ONLY);
      blank(text, true)
        .split("\n")
        .forEach((line, i) => /\S/.test(line) || silent.add(i + 1));
      this.silent.set(path, silent);
      this.paths.set(path, found);
      const file = path.split("/").at(-1) as string;
      this.fileNames.set(file, this.fileNames.has(file) ? undefined : path);
      this.lines.set(path, statements(text));
      this.raw.set(path, text);
      for (const d of found) {
        if (d.kind === "declaration") continue;
        this.names.set(d.name, [...(this.names.get(d.name) ?? []), d]);
        if (d.kind === "function") functions.set(`${path} ${d.name}`, [...(functions.get(`${path} ${d.name}`) ?? []), d]);
      }
    }
    for (const [key, value] of Object.entries(rows)) {
      const row = value as { name?: unknown; file?: unknown; status?: unknown };
      const [module, va] = key.split(".");
      if (typeof row !== "object" || row === null || typeof row.name !== "string" || !va) continue;
      const file = typeof row.file === "string" ? row.file : undefined;
      this.rows.set(address(module, va), { module, name: row.name, file, status: String(row.status ?? "") });
      const body = functions.get(`${file} ${row.name}`)?.find((d) => d.modules.includes(module));
      if (!body) continue;
      const modules = this.bound.get(body) ?? new Set();
      this.bound.set(body, modules.add(module));
      if (!body.addresses.includes(address(module, va))) body.addresses.push(address(module, va));
    }
    for (const [key, value] of Object.entries(data)) {
      const [module, va] = key.split(".");
      const name = (value as { name?: unknown } | null)?.name;
      if (!va || typeof name !== "string") continue;
      const id = address(module, va);
      this.data.set(id, name);
      const known = this.dataNames.get(name);
      if (known === undefined || rank(id) < rank(known)) this.dataNames.set(name, id);
    }
    for (const [body, modules] of this.bound) body.modules = body.modules.filter((m) => modules.has(m));
  }

  /** The different bodies of a name, the one GOLDTL compiles first. Copies with the same text count once. */
  bodies(name: string): Definition[] {
    const known = this.distinct.get(name);
    if (known) return known;
    const all = this.names.get(name) ?? [];
    const kind = Math.min(...all.map((d) => RANK[d.kind]));
    const same = all.filter((d) => RANK[d.kind] === kind);
    const compiled = same.filter((d) => this.bound.has(d));
    const seen = new Map<string, Definition>();
    for (const d of (compiled.length ? compiled : same).sort((a, b) => first(a) - first(b) || a.path.localeCompare(b.path) || a.start - b.start)) {
      const text = this.text(d).join("\n");
      if (compiled.length || !seen.has(text)) seen.set(compiled.length ? `${d.path}:${d.start}` : text, d);
    }
    this.distinct.set(name, [...seen.values()]);
    return [...seen.values()];
  }

  /** The body a key names: `name` for the first body, `MODULE.name` for the body of that program. */
  resolve(key: string): Definition | undefined {
    const [name, module] = key.split(".").reverse();
    const bodies = this.bodies(name);
    const fits = module ? bodies.filter((d) => d.modules.includes(module)) : bodies.filter((d) => first(d) === first(bodies[0]));
    return fits.length === 1 ? fits[0] : undefined;
  }

  /** The key of a body: its name, with a program in front when an earlier body has the same name. */
  keyOf(d: Definition): string | undefined {
    const bodies = this.bodies(d.name);
    const at = bodies.findIndex((b) => b === d || (b.kind !== "function" && this.text(b).join() === this.text(d).join()));
    if (at < 0) return undefined;
    const key = at === 0 ? d.name : `${d.modules[0]}.${d.name}`;
    return this.resolve(key) === bodies[at] ? key : undefined;
  }

  /** The body the row of an address describes. */
  at(id: string): Definition | undefined {
    const row = this.rows.get(id);
    return row && this.bodies(row.name).find((d) => d.addresses.includes(id));
  }

  /** The name an address has today, of a function or of data. */
  nameAt(id: string): string | undefined {
    return this.rows.get(id)?.name ?? this.data.get(id);
  }

  /** The address of a variable or table, in the first program that has it. */
  dataAddress(name: string): string | undefined {
    return this.dataNames.get(name);
  }

  /** The definition whose text holds a line of a file. */
  enclosing(path: string, line: number): Definition | undefined {
    const inside = (this.paths.get(path) ?? []).filter((d) => d.kind !== "declaration" && d.start <= line && line <= d.end);
    return inside.sort((a, b) => RANK[a.kind] - RANK[b.kind])[0];
  }

  text(d: Definition): string[] {
    return (this.lines.get(d.path) ?? []).slice(d.start - 1, d.end);
  }

  /** The lines of a definition with comments and strings blank, as `blank` leaves them. */
  code(d: Definition): string[] {
    const lines = this.blanked.get(d.path) ?? blank(this.raw.get(d.path) ?? "").split("\n");
    this.blanked.set(d.path, lines);
    return lines.slice(d.start - 1, d.end);
  }

  /** Whether a line of a definition, counted from its start, holds code that a program compiles. */
  hasCode(d: Definition, line: number): boolean {
    return d.kind === "macro" || !this.silent.get(d.path)?.has(d.start + line - 1);
  }

  has(name: string): boolean {
    return this.names.has(name) || this.dataNames.has(name);
  }

  isFunction(name: string): boolean {
    return this.names.get(name)?.some((d) => d.kind === "function") ?? false;
  }

  /** Every file with its definitions. */
  files(): Map<string, Definition[]> {
    return this.paths;
  }

  /** The path of a file name, if only one file has it. */
  pathOf(file: string): string | undefined {
    return this.fileNames.get(file);
  }
}

export const address = (module: string, va: string | number): string => `${module} 0x${Number(va).toString(16).padStart(8, "0")}`;

export function loadSources(root: string): Sources {
  const toml = (file: string): Record<string, unknown> => Bun.TOML.parse(readFileSync(join(root, file), "utf8")) as Record<string, unknown>;
  const targets = Object.values((toml("rebrew-project.toml").targets ?? {}) as Record<string, { module?: string; defines?: string[] }>);
  const builds: Builds = new Map(MODULES.map((m) => [m, new Set(targets.find((t) => t.module === m)?.defines ?? [])]));
  const files = readdirSync(join(root, "src"), { recursive: true })
    .map(String)
    .filter((f) => /\.[ch]$/.test(f))
    .sort()
    .map((f): [string, string] => [`src/${f}`, readFileSync(join(root, "src", f), "utf8")]);
  return new Sources(files, builds, toml("rebrew-functions.toml"), toml("rebrew-data.toml"));
}

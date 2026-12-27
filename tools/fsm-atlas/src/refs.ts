import { existsSync, readFileSync, readdirSync, writeFileSync } from "node:fs";
import { join } from "node:path";
import { ATLAS, ROOT } from "./cli";
import { type Definition, MODULES, type Sources, loadSources } from "./source";

// A reference names a definition and counts lines from its first line: `gm_Open:12`,
// `gm_Open:12-20,31`, or `GOLD.gm_Open:12` where GOLD has its own body. It stays right when
// the definition moves. refs.json keeps what each cited definition looked like, so that
// `bun run refs` can follow a line when the body changes.
const LOCK = join(ATLAS, "refs.json");
const OPEN = join(ATLAS, "refs-open.json");

const NAME = `(?:(?:${MODULES.join("|")})\\.)?[A-Za-z_]\\w*`;
const REF = new RegExp(`(?<![\\w.:/])(${NAME}):(\\d+(?:-\\d+)?(?:,\\d+(?:-\\d+)?)*)(?![\\w%]|:\\d|\\.\\d)`, "g");
// `file.c:12` or `src/game/file.c:12-20,31` as an author reads it in an editor.
const FILE_REF = /(?<![\w./])(?:\w+\/)*(\w+\.[ch]):(\d+(?:-\d+)?(?:,\d+(?:-\d+)?)*)/g;
// The mark `bun run refs` leaves in place of a line it could not follow.
const LOST = new RegExp(`(?<![\\w.:/])${NAME}:\\?`, "g");
const GAME_NAME = /^[a-z][a-z0-9]*_[A-Z]\w*$/;

// What refs.json keeps of a name: the address that identifies it, and of a cited body one
// short hash per line and the text of the cited lines.
export type Entry = { at?: string; body?: string; lines?: Record<string, string> };
export type Lock = Map<string, Entry>;
export type Open = { page: string; was: string; ref: string; text: string };

const DIGITS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";

function hashLine(line: string): string {
  let h = 0x811c9dc5;
  for (let i = 0; i < line.length; i++) h = Math.imul(h ^ line.charCodeAt(i), 0x01000193) >>> 0;
  h ^= h >>> 15;
  return DIGITS[h & 63] + DIGITS[(h >>> 6) & 63] + DIGITS[(h >>> 12) & 63];
}

export const hashBody = (lines: string[]): string => lines.map(hashLine).join("");

// Share of the words and operators two statements have in common, from 0 to 1. Casts and
// taking an address only to read it again do not count.
export function similarity(a: string, b: string): number {
  const bag = (s: string): Map<string, number> => {
    const out = new Map<string, number>();
    const plain = s.replace(/\(\s*\w[\w\s]*\*+\s*\)/g, " ").replace(/\*\s*&/g, " ");
    for (const t of plain.match(/"[^"]*"|\w+|[^\s\w]+/g) ?? []) out.set(t, (out.get(t) ?? 0) + 1);
    return out;
  };
  const weight = (t: string): number => (/\w/.test(t) ? 3 : 1);
  const x = bag(a);
  const y = bag(b);
  let shared = 0;
  let total = 0;
  for (const [t, n] of x) {
    shared += 2 * weight(t) * Math.min(n, y.get(t) ?? 0);
    total += weight(t) * n;
  }
  for (const [t, n] of y) total += weight(t) * n;
  return total === 0 ? 0 : shared / total;
}

export type Place = { line: number; edited?: string };

// Where the lines of an old body are in the new one. `cited` gives the text of the
// lines asked for, `rename` puts today's names into it. A line without one clear place is left out.
export function followLines(oldBody: string, now: string[], cited: Map<number, string>, rename = (text: string): string => text): Map<number, Place> {
  const a = oldBody.match(/.{3}/g) ?? [];
  const b = now.map(hashLine);
  const n = a.length;
  const m = b.length;
  const width = m + 1;
  // Longest common subsequence of the lines before (head) and after (tail) each pair.
  const head = new Uint16Array((n + 1) * width);
  const tail = new Uint16Array((n + 1) * width);
  for (let i = 1; i <= n; i++)
    for (let j = 1; j <= m; j++) head[i * width + j] = a[i - 1] === b[j - 1] ? head[(i - 1) * width + j - 1] + 1 : Math.max(head[(i - 1) * width + j], head[i * width + j - 1]);
  for (let i = n - 1; i >= 0; i--)
    for (let j = m - 1; j >= 0; j--) tail[i * width + j] = a[i] === b[j] ? tail[(i + 1) * width + j + 1] + 1 : Math.max(tail[(i + 1) * width + j], tail[i * width + j + 1]);
  const longest = tail[0];
  const pairs = (i: number, j: number): boolean => a[i] === b[j] && head[i * width + j] + 1 + tail[(i + 1) * width + j + 1] === longest;
  const lists = <T>(find: (x: number) => T): ((x: number) => T) => {
    const known = new Map<number, T>();
    return (x) => {
      if (!known.has(x)) known.set(x, find(x));
      return known.get(x) as T;
    };
  };
  const inOld = Map.groupBy(a.keys(), (i) => a[i]);
  const inNew = Map.groupBy(b.keys(), (j) => b[j]);
  const partners = lists((i) => (inNew.get(a[i]) ?? []).filter((j) => pairs(i, j)));
  const sources = lists((j) => (inOld.get(b[j]) ?? []).filter((i) => pairs(i, j)));
  // Equal lines directly around a pair, up to five on each side.
  const around = (i: number, j: number): number => {
    let score = 0;
    for (let d = 1; d <= 5 && i - d >= 0 && j - d >= 0 && a[i - d] === b[j - d]; d++) score++;
    for (let d = 1; d <= 5 && i + d < n && j + d < m && a[i + d] === b[j + d]; d++) score++;
    return score;
  };
  const only = (list: number[], score: (x: number) => number): number | undefined => {
    const best = Math.max(...list.map(score));
    const top = list.filter((x) => score(x) === best);
    return top.length === 1 ? top[0] : undefined;
  };
  const certain = lists((i) => {
    const j = only(partners(i), (x) => around(i, x));
    return j !== undefined && only(sources(j), (x) => around(x, j)) === i ? j : undefined;
  });
  const out = new Map<number, Place>();
  for (const [line, text] of cited) {
    const i = line - 1;
    if (i < 0 || i >= n || a[i] !== hashLine(text)) continue;
    if (i === 0) {
      out.set(line, { line: 1 });
      continue;
    }
    const same = certain(i);
    if (same !== undefined) {
      out.set(line, { line: same + 1 });
      continue;
    }
    if (partners(i).length) continue;
    // The statement moved inside the body.
    if (/\w/.test(text) && inOld.get(a[i])?.length === 1 && inNew.get(a[i])?.length === 1) {
      out.set(line, { line: b.indexOf(a[i]) + 1 });
      continue;
    }
    if (!/\w/.test(text)) continue;
    // The statement was edited: look between the nearest lines that did not change.
    let from = -1;
    let to = m;
    for (let k = i - 1; k >= 0 && from < 0; k--) from = certain(k) ?? -1;
    for (let k = i + 1; k < n && to === m; k++) to = certain(k) ?? m;
    const free = now.flatMap((_, j) => (j > from && j < to && sources(j).length === 0 ? [j] : []));
    const plain = rename(text);
    const equal = free.filter((j) => now[j] === plain);
    if (equal.length === 1) {
      out.set(line, { line: equal[0] + 1 });
      continue;
    }
    const ranked = free.map((j) => ({ j, score: similarity(plain, now[j]) })).sort((x, y) => y.score - x.score);
    if (ranked.length && ranked[0].score >= 0.55 && ranked[0].score - (ranked[1]?.score ?? 0) >= 0.12) out.set(line, { line: ranked[0].j + 1, edited: now[ranked[0].j] });
  }
  // Two old lines never go to one new line, unless both became that line.
  const taken = new Map<number, number>();
  for (const p of out.values()) if (p.edited !== undefined) taken.set(p.line, (taken.get(p.line) ?? 0) + 1);
  for (const [line, p] of out) if (p.edited !== undefined && (taken.get(p.line) ?? 0) > 1) out.delete(line);
  return out;
}

type Item = [from: number, to: number];
const parseLines = (s: string): Item[] =>
  s.split(",").map((part) => {
    const [from, to] = part.split("-").map(Number);
    return [from, to ?? from];
  });
const writeLines = (items: Item[]): string => items.map(([a, b]) => (a === b ? `${a}` : `${a}-${b}`)).join(",");

const isReference = (key: string, sources: Sources, lock: Lock): boolean => {
  const name = key.split(".").at(-1) as string;
  return lock.has(key) || sources.has(name) || GAME_NAME.test(name);
};

/** Every reference of a text, with its lines. */
export function referencesIn(text: string, sources: Sources, lock: Lock = new Map()): { key: string; lines: Item[]; ref: string }[] {
  return [...text.matchAll(REF)].filter((m) => isReference(m[1], sources, lock)).map((m) => ({ key: m[1], lines: parseLines(m[2]), ref: m[0] }));
}

export type Report = { edited: string[]; open: Open[]; errors: string[] };

// How each key of the lock reads today: its new key, and the new line of each cited line.
type Move = { key: string; line: (n: number) => Place | undefined; body: Definition };

// Names that an address had when refs.json was written and that are gone now, with today's name.
export function renamesOf(lock: Lock, sources: Sources): Map<string, string> {
  const out = new Map<string, string>();
  for (const [key, entry] of lock) {
    const name = key.split(".").at(-1) as string;
    const now = entry.at && sources.nameAt(entry.at);
    if (now && now !== name && !sources.has(name)) out.set(name, now);
  }
  return out;
}

const withNames = (text: string, renamed: Map<string, string>): string => (renamed.size ? text.replace(/(?<![\w.])[A-Za-z_]\w*/g, (word) => renamed.get(word) ?? word) : text);

export function movesOf(lock: Lock, sources: Sources, renamed = renamesOf(lock, sources)): Map<string, Move> {
  const out = new Map<string, Move>();
  for (const [key, entry] of lock) {
    if (entry.body === undefined && !sources.isFunction(key)) continue;
    const body = (entry.at ? sources.at(entry.at) : undefined) ?? sources.resolve(key) ?? sources.resolve(renamed.get(key) ?? key);
    const now = body && sources.keyOf(body);
    if (!body || !now) continue;
    const text = sources.text(body);
    if (entry.body === undefined || entry.body === hashBody(text)) {
      out.set(key, { key: now, body, line: (n) => (n >= 1 && n <= text.length ? { line: n } : undefined) });
      continue;
    }
    const places = followLines(entry.body, text, new Map(Object.entries(entry.lines ?? {}).map(([k, v]) => [Number(k), v])), (line) => withNames(line, renamed));
    // A line the lock does not know was cited after the change: it counts in the new body.
    out.set(key, { key: now, body, line: (n) => places.get(n) ?? (entry.lines?.[n] === undefined && n >= 1 && n <= text.length ? { line: n } : undefined) });
  }
  return out;
}

// The row of a function knows its file, so the pages do not repeat it.
const dropPaths = (text: string): string => text.replace(/\s*"file": "src\/[^"]*",|,\s*"file": "src\/[^"]*"/g, "");

/** Rewrites the references, function names and file names of one page or data file. */
export function moveText(page: string, text: string, sources: Sources, lock: Lock, moves: Map<string, Move>, report: Report, renamed = renamesOf(lock, sources)): string {
  const lineRefs = text.replace(REF, (all: string, key: string, lines: string) => {
    if (!isReference(key, sources, lock)) return all;
    const move = moves.get(key);
    const entry = lock.get(key);
    if (!move) {
      const body = sources.resolve(key);
      if (entry || !body) {
        report.errors.push(`${page}: ${all}: ${sources.has(key.split(".").at(-1) as string) ? "several definitions fit this name" : "no such definition in the sources"}`);
        return all;
      }
    }
    const items = parseLines(lines);
    const to: Item[] = [];
    const lost: number[] = [];
    for (const [a, b] of items) {
      const places = [a, b].map((n) => (move ? move.line(n) : { line: n }));
      const [x, y] = places;
      if (!x || !y || x.line > y.line) {
        lost.push(a);
        report.open.push({ page, was: writeLines([[a, b]]), ref: `${move?.key ?? key}:?`, text: entry?.lines?.[a] ?? "" });
        continue;
      }
      for (const [n, p] of [[a, x], [b, y]] as const) if (p.edited !== undefined && (n === a || a !== b)) report.edited.push(`${page}: ${key}:${n} -> ${move?.key ?? key}:${p.line}: ${entry?.lines?.[n]} -> ${p.edited}`);
      to.push([x.line, y.line]);
    }
    const now = move?.key ?? key;
    return to.length ? `${now}:${writeLines(to)}${lost.length ? ` and ${now}:?` : ""}` : `${now}:?`;
  });
  const fileRefs = lineRefs.replace(FILE_REF, (all: string, file: string, lines: string) => {
    const path = sources.pathOf(file);
    const parts: { key: string; items: Item[] }[] = [];
    for (const [a, b] of parseLines(lines)) {
      const body = path === undefined ? undefined : sources.enclosing(path, a);
      const key = body && sources.keyOf(body);
      if (!body || !key || b > body.end || b < a) {
        report.errors.push(`${page}: ${all}: ${path ? "not inside one definition" : "no such file"}; cite a definition and its line, as gm_Open:12`);
        return all;
      }
      const item: Item = [a - body.start + 1, b - body.start + 1];
      if (parts.at(-1)?.key === key) parts.at(-1)?.items.push(item);
      else parts.push({ key, items: [item] });
    }
    return parts.map((p) => `${p.key}:${writeLines(p.items)}`).join(", ");
  });
  // A file named after its only function is gone once the function is in its unit.
  const names = fileRefs.replace(/(?<![\w./])(\w+)\.c\b(?!:\d)/g, (all: string, stem: string) => (sources.isFunction(stem) || renamed.has(stem) ? stem : all));
  return withNames(names, renamed);
}

type FileRow = { file?: string; functions?: string[]; verdict: string; machine?: string; reason?: string };
const STRENGTH = ["machine", "part-of", "lookup", "stateless"];

/** Turns ledger rows that name a file into rows that name its functions, or its tables if it has none. */
export function ledgerByFunction(files: Map<string, FileRow[]>, sources: Sources, report: Report): Map<string, FileRow[]> {
  const rows = [...files.values()].flat();
  const owner = new Map(rows.flatMap((row) => (row.functions ?? []).map((name) => [name, row] as const)));
  const named = new Map<FileRow, string[]>();
  for (const row of rows) {
    const defs = row.file === undefined ? undefined : sources.files().get(row.file);
    if (row.file !== undefined && !defs) report.errors.push(`coverage: ${row.file}: no such file; name the functions of the row`);
    if (!defs) continue;
    const own = defs.filter((d) => d.kind === "function" && sources.bodies(d.name).includes(d));
    const tables = row.verdict === "stateless" ? [] : defs.filter((d) => d.kind === "variable" && d.end > d.start);
    named.set(row, [...new Set((own.length ? own : tables).map((d) => d.name))].sort());
  }
  // Two files can hold a body of one function: the ruling on the smaller file says more about it.
  for (const [row, names] of [...named].sort((a, b) => a[1].length - b[1].length || STRENGTH.indexOf(a[0].verdict) - STRENGTH.indexOf(b[0].verdict))) {
    named.set(
      row,
      names.filter((name) => {
        const other = owner.get(name);
        if (!other) owner.set(name, row);
        else if (other.machine !== row.machine) report.edited.push(`coverage: ${name}: ruled by ${other.machine ?? other.verdict}, not ${row.machine ?? row.verdict}`);
        return !other;
      }),
    );
  }
  const converted = (row: FileRow): FileRow[] => {
    const functions = named.get(row);
    if (functions === undefined) return [row];
    const { file: _, ...rest } = row;
    return functions.length ? [{ functions, ...rest }] : [];
  };
  return new Map([...files].map(([page, list]) => [page, list.flatMap(converted)]));
}

/** Two names of one function became one: its ruling stays with the present name and leaves the row of the former one. */
export function joinRulings(files: Map<string, FileRow[]>, renamed: Map<string, string>): Map<string, FileRow[]> {
  const ruled = new Set([...files.values()].flat().flatMap((row) => row.functions ?? []));
  const joined = (row: FileRow): FileRow[] => {
    const functions = row.functions?.filter((name) => !ruled.has(renamed.get(name) ?? ""));
    if (!functions || functions.length === row.functions?.length) return [row];
    return functions.length ? [{ ...row, functions }] : [];
  };
  return new Map([...files].map(([page, rows]) => [page, rows.flatMap(joined)]));
}

/** What the lock has to keep for the given texts. */
export function lockOf(texts: Iterable<string>, sources: Sources, old: Lock = new Map()): Lock {
  const cited = new Map<string, Set<number>>();
  const mentioned = new Set<string>();
  for (const text of texts) {
    for (const r of referencesIn(text, sources, old)) {
      const lines = cited.get(r.key) ?? new Set();
      cited.set(r.key, lines);
      for (const [a, b] of r.lines) lines.add(a).add(b);
    }
    // A name that could be a word of the text is not watched.
    for (const m of text.matchAll(/(?<![\w.])[A-Za-z_]\w*/g)) if (sources.isFunction(m[0]) || (/.[_A-Z\d]/.test(m[0]) && sources.dataAddress(m[0]))) mentioned.add(m[0]);
  }
  const out: Lock = new Map();
  for (const key of [...new Set([...mentioned, ...cited.keys()])].sort()) {
    const body = sources.resolve(key);
    const data = sources.isFunction(key) ? undefined : sources.dataAddress(key);
    if (!body) {
      const kept = old.get(key) ?? (data && { at: data });
      if (kept) out.set(key, kept);
      continue;
    }
    const entry: Entry = {};
    const module = key.includes(".") ? key.split(".")[0] : MODULES.find((m) => body.addresses.some((a) => a.startsWith(`${m} `)));
    const at = body.addresses.find((a) => a.startsWith(`${module} `)) ?? data;
    if (at) entry.at = at;
    const lines = cited.get(key);
    if (lines) {
      const text = sources.text(body);
      entry.body = hashBody(text);
      entry.lines = Object.fromEntries([...lines].filter((n) => n >= 1 && n <= text.length).sort((a, b) => a - b).map((n) => [n, text[n - 1]]));
    }
    if (entry.at || entry.body) out.set(key, entry);
  }
  return out;
}

// Rows as the ledger files have them: short name lists on one line.
export const ledgerText = (rows: FileRow[]): string =>
  `${JSON.stringify(rows, null, 2).replace(/\[\n([^\][{}]*)\n +\]/g, (all, list: string) => {
    const line = `[${list.trim().replace(/\n\s*/g, " ")}]`;
    return line.length <= 100 ? line : all;
  })}\n`;

const oneLineEach = (lock: Lock): string => `{\n${[...lock].map(([k, v]) => `${JSON.stringify(k)}: ${JSON.stringify(v)}`).join(",\n")}\n}\n`;

export const loadLock = (): Lock => new Map(existsSync(LOCK) ? Object.entries(JSON.parse(readFileSync(LOCK, "utf8")) as Record<string, Entry>) : []);
export const loadOpen = (): Open[] => (existsSync(OPEN) ? (JSON.parse(readFileSync(OPEN, "utf8")) as Open[]) : []);

/** The hand-written files of the atlas that cite the sources, with their text. */
export function atlasTexts(): Map<string, string> {
  const files = readdirSync(ATLAS, { recursive: true })
    .map(String)
    .filter((f) => /^(data|coverage)\/.*\.json$|^(native|curiosities)\.json$/.test(f))
    .sort();
  return new Map(files.map((f) => [f, readFileSync(join(ATLAS, f), "utf8")]));
}

/** References that cannot be right, and those that `bun run refs` has to look at. */
export function checkRefs(texts: Map<string, string>, sources: Sources, lock: Lock): { errors: string[]; warnings: string[] } {
  const errors: string[] = [];
  const cited = new Set<string>();
  for (const [page, text] of texts) {
    for (const r of referencesIn(text, sources, lock)) {
      const body = sources.resolve(r.key);
      const end = body && body.end - body.start + 1;
      if (end === undefined) errors.push(`${page}: ${r.ref}: no such definition; run \`bun run refs\``);
      else if (r.lines.some(([a, b]) => a < 1 || b < a || b > end)) errors.push(`${page}: ${r.ref}: the definition has ${end} lines; run \`bun run refs\``);
      cited.add(r.key);
    }
    for (const m of text.matchAll(FILE_REF)) errors.push(`${page}: ${m[0]}: cite a definition and its line; \`bun run refs\` converts it`);
  }
  const changed = [...cited].filter((key) => {
    const body = sources.resolve(key);
    return body && lock.get(key)?.body !== hashBody(sources.text(body));
  });
  const warnings = changed.length ? [`${changed.length} cited definitions changed since \`bun run refs\` last ran: ${changed.slice(0, 5).join(", ")}${changed.length > 5 ? ", ..." : ""}`] : [];
  const open = [...texts.values()].reduce((n, text) => n + (text.match(LOST)?.length ?? 0), 0);
  if (open) warnings.push(`${open} references lost their line, see refs-open.json`);
  return { errors, warnings };
}

/** Brings every reference up to the sources in the working tree. Returns the number of problems. */
export function updateRefs(write: boolean): number {
  const sources = loadSources(ROOT);
  const lock = loadLock();
  const renamed = renamesOf(lock, sources);
  const moves = movesOf(lock, sources, renamed);
  const texts = atlasTexts();
  const report: Report = { edited: [], open: [], errors: [] };
  const now = new Map<string, string>();
  const ledger = new Map([...texts].filter(([page]) => page.startsWith("coverage/")).map(([page, text]) => [page, JSON.parse(text) as FileRow[]]));
  const byFunction = joinRulings(ledgerByFunction(ledger, sources, report), renamed);
  for (const [page, text] of texts) {
    const rows = byFunction.get(page);
    const ruled = rows && JSON.stringify(rows) !== JSON.stringify(ledger.get(page)) ? ledgerText(rows) : text;
    now.set(page, moveText(page, dropPaths(ruled), sources, lock, moves, report, renamed));
  }
  const pages = [...now].filter(([page, text]) => text !== texts.get(page));
  // An open reference is settled when its page no longer has the mark.
  const open = [...loadOpen().filter((o) => now.get(o.page)?.includes(o.ref)), ...report.open];
  for (const [name, now] of renamed) console.log(`renamed ${name} -> ${now}`);
  for (const e of new Set(report.edited)) console.log(`edited ${e}`);
  for (const o of report.open) console.log(`open ${o.page}: ${o.ref} was ${o.was}: ${o.text}`);
  for (const e of report.errors) console.error(e);
  if (write) {
    for (const [page, text] of pages) writeFileSync(join(ATLAS, page), text);
    writeFileSync(LOCK, oneLineEach(lockOf(now.values(), sources, lock)));
    writeFileSync(OPEN, `${JSON.stringify(open, null, 2)}\n`);
  }
  console.log(`${pages.length} files ${write ? "updated" : "to update"}, ${new Set(report.edited).size} edited lines followed, ${open.length} open, ${report.errors.length} errors`);
  return report.errors.length + (write ? 0 : pages.length + report.open.length);
}

/** Prints the place and the text of a reference, or the reference of a `file.c:line`. */
export function where(ref: string): number {
  const sources = loadSources(ROOT);
  const report: Report = { edited: [], open: [], errors: [] };
  const named = moveText("where", ref, sources, new Map(), new Map(), report);
  for (const r of referencesIn(named, sources)) {
    const body = sources.resolve(r.key);
    if (!body) continue;
    for (const [a, b] of r.lines) for (let n = a; n <= b; n++) console.log(`${r.key}:${n}\t${body.path}:${body.start + n - 1}\t${sources.text(body)[n - 1] ?? "past the end"}`);
  }
  for (const e of report.errors) console.error(e);
  return report.errors.length;
}

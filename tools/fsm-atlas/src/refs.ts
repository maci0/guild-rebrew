import { spawnSync } from "node:child_process";
import { existsSync, readFileSync, readdirSync, writeFileSync } from "node:fs";
import { join } from "node:path";
import { ATLAS, ROOT } from "./cli";
import { SRC_ROOT } from "./scan";

// Commit whose C sources the `file.c:line` references in the definitions describe.
const REV_FILE = join(ATLAS, "refs-rev.txt");

export type Hunk = { oldStart: number; oldCount: number; newStart: number; newCount: number };

// Changes of one old file name: its line hunks, its new name when the diff
// renamed it, and whether the diff deleted it.
export type FileChange = Hunk[] & {
  path?: string;
  renamedTo?: string;
  deleted?: boolean;
  ambiguous?: boolean;
  // Where the definition holding an old line has that line now. `moved` is the line's
  // place by the hunks, absent for a deleted file.
  relocate?: (line: number, moved?: Moved) => { file: string; line: number } | undefined;
};

type Moved = { line: number; edited: boolean };

const DEF = /^(?!(?:if|while|for|switch|return|typedef|struct|union|enum|else|do)\b)[A-Za-z_][\w\s*]*?\b(\w+)\s*\([^;]*$/;
// First line of an initialized variable whose value starts there or on the next line.
const TABLE = /^[A-Za-z_][\w\s*]*?(?:\(\s*\*\s*)?\b(\w+)\s*(?:\[[^\]]*\]\s*)*(?:\)\s*\([^;]*\)\s*)?=\s*\{?\s*$/;

// Lines from `start` (1-based) through the first column-0 closing brace.
function functionLines(text: string, start: number): string[] {
  const lines = text.split("\n");
  const out: string[] = [];
  for (let i = start - 1; i < lines.length; i++) {
    out.push(lines[i]);
    if (lines[i].startsWith("}")) break;
  }
  return out;
}

// New line of old `line` in the function defined at `oldStart` of `oldText`, now
// defined at `newStart` of `newText`, matching lines on whitespace-collapsed text.
// Undefined when the line itself has no match in the new body.
export function mapInFunction(oldText: string, oldStart: number, newText: string, newStart: number, line: number): number | undefined {
  return matchInFunction(oldText, oldStart, newText, newStart, line)?.line;
}

// As mapInFunction, plus the count of matched lines between the two bodies.
function matchInFunction(oldText: string, oldStart: number, newText: string, newStart: number, line: number): { line: number; matched: number } | undefined {
  const norm = (s: string) => s.replace(/\s+/g, " ").trim();
  const a = functionLines(oldText, oldStart).map(norm);
  const b = functionLines(newText, newStart).map(norm);
  const k = line - oldStart;
  if (k < 0 || k >= a.length) return undefined;
  const lcs = Array.from({ length: a.length + 1 }, () => new Uint32Array(b.length + 1));
  for (let i = a.length - 1; i >= 0; i--)
    for (let j = b.length - 1; j >= 0; j--) lcs[i][j] = a[i] === b[j] ? lcs[i + 1][j + 1] + 1 : Math.max(lcs[i + 1][j], lcs[i][j + 1]);
  const match = new Map<number, number>();
  for (let i = 0, j = 0; i < a.length && j < b.length; ) {
    if (a[i] === b[j]) match.set(i++, j++);
    else if (lcs[i + 1][j] >= lcs[i][j + 1]) i++;
    else j++;
  }
  const j = match.get(k);
  return j === undefined ? undefined : { line: newStart + j, matched: match.size };
}

// Name and line of the function or table definition at or above `line` (1-based) of `text`.
export function enclosingFunction(text: string, line: number): { name: string; line: number } | undefined {
  const lines = text.split("\n");
  for (let i = Math.min(line, lines.length) - 1; i >= 0; i--) {
    const m = TABLE.exec(lines[i]) ?? DEF.exec(lines[i]);
    if (m) return { name: m[1], line: i + 1 };
  }
  return undefined;
}

const base = (path: string): string => path.split("/").pop() as string;

export type Home = { path: string; line: number };

// Place of old `line` in the definition that holds it, wherever that is defined now.
// Undefined when the hunks' own answer `moved` is right (the line is unchanged and
// still in that definition) and when no definition of the name has the line. Of
// several (edition variants) the one that shares most lines counts.
export function followLine(
  old: string,
  line: number,
  homesOf: (name: string) => Home[],
  textAt: (path: string) => string,
  moved?: Moved & { path: string },
): { file: string; line: number } | undefined {
  const def = enclosingFunction(old, line);
  if (!def) return undefined;
  if (moved && !moved.edited && enclosingFunction(textAt(moved.path), moved.line)?.name === def.name) return undefined;
  const homes = homesOf(def.name);
  if (homes.length > 8) return undefined;
  let best: { file: string; line: number; matched: number } | undefined;
  let tie = false;
  for (const home of homes) {
    const to = matchInFunction(old, def.line, textAt(home.path), home.line, line);
    if (!to) continue;
    // A line found unchanged in two variants is ambiguous only if both match equally.
    if (best && to.matched === best.matched) tie = true;
    if (!best || to.matched > best.matched) {
      best = { file: base(home.path), ...to };
      tie = false;
    }
  }
  return best && !tie ? { file: best.file, line: best.line } : undefined;
}

// Hunks of `git diff -U0 -M`, keyed by the old file name. Added files are skipped:
// no reference can point into them. A name shared by several changed files is
// marked ambiguous, since a reference names only the file.
export function parseDiff(diff: string, added: Map<string, string> = new Map()): Map<string, FileChange> {
  const out = new Map<string, FileChange>();
  let name = "";
  let cur: FileChange | undefined;
  for (const line of diff.split("\n")) {
    const header = /^diff --git a\/(.+) b\/(.+)$/.exec(line);
    if (header) {
      name = base(header[1]);
      cur = out.get(name) ?? ([] as Hunk[] as FileChange);
      out.set(name, cur);
      if (cur.path !== undefined && cur.path !== header[1]) cur.ambiguous = true;
      cur.path = header[1];
      if (base(header[2]) !== name) cur.renamedTo = base(header[2]);
      continue;
    }
    if (!cur) continue;
    if (line.startsWith("new file mode")) {
      added.set(name, cur.path as string);
      if (cur.length === 0) out.delete(name);
      cur = undefined;
      continue;
    }
    if (line.startsWith("deleted file mode")) cur.deleted = true;
    const m = /^@@ -(\d+)(?:,(\d+))? \+(\d+)(?:,(\d+))? @@/.exec(line);
    if (!m) continue;
    cur.push({ oldStart: Number(m[1]), oldCount: Number(m[2] ?? 1), newStart: Number(m[3]), newCount: Number(m[4] ?? 1) });
  }
  return out;
}

// Old path to new path of every file the diff renamed.
export function renamedPaths(diff: string): Map<string, string> {
  const out = new Map<string, string>();
  for (const m of diff.matchAll(/^rename from (.+)\nrename to (.+)$/gm)) out.set(m[1], m[2]);
  return out;
}

// Replaces each quoted path in `paths` by its new path.
export function movePaths(text: string, paths: Map<string, string>): string {
  return text.replace(/"(src\/[^"\n]+)"/g, (all: string, path: string) => {
    const to = paths.get(path);
    return to === undefined ? all : `"${to}"`;
  });
}

// Old path to current file of every deleted file whose functions moved, read from the
// `file` and `moved_from` fields of the function metadata. Functions that went to
// several files count for the file that took most of them.
export function foldedPaths(metadata: Record<string, unknown>, exists: (path: string) => boolean): Map<string, string> {
  const votes = new Map<string, Map<string, number>>();
  for (const row of Object.values(metadata)) {
    const { file, moved_from: from } = (row ?? {}) as { file?: unknown; moved_from?: unknown };
    if (typeof file !== "string" || typeof from !== "string" || exists(from) || !exists(file)) continue;
    const to = votes.get(from) ?? new Map<string, number>();
    votes.set(from, to.set(file, (to.get(file) ?? 0) + 1));
  }
  return new Map([...votes].map(([from, to]) => [from, [...to].reduce((a, b) => (b[1] > a[1] ? b : a))[0]]));
}

const RANK = ["machine", "part-of", "lookup", "stateless"];
type Row = { file: string; verdict: string; machine?: string };

// Gives the coverage rows of folded files to the file that holds the functions now.
// Where that file has its own row, the stronger ruling stays and at equal strength
// its own; a dropped row that named another machine is reported.
export function mergeRows(files: Map<string, Row[]>, folded: Map<string, string>, review: string[] = []): Map<string, Row[]> {
  const all = [...files.values()].flat();
  const best = new Map(all.filter((r) => !folded.has(r.file)).map((r) => [r.file, r]));
  for (const row of all) {
    const file = folded.get(row.file);
    if (file === undefined) continue;
    const own = best.get(file);
    const wins = !own || RANK.indexOf(row.verdict) < RANK.indexOf(own.verdict);
    const [kept, lost] = wins ? [row, own] : [own, row];
    best.set(file, kept);
    if (lost?.machine && lost.machine !== kept.machine) review.push(`${file}: ruled by ${kept.machine ?? kept.verdict}, dropped ${lost.machine}`);
  }
  const target = new Map([...best].map(([file, row]) => [row, file]));
  return new Map([...files].map(([name, rows]) => [name, rows.flatMap((r) => (target.has(r) ? [{ ...r, file: target.get(r) ?? r.file }] : []))]));
}

// New number of an old line. `edited` marks a line the diff replaced or removed.
export function moveLine(hunks: Hunk[], line: number): Moved {
  let offset = 0;
  for (const h of hunks) {
    // A pure insertion is reported at the line it follows.
    const end = h.oldCount === 0 ? h.oldStart + 1 : h.oldStart + h.oldCount;
    if (line >= end) offset += h.newCount - h.oldCount;
    else if (h.oldCount > 0 && line >= h.oldStart) return { line: Math.max(h.newStart + Math.min(line - h.oldStart, Math.max(h.newCount - 1, 0)), 1), edited: true };
  }
  return { line: line + offset, edited: false };
}

const REF = /(?<![\w.])((?:[A-Z]+\.)?\w+\.c):(\d+(?:(?:-|\.\.|, ?:?| and :?| to :?)\d+(?![\w%]|\.\w))*)/g;

// Moves references to `changes`' new names and lines. A reference into a deleted
// file is kept unchanged and reported.
export function moveRefs(text: string, changes: Map<string, FileChange>, edited: string[] = []): string {
  return text.replace(REF, (all: string, file: string, lines: string) => {
    const hunks = changes.get(file);
    if (!hunks) return all;
    if (hunks.ambiguous) {
      edited.push(`${file}:${lines} (several changed files have this name)`);
      return all;
    }
    if (hunks.deleted) {
      const to = hunks.relocate ? [...lines.matchAll(/\d+/g)].map((n) => hunks.relocate?.(Number(n[0]))) : [];
      const target = to[0]?.file;
      if (target && to.every((r) => r?.file === target)) {
        let i = 0;
        const moved = `${target}:${lines.replace(/\d+/g, () => String(to[i++]?.line))}`;
        edited.push(`${file}:${lines} -> ${moved} (the file was deleted; moved with its function)`);
        return moved;
      }
      edited.push(`${file}:${lines} (the file was deleted)`);
      return all;
    }
    const own = hunks.renamedTo ?? file;
    const byHunk = [...lines.matchAll(/\d+/g)].map((n) => ({ from: n[0], file: own, ...moveLine(hunks, Number(n[0])) }));
    const byName = byHunk.map((m) => {
      const at = hunks.relocate?.(Number(m.from), m);
      return at ? { from: m.from, ...at, edited: false } : m;
    });
    // One reference names one file: keep the hunks' lines when its lines went to several.
    const to = byName.every((m) => m.file === byName[0].file) ? byName : byHunk;
    for (const m of to) if (m.edited) edited.push(`${file}:${m.from} -> ${m.line}`);
    let i = 0;
    return `${to[0].file}:${lines.replace(/\d+/g, () => String(to[i++].line))}`;
  });
}

/** Runs git in the repository. `git grep` exits 1 when nothing matches: that is an empty result. */
export function git(...args: string[]): string {
  const r = spawnSync("git", ["-C", ROOT, ...args], { encoding: "utf8", timeout: 60_000, maxBuffer: 1 << 28 });
  const empty = args[0] === "grep" && r.status === 1 && !r.stderr;
  if (r.status !== 0 && !empty) throw new Error(`git ${args[0]}: ${r.error?.message ?? r.stderr.trim()}`);
  return r.stdout;
}

export function updateRefs(from?: string): void {
  const from_ = git("rev-parse", "--verify", "--end-of-options", `${from ?? readFileSync(REV_FILE, "utf8").trim()}^{commit}`).trim();
  const head = git("rev-parse", "HEAD").trim();
  const added = new Map<string, string>();
  const diff = git("diff", "-U0", "-M", "--no-ext-diff", from_, head, "--", SRC_ROOT);
  const changes = parseDiff(diff, added);
  const paths = renamedPaths(diff);
  // A move that also rewrote most of the file reads as a delete plus an add of the
  // same name; compare the two blobs directly.
  for (const [name, change] of changes) {
    const to = added.get(name);
    if (!change.deleted || change.ambiguous || to === undefined) continue;
    const hunks = parseDiff(`diff --git a/${name} b/${name}\n${git("diff", "-U0", "--no-ext-diff", `${from_}:${change.path}`, `${head}:${to}`)}`).get(name) ?? [];
    changes.set(name, hunks);
    if (change.path) paths.set(change.path, to);
  }
  const inTree = (path: string): boolean => existsSync(join(ROOT, path));
  const metadata = Bun.TOML.parse(readFileSync(join(ROOT, "rebrew-functions.toml"), "utf8")) as Record<string, unknown>;
  const folded = foldedPaths(metadata, inTree);
  for (const path of paths.keys()) folded.delete(path);
  const hostText = new Map<string, string>();
  const textAt = (path: string): string => {
    if (!hostText.has(path)) hostText.set(path, git("show", `${head}:${path}`));
    return hostText.get(path) ?? "";
  };
  const homes = new Map<string, Home[]>();
  const homesOf = (name: string): Home[] => {
    const known = homes.get(name);
    if (known) return known;
    const pattern = `^[A-Za-z_][[:alnum:]_ *]*(\\b${name}[[:space:]]*\\([^;]*|(\\(\\*)?\\b${name}\\b[^;]*=[[:space:]]*\\{?[[:space:]]*)$`;
    const found = git("grep", "-n", "-E", pattern, head, "--", SRC_ROOT)
      .split("\n")
      .filter(Boolean)
      .map((hit) => {
        const [, path, at] = hit.split(":");
        return { path, line: Number(at) };
      });
    homes.set(name, found);
    return found;
  };
  for (const [, change] of changes) {
    if (change.ambiguous || !change.path) continue;
    const { path } = change;
    let old: string | undefined;
    change.relocate = (line, moved) => {
      old ??= git("show", `${from_}:${path}`);
      const now = change.deleted ? undefined : (paths.get(path) ?? path);
      return followLine(old, line, homesOf, textAt, now && moved ? { path: now, ...moved } : undefined);
    };
  }
  const files = readdirSync(ATLAS, { recursive: true })
    .map(String)
    .filter((f) => /^(data|coverage)\/.*\.json$|^native\.json$/.test(f));
  let updated = 0;
  for (const f of files) {
    const path = join(ATLAS, f);
    const text = readFileSync(path, "utf8");
    const edited: string[] = [];
    const renamed = movePaths(moveRefs(text, changes, edited), paths);
    const moved = f.startsWith("data/") ? movePaths(renamed, folded) : renamed;
    for (const e of edited) console.log(`review ${f}: ${e}${e.endsWith(")") ? "" : " (the line was edited)"}`);
    if (moved === text) continue;
    writeFileSync(path, moved);
    updated++;
  }
  const ledger = new Map(files.filter((f) => f.startsWith("coverage/")).map((f) => [f, JSON.parse(readFileSync(join(ATLAS, f), "utf8")) as Row[]]));
  const review: string[] = [];
  for (const [f, rows] of mergeRows(ledger, folded, review)) {
    if (JSON.stringify(rows) !== JSON.stringify(ledger.get(f))) writeFileSync(join(ATLAS, f), `${JSON.stringify(rows, null, 2)}\n`);
  }
  for (const r of review) console.log(`review coverage: ${r}`);
  writeFileSync(REV_FILE, `${head}\n`);
  console.log(`${changes.size} changed C files, ${updated} definition files updated, now at ${head.slice(0, 9)}`);
}

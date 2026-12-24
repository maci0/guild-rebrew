import { spawnSync } from "node:child_process";
import { readFileSync, readdirSync, writeFileSync } from "node:fs";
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
  // For a deleted file: where the function holding an old line is defined now.
  relocate?: (line: number) => { file: string; line: number } | undefined;
};

const DEF = /^(?!(?:if|while|for|switch|return|typedef|struct|union|enum|else|do)\b)[A-Za-z_][\w\s*]*?\b(\w+)\s*\([^;]*$/;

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

// Name and line of the function definition at or above `line` (1-based) of `text`.
export function enclosingFunction(text: string, line: number): { name: string; line: number } | undefined {
  const lines = text.split("\n");
  for (let i = Math.min(line, lines.length) - 1; i >= 0; i--) {
    const m = DEF.exec(lines[i]);
    if (m) return { name: m[1], line: i + 1 };
  }
  return undefined;
}

const base = (path: string): string => path.split("/").pop() as string;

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

// New number of an old line. `edited` marks a line the diff replaced or removed.
export function moveLine(hunks: Hunk[], line: number): { line: number; edited: boolean } {
  let offset = 0;
  for (const h of hunks) {
    // A pure insertion is reported at the line it follows.
    const end = h.oldCount === 0 ? h.oldStart + 1 : h.oldStart + h.oldCount;
    if (line >= end) offset += h.newCount - h.oldCount;
    else if (h.oldCount > 0 && line >= h.oldStart) return { line: h.newStart + Math.min(line - h.oldStart, Math.max(h.newCount - 1, 0)), edited: true };
  }
  return { line: line + offset, edited: false };
}

const REF = /(?<![\w.])((?:[A-Z]+\.)?\w+\.c):(\d+(?:(?:-|\.\.|, ?:?| and :?)\d+(?![\w.%]))*)/g;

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
    return `${hunks.renamedTo ?? file}:${lines.replace(/\d+/g, (n) => {
      const to = moveLine(hunks, Number(n));
      if (to.edited) edited.push(`${file}:${n} -> ${to.line}`);
      return String(to.line);
    })}`;
  });
}

function git(...args: string[]): string {
  const r = spawnSync("git", ["-C", ROOT, ...args], { encoding: "utf8", timeout: 60_000, maxBuffer: 1 << 28 });
  if (r.status !== 0) throw new Error(`git ${args[0]}: ${r.error?.message ?? r.stderr.trim()}`);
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
  const hostText = new Map<string, string>();
  for (const [, change] of changes) {
    if (!change.deleted || change.ambiguous || change.relocate || !change.path) continue;
    const old = git("show", `${from_}:${change.path}`);
    change.relocate = (line) => {
      const fn = enclosingFunction(old, line);
      if (!fn) return undefined;
      const hits = git("grep", "-n", "-E", `^[A-Za-z_][[:alnum:]_ *]*\\b${fn.name}[[:space:]]*\\([^;]*$`, head, "--", SRC_ROOT)
        .split("\n")
        .filter(Boolean);
      // Several definitions (edition variants): take the body that matches best.
      let best: { file: string; line: number; matched: number } | undefined;
      let tie = false;
      for (const hit of hits.slice(0, 8)) {
        const [, path, at] = hit.split(":");
        if (!hostText.has(path)) hostText.set(path, git("show", `${head}:${path}`));
        const to = matchInFunction(old, fn.line, hostText.get(path) ?? "", Number(at), line);
        if (!to) continue;
        // A line found unchanged in two variants is ambiguous only if both match equally.
        if (best && to.matched === best.matched) tie = true;
        if (!best || to.matched > best.matched) {
          best = { file: base(path), ...to };
          tie = false;
        }
      }
      return best && !tie && hits.length <= 8 ? { file: best.file, line: best.line } : undefined;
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
    const moved = movePaths(moveRefs(text, changes, edited), paths);
    for (const e of edited) console.log(`review ${f}: ${e}${e.endsWith(")") ? "" : " (the line was edited)"}`);
    if (moved === text) continue;
    writeFileSync(path, moved);
    updated++;
  }
  writeFileSync(REV_FILE, `${head}\n`);
  console.log(`${changes.size} changed C files, ${updated} definition files updated, now at ${head.slice(0, 9)}`);
}

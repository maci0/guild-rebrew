import { expect, test } from "bun:test";
import { enclosingFunction, followLine, foldedPaths, git, mapInFunction, mergeRows, moveLine, movePaths, moveRefs, parseDiff, renamedPaths } from "../src/refs";

const changes = parseDiff(
  [
    "diff --git a/src/x/foo.c b/src/x/foo.c",
    "--- a/src/x/foo.c",
    "+++ b/src/x/foo.c",
    "@@ -5,0 +6,2 @@ f",
    "@@ -10,3 +12 @@ f",
    "diff --git a/src/x/gone.c b/src/x/gone.c",
    "deleted file mode 100644",
    "--- a/src/x/gone.c",
    "+++ /dev/null",
    "@@ -1,9 +0,0 @@",
    "diff --git a/src/x/fresh.c b/src/x/fresh.c",
    "new file mode 100644",
    "--- /dev/null",
    "+++ b/src/x/fresh.c",
    "@@ -0,0 +1,40 @@",
    "diff --git a/src/x/moved.c b/src/y/moved.c",
    "similarity index 100%",
    "rename from src/x/moved.c",
    "rename to src/y/moved.c",
    "diff --git a/src/x/old_name.c b/src/x/new_name.c",
    "similarity index 90%",
    "rename from src/x/old_name.c",
    "rename to src/x/new_name.c",
    "--- a/src/x/old_name.c",
    "+++ b/src/x/new_name.c",
    "@@ -3,0 +4,1 @@",
  ].join("\n"),
);
const foo = changes.get("foo.c") ?? [];

test("lines move by the insertions and deletions before them", () => {
  expect([1, 5, 6, 9, 13].map((n) => moveLine(foo, n).line)).toEqual([1, 5, 8, 11, 13]);
  expect(moveLine(foo, 13).edited).toBe(false);
});

test("a reference to an edited line is kept inside the new text and reported", () => {
  expect(moveLine(foo, 12)).toEqual({ line: 12, edited: true });
  const edited: string[] = [];
  expect(moveRefs("see foo.c:11 and bar.c:11", changes, edited)).toBe("see foo.c:12 and bar.c:11");
  expect(edited).toEqual(["foo.c:11 -> 12"]);
});

test("a reference into a deleted head of a file keeps a line number", () => {
  expect(moveLine([{ oldStart: 1, oldCount: 4, newStart: 0, newCount: 0 }], 3)).toEqual({ line: 1, edited: true });
});

test("ranges and lists move, other editions and addresses do not", () => {
  expect(moveRefs("foo.c:6-9, 13 (0x00401234)", changes)).toBe("foo.c:8-11, 13 (0x00401234)");
  expect(moveRefs("GOLD.foo.c:6", changes)).toBe("GOLD.foo.c:6");
  expect(moveRefs("see foo.c:6..9. Then foo.c:6, 13.5 s", changes)).toBe("see foo.c:8..11. Then foo.c:8, 13.5 s");
  expect(moveRefs("foo.c:6 to 9 and 13 match", changes)).toBe("foo.c:8 to 11 and 13 match");
});

test("a reference into a deleted file is kept and reported", () => {
  const edited: string[] = [];
  expect(moveRefs("gone.c:4", changes, edited)).toBe("gone.c:4");
  expect(edited).toEqual(["gone.c:4 (the file was deleted)"]);
});

test("an added file shifts no other file's references", () => {
  expect(changes.has("fresh.c")).toBe(false);
  expect(moveRefs("foo.c:13", changes)).toBe("foo.c:13");
});

test("references follow moves and renames", () => {
  expect(moveRefs("moved.c:7", changes)).toBe("moved.c:7");
  expect(moveRefs("old_name.c:2, 9", changes)).toBe("new_name.c:2, 10");
});

test("a whole quoted path follows its rename, other text does not", () => {
  const paths = renamedPaths("similarity index 100%\nrename from src/x/moved.c\nrename to src/y/moved.c\ndiff --git a/src/x/foo.c b/src/x/foo.c\n");
  expect(movePaths('{ "file": "src/x/moved.c", "doc": "see src/x/moved.c" }', paths)).toBe('{ "file": "src/y/moved.c", "doc": "see src/x/moved.c" }');
  expect(movePaths('"src/x/foo.c"', paths)).toBe('"src/x/foo.c"');
});

test("a name shared by several changed files is not moved", () => {
  const twin = parseDiff(
    ["diff --git a/a/dup.c b/a/dup.c", "@@ -1,0 +2,3 @@", "diff --git a/b/dup.c b/b/dup.c", "@@ -1,0 +2,1 @@"].join("\n"),
  );
  const edited: string[] = [];
  expect(moveRefs("dup.c:9", twin, edited)).toBe("dup.c:9");
  expect(edited).toEqual(["dup.c:9 (several changed files have this name)"]);
});

test("a reference into a deleted file follows its function when relocated", () => {
  const gone = parseDiff(["diff --git a/x/merged.c b/x/merged.c", "deleted file mode 100644", "@@ -1,9 +0,0 @@"].join("\n"));
  const change = gone.get("merged.c");
  if (!change) throw new Error("missing");
  change.relocate = (line) => (line > 2 ? { file: "host.c", line: line + 100 } : undefined);
  const edited: string[] = [];
  expect(moveRefs("merged.c:4-6 and merged.c:1", gone, edited)).toBe("host.c:104-106 and merged.c:1");
  expect(edited).toEqual(["merged.c:4-6 -> host.c:104-106 (the file was deleted; moved with its function)", "merged.c:1 (the file was deleted)"]);
});

test("the enclosing function is the nearest definition above the line", () => {
  const c = ["#include <x.h>", "static int helper(int a)", "{", "\tif (a) {", "\t\treturn foo(a);", "\t}", "}", "void __cdecl d3_Lock(char* p,", "\tint n)", "{", "\treturn;"].join("\n");
  expect(enclosingFunction(c, 5)).toEqual({ name: "helper", line: 2 });
  expect(enclosingFunction(c, 11)).toEqual({ name: "d3_Lock", line: 8 });
  expect(enclosingFunction(c, 1)).toBeUndefined();
});

test("a line keeps its statement when its function moves and is reformatted", () => {
  const oldText = ["int f(int a)", "{", "\tint b;", "\tb = a  +  1;", "\treturn b;", "}"].join("\n");
  const newText = ["/* other */", "}", "", "int f(int a)", "{", "\tint b;", "", "\tb = a + 1;", "\treturn b;", "}"].join("\n");
  expect(mapInFunction(oldText, 1, newText, 4, 4)).toBe(8);
  expect(mapInFunction(oldText, 1, newText, 4, 5)).toBe(9);
});

test("a line rewritten in the moved function is not relocated", () => {
  const oldText = ["int f(int a)", "{", "\treturn a;", "}"].join("\n");
  const newText = ["int f(int a)", "{", "\treturn a * 2;", "}"].join("\n");
  expect(mapInFunction(oldText, 1, newText, 1, 3)).toBeUndefined();
  expect(mapInFunction(oldText, 1, newText, 1, 2)).toBe(2);
});

test("a line stays with its function or table when that moves inside a file", () => {
  const table = ["int (*tab[2])(int x) = {", "\tf,", "\tg,", "};"];
  const f = ["int f(int a)", "{", "\treturn a;", "}"];
  const g = ["int g(int a)", "{", "\tif (a)", "\t\treturn a;", "\treturn 1;", "}"];
  const old = [...f, ...g, ...table].join("\n");
  const now = [...table, ...g, ...f].join("\n");
  const homes: Record<string, number> = { tab: 1, g: 5, f: 11 };
  const follow = (line: number, to: number, edited: boolean) =>
    followLine(old, line, (name) => (name in homes ? [{ path: "s/h.c", line: homes[name] }] : []), () => now, { path: "s/h.c", line: to, edited });
  expect(enclosingFunction(old, 12)).toEqual({ name: "tab", line: 11 });
  // Unchanged text that the diff paired with another function, a replaced line, a table row.
  expect(follow(3, 8, false)).toEqual({ file: "h.c", line: 13 });
  expect(follow(9, 9, true)).toEqual({ file: "h.c", line: 9 });
  expect(follow(13, 1, true)).toEqual({ file: "h.c", line: 3 });
  // The hunks' answer lies in the same function: nothing to correct.
  expect(follow(9, 9, false)).toBeUndefined();
});

test("a line whose statement is gone keeps the hunks' place and is reported", () => {
  const hunks = parseDiff(["diff --git a/x/h.c b/x/h.c", "@@ -3 +3 @@"].join("\n"));
  const change = hunks.get("h.c");
  if (!change) throw new Error("missing");
  change.relocate = (line) => (line === 9 ? { file: "k.c", line: 40 } : undefined);
  const edited: string[] = [];
  expect(moveRefs("h.c:3, h.c:9 and h.c:3-9", hunks, edited)).toBe("h.c:3, k.c:40 and h.c:3-9");
  expect(edited).toEqual(["h.c:3 -> 3", "h.c:3 -> 3"]);
});

test("a function that is gone from the tree has no hits, other git errors stop", () => {
  const file = "tools/fsm-atlas/package.json";
  expect(git("grep", "-n", "no such text", "HEAD", "--", file)).toBe("");
  expect(git("grep", "-c", "fsm-atlas", "HEAD", "--", file)).not.toBe("");
  expect(() => git("grep", "-n", "text", "no-such-revision", "--", file)).toThrow("git grep");
});

test("a deleted file follows its functions to the file that took most of them", () => {
  const there = new Set(["src/new.c", "src/other.c", "src/back.c"]);
  const rows = {
    "GOLD.0x1": { file: "src/new.c", moved_from: "src/old.c" },
    "GOLD.0x2": { file: "src/other.c", moved_from: "src/old.c" },
    "GOLDDE.0x1": { file: "src/new.c", moved_from: "src/old.c" },
    "GOLD.0x3": { file: "src/new.c", moved_from: "src/back.c" },
    "GOLD.0x4": { file: "src/lost.c", moved_from: "src/gone.c" },
    format: 3,
  };
  expect([...foldedPaths(rows, (p) => there.has(p))]).toEqual([["src/old.c", "src/new.c"]]);
});

test("rows of folded files merge: the stronger ruling, then the file's own", () => {
  const first = [
    { file: "old_a.c", verdict: "part-of", machine: "m1" },
    { file: "old_b.c", verdict: "part-of", machine: "m2" },
    { file: "old_c.c", verdict: "lookup" },
  ];
  const second = [
    { file: "a.c", verdict: "stateless" },
    { file: "b.c", verdict: "part-of", machine: "m3" },
  ];
  const folded = new Map([["old_a.c", "a.c"], ["old_b.c", "b.c"], ["old_c.c", "c.c"]]);
  const review: string[] = [];
  const out = mergeRows(new Map([["x", first], ["y", second]]), folded, review);
  expect(out.get("x")).toEqual([{ ...first[0], file: "a.c" }, { ...first[2], file: "c.c" }]);
  expect(out.get("y")).toEqual([second[1]]);
  expect(review).toEqual(["b.c: ruled by m3, dropped m2"]);
});

import { expect, test } from "bun:test";
import { moveLine, moveRefs, parseDiff } from "../src/refs";

const changes = parseDiff(
  ["--- a/src/x/foo.c", "+++ b/src/x/foo.c", "@@ -5,0 +6,2 @@ f", "@@ -10,3 +12 @@ f", "--- a/src/x/gone.c", "+++ /dev/null", "@@ -1,9 +0,0 @@"].join("\n"),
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

test("ranges and lists move, other editions and addresses do not", () => {
  expect(moveRefs("foo.c:6-9, 13 (0x00401234)", changes)).toBe("foo.c:8-11, 13 (0x00401234)");
  expect(moveRefs("GOLD.foo.c:6", changes)).toBe("GOLD.foo.c:6");
});

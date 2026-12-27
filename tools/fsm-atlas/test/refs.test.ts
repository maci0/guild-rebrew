import { expect, test } from "bun:test";
import { type Report, checkRefs, followLines, hashBody, joinRulings, ledgerByFunction, ledgerText, lockOf, moveText, movesOf, similarity } from "../src/refs";
import { type Builds, Sources } from "../src/source";

const builds: Builds = new Map([
  ["GOLDTL", new Set<string>()],
  ["GOLDDETL", new Set(["REBREW_GOLDDETL"])],
  ["GOLD", new Set(["REBREW_GOLD"])],
]);
type Rows = Record<string, [name: string, file: string]>;
const tree = (files: Record<string, string[]>, rows: Rows = {}): Sources =>
  new Sources(
    Object.entries(files).map(([path, lines]): [string, string] => [path, lines.join("\n")]),
    builds,
    Object.fromEntries(Object.entries(rows).map(([key, [name, file]]) => [key, { kind: "FUNCTION", name, file, status: "RELOC" }])),
  );
const none = (): Report => ({ edited: [], open: [], errors: [] });

/** What a page written for one state of the sources says after `bun run refs` in another. */
function follow(page: string, before: Sources, after: Sources): Report & { text: string } {
  const lock = lockOf([page], before);
  const report = none();
  return { text: moveText("page", page, after, lock, movesOf(lock, after), report), ...report };
}

const open = ["int gm_Open(int a)", "{", "\tint n;", "\tn = a + 1;", "\tif (n > 4) {", "\t\treturn 0;", "\t}", "\treturn n;", "}"];
const close = ["void gm_Close(void)", "{", "\tgm_State = 0;", "}"];
const TL: Rows = { "GOLDTL.0x00401000": ["gm_Open", "src/gm_Open.c"], "GOLDTL.0x00402000": ["gm_Close", "src/gm_Close.c"] };
const inUnit: Rows = { "GOLDTL.0x00401000": ["gm_Open", "src/spiel.c"], "GOLDTL.0x00402000": ["gm_Close", "src/spiel.c"] };
const apart = tree({ "src/gm_Open.c": open, "src/gm_Close.c": close }, TL);

test("a function that moves into a unit changes no reference", () => {
  const page = "Tests n (gm_Open:5-7), then gm_Close:3. See gm_Close:1,3 and [gm_Open:8].";
  const unit = tree({ "src/spiel.c": ["/* head */", "#include <windows.h>", ...close, "", "static int gm_State;", ...open] }, inUnit);
  expect(follow(page, apart, unit)).toEqual({ text: page, edited: [], open: [], errors: [] });
  const other = tree({ "src/spiel.c": [...open, "", ...close] }, inUnit);
  expect(follow(page, unit, other).text).toBe(page);
});

test("several programs' bodies in one unit keep their own references", () => {
  const gold = ["int gm_Open(int a)", "{", "\treturn a;", "}"];
  const files = { "src/gm_Open.c": [...open], "src/gold.c": ["#ifdef REBREW_GOLD", ...gold, "#endif"] };
  const before = tree(files, { "GOLDTL.0x00401000": ["gm_Open", "src/gm_Open.c"], "GOLD.0x00403000": ["gm_Open", "src/gold.c"] });
  const after = tree({ "src/spiel.c": ["#ifdef REBREW_GOLD", ...gold, "#else", ...open, "#endif"] }, { "GOLDTL.0x00401000": ["gm_Open", "src/spiel.c"], "GOLD.0x00403000": ["gm_Open", "src/spiel.c"] });
  const page = "gm_Open:6 and GOLD.gm_Open:3";
  expect(follow(page, before, after)).toEqual({ text: page, edited: [], open: [], errors: [] });
});

test("two bodies that become one take one name, and no line goes to a directive", () => {
  const gold = ["int gm_Pick(int index)", "{", "\tif (index >= 0x40) {", "\t\treturn 0;", "\t}", "\treturn index;", "}"];
  const tl = ["int gm_Pick(int index)", "{", "\tif (index >= 0x80) {", "\t\treturn 0;", "\t}", "\treturn index;", "}"];
  const rows = (tlFile: string, goldFile: string): Rows => ({ "GOLDTL.0x00401000": ["gm_Pick", tlFile], "GOLD.0x00403000": ["gm_Pick", goldFile] });
  const before = tree({ "src/a.c": tl, "src/b.c": ["#ifdef REBREW_GOLD", ...gold, "#endif"] }, rows("src/a.c", "src/b.c"));
  const one = ["int gm_Pick(int index)", "{", "#ifdef REBREW_GOLD", "\tif (index >= 0x40) {", "#else", "\tif (index >= 0x80) {", "#endif", "\t\treturn 0;", "\t}", "\treturn index;", "}"];
  const after = tree({ "src/a.c": one }, rows("src/a.c", "src/a.c"));
  expect(follow("gm_Pick:3,6 and GOLD.gm_Pick:3,4", before, after)).toEqual({ text: "gm_Pick:6,10 and gm_Pick:4,8", edited: [], open: [], errors: [] });
});

test("a function with a new name is found by its address", () => {
  const renamed = tree({ "src/spiel.c": ["int gm_OpenHouse(int a)", ...open.slice(1)] }, { "GOLDTL.0x00401000": ["gm_OpenHouse", "src/spiel.c"] });
  const r = follow("gm_Open returns 0 (gm_Open:6). gm_OpenDoor stays.", apart, renamed);
  expect(r.text).toBe("gm_OpenHouse returns 0 (gm_OpenHouse:6). gm_OpenDoor stays.");
});

test("a table or macro is followed to a header", () => {
  const table = ["int gm_Prices[2] = {", "\t5,", "\t9,", "};"];
  const macro = ["#define gm_Limit(a) \\", "\t((a) < 4)"];
  const page = "gm_Prices:3 and gm_Limit:2";
  expect(follow(page, tree({ "src/a.c": [...macro, ...table] }), tree({ "src/a.c": ["int x;"], "src/a.h": ["", ...table, ...macro] })).text).toBe(page);
});

test("a variable with a new name is found by its address, and its statements keep their lines", () => {
  const state = (name: string, ...lines: string[]): Sources =>
    new Sources([["src/spiel.c", [`int ${name};`, "void f(void)", "{", ...lines, "}"].join("\n")]], builds, { "GOLDTL.0x00401000": { name: "f", file: "src/spiel.c" } }, { "GOLDTL.0x00601000": { name }, "GOLD.0x00602000": { name } });
  const before = state("g_panic", "\tg_panic = 0;", "\tif (g_panic == 1) {", "\t\texit(1);", "\t}");
  const after = state("err_Panic", "\tint n;", "\terr_Panic = 0;", "\tif (err_Panic == 1) {", "\t\texit(1);", "\t}");
  expect(follow("g_panic is tested (f:4,5). g_panics stays.", before, after)).toEqual({ text: "err_Panic is tested (f:5,6). g_panics stays.", edited: [], open: [], errors: [] });
  // The old name still stands at another address: nothing is renamed.
  const both = new Sources([], builds, {}, { "GOLDTL.0x00601000": { name: "err_Panic" }, "GOLD.0x00602000": { name: "g_panic" } });
  expect(follow("g_panic is tested.", before, both).text).toBe("g_panic is tested.");
});

const body = (...lines: string[]): string[] => ["void f(char* obj)", "{", ...lines, "}"];
const place = (before: string[], after: string[], line: number): number | undefined => followLines(hashBody(before), after, new Map([[line, before[line - 1]]])).get(line)?.line;

test("a statement whose variables got other names keeps its line", () => {
  const before = body("\tslots = d3_AnimSlots;", "\tfor (i = 0; i < 4; i++) {", "\t\tslots[i].frame = 0;", "\t}");
  const after = body("", "\t/* ADDRESS: GOLD 0x00401000 */", "\tanims = d3_AnimSlots;", "\tfor (i = 0; i < 4; i++) {", "\t\tanims[i].frame = 0;", "\t}");
  expect(place(before, after, 3)).toBe(5);
  expect(place(before, after, 5)).toBe(7);
  const highlight = body("\tif (*(int*) (obj + 0x1cc) != 0) {", "\t\td3_SetHighlight(obj, 1);", "\t}");
  const object = ["void f(char* object)", "{", "\tif (*(int*) (object + 0x1cc) != 0) {", "\t\td3_SetHighlight(object, 1);", "\t}", "}"];
  expect(place(highlight, object, 4)).toBe(4);
});

test("a cast more or less does not change a statement", () => {
  expect(similarity("return *(int*) &d3_Mode;", "return d3_Mode;")).toBe(1);
  expect(similarity("free((void*) list);", "free(list);")).toBe(1);
  expect(similarity("a = b + 1;", "return gm_Count;")).toBeLessThan(0.3);
});

test("a line goes to nothing rather than to a guess", () => {
  const before = body("\tgm_Count = gm_Count + 1;", "\tgm_Send(1);");
  // The statement is gone, or two new ones look like it.
  expect(place(before, body("\tgm_Send(1);"), 3)).toBeUndefined();
  expect(place(before, body("\tgm_Count = gm_Count + 2;", "\tgm_Count = gm_Count + 3;", "\tgm_Send(1);"), 3)).toBeUndefined();
  // One of two equal blocks is gone: which one is not known.
  const twice = body("\tif (a) {", "\t\treturn;", "\t}", "\tif (b) {", "\t\treturn;", "\t}");
  expect(place(twice, body("\tif (c) {", "\t\treturn;", "\t}"), 4)).toBeUndefined();
});

test("equal lines are told apart by what stands around them", () => {
  const before = body("\tif (a) {", "\t\treturn;", "\t}", "\tgm_Send(1);", "\tif (b) {", "\t\treturn;", "\t}");
  const after = body("\tif (c) {", "\t\treturn;", "\t}", ...before.slice(2, -1));
  expect(place(before, after, 4)).toBe(7);
  expect(place(before, after, 8)).toBe(11);
});

test("a statement that changed places inside its function is followed", () => {
  const before = body("\tgm_First = 1;", "\tgm_Second = 2;", "\tgm_Third = 3;");
  const after = body("\tgm_Second = 2;", "\tgm_Third = 3;", "\tgm_First = 1;");
  expect(place(before, after, 3)).toBe(5);
});

test("a lost line and a range that turned around are marked and listed", () => {
  const before = body("\tgm_First = 1;", "\tgm_Second = 2;", "\tgm_Third = 3;");
  const rows: Rows = { "GOLDTL.0x00401000": ["f", "src/a.c"] };
  const page = "f:3, f:4 and f:3-5";
  const lost = follow(page, tree({ "src/a.c": before }, rows), tree({ "src/a.c": body("\tgm_Second = 2;", "\tgm_Third = 3;") }, rows));
  expect(lost.text).toBe("f:?, f:3 and f:?");
  expect(lost.open).toEqual([{ page: "page", was: "3", ref: "f:?", text: "gm_First = 1;" }, { page: "page", was: "3-5", ref: "f:?", text: "gm_First = 1;" }]);
  const turned = follow(page, tree({ "src/a.c": before }, rows), tree({ "src/a.c": body("\tgm_Second = 2;", "\tgm_Third = 3;", "\tgm_First = 1;") }, rows));
  expect(turned.text).toBe("f:5, f:3 and f:?");
});

test("a reference as an editor shows it becomes one to the function", () => {
  const unit = tree({ "src/spiel.c": [...open, "", ...close] }, inUnit);
  const r = none();
  const convert = (text: string): string => moveText("page", text, unit, new Map(), new Map(), r);
  expect(convert("spiel.c:5-7,13 and src/spiel.c:4")).toBe("gm_Open:5-7, gm_Close:3 and gm_Open:4");
  // A number after a reference is not a line.
  expect(convert("spiel.c:4, 256 colors, spiel.c:13 (opcode 1) and 98")).toBe("gm_Open:4, 256 colors, gm_Close:3 (opcode 1) and 98");
  expect(convert("see gm_Open.c, spiel.c and other.c")).toBe("see gm_Open, spiel.c and other.c");
  expect(r.errors).toEqual([]);
  expect(convert("spiel.c:10, gone.c:3, spiel.c:8-13")).toBe("spiel.c:10, gone.c:3, spiel.c:8-13");
  expect(r.errors.map((e) => e.split(": ")[2].split(";")[0])).toEqual(["not inside one definition", "no such file", "not inside one definition"]);
});

test("a long name in parentheses does not slow the comparison", () => {
  const line = `f(${"a".repeat(30)});`;
  expect(similarity(line, line)).toBe(1);
}, 1000);

test("times, addresses and other colons are no references", () => {
  const text = "At 18:00, 0x00401000:4, http://x:80, note:3 and a ratio of 1:2.";
  expect(moveText("page", text, apart, new Map(), new Map(), none())).toBe(text);
  expect(checkRefs(new Map([["page", text]]), apart, new Map())).toEqual({ errors: [], warnings: [] });
});

test("the check counts the references without a line in the pages it is given", () => {
  const texts = new Map([["a", "gm_Open:4 and gm_Open:?"], ["b", "GOLD.gm_Close:?, open?"]]);
  expect(checkRefs(texts, apart, lockOf(texts.values(), apart)).warnings).toEqual(["2 references lost their line, see refs-open.json"]);
});

test("the check names references that cannot be right", () => {
  const page = "gm_Open:4 gm_Open:12 gm_Close:3-2 gm_Gone:3 spiel.c:3";
  const { errors } = checkRefs(new Map([["page", page]]), apart, lockOf([page], apart));
  expect(errors.map((e) => e.split(": ").slice(1, 2)[0])).toEqual(["gm_Open:12", "gm_Close:3-2", "gm_Gone:3", "spiel.c:3"]);
  const changed = tree({ "src/gm_Open.c": [...open.slice(0, 3), "\tn = 2;", ...open.slice(4)] }, { "GOLDTL.0x00401000": ["gm_Open", "src/gm_Open.c"] });
  expect(checkRefs(new Map([["page", "gm_Open:4"]]), changed, lockOf(["gm_Open:4"], apart)).warnings[0]).toContain("1 cited definitions changed");
});

test("ledger rows of files become rows of their functions", () => {
  const unit = tree({ "src/spiel.c": [...open, ...close], "src/gm_Open.c": open, "src/tab.c": ["int gm_Prices[2] = {", "\t5,", "\t9,", "};"] }, { ...inUnit, "GOLD.0x00403000": ["gm_Open", "src/gm_Open.c"] });
  const report = none();
  const files = new Map([
    ["a", [{ file: "src/spiel.c", verdict: "part-of", machine: "m1" }, { file: "src/tab.c", verdict: "lookup" }]],
    ["b", [{ file: "src/gm_Open.c", verdict: "stateless" }, { functions: ["gm_Send"], verdict: "stateless" }]],
  ]);
  const rows = ledgerByFunction(files, unit, report);
  expect(rows.get("a")).toEqual([{ functions: ["gm_Close"], verdict: "part-of", machine: "m1" }, { functions: ["gm_Prices"], verdict: "lookup" }]);
  expect(rows.get("b")).toEqual([{ functions: ["gm_Open"], verdict: "stateless" }, { functions: ["gm_Send"], verdict: "stateless" }]);
  expect(report.edited).toEqual(["coverage: gm_Open: ruled by stateless, not m1"]);
  expect(ledgerText([{ functions: ["gm_A", "gm_B"], verdict: "lookup" }])).toBe('[\n  {\n    "functions": ["gm_A", "gm_B"],\n    "verdict": "lookup"\n  }\n]\n');
});

test("two names of one function become one ruling", () => {
  const files = new Map([
    ["a", [{ functions: ["gm_Old"], verdict: "part-of", machine: "m1" }, { functions: ["gm_New", "gm_Other"], verdict: "part-of", machine: "m1" }]],
    ["b", [{ functions: ["gm_Alone", "gm_Older"], verdict: "stateless", reason: "pure" }]],
  ]);
  const renamed = new Map([["gm_Old", "gm_New"], ["gm_Older", "gm_Other"], ["gm_Alone", "gm_Single"]]);
  const rows = joinRulings(files, renamed);
  expect(rows.get("a")).toEqual([{ functions: ["gm_New", "gm_Other"], verdict: "part-of", machine: "m1" }]);
  expect(rows.get("b")).toEqual([{ functions: ["gm_Alone"], verdict: "stateless", reason: "pure" }]);
});

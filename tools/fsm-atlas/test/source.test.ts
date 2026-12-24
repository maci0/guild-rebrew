import { expect, test } from "bun:test";
import { type Builds, Sources, blank, condition, definitionsOf } from "../src/source";

const builds: Builds = new Map([
  ["GOLDTL", new Set<string>()],
  ["GOLDDETL", new Set(["REBREW_GOLDDETL"])],
  ["GOLD", new Set(["REBREW_GOLD"])],
]);
const found = (text: string): string[] => definitionsOf("src/a.c", text, builds).map((d) => `${d.kind} ${d.name} ${d.start}-${d.end} ${d.modules.join()}`);
const ALL = "GOLDTL,GOLDDETL,GOLD";

test("comments and strings keep their places but not their braces", () => {
  expect(blank('a /* { */ "}" b')).toBe("a             b");
  expect(blank("a // {\nb")).toBe("a     \nb");
  expect(blank('"/* x */" /* y */', true)).toBe('"/* x */"        ');
});

test("a condition no build decides stays open", () => {
  const known = new Set(["REBREW_GOLD", "REBREW_GOLDDETL"]);
  const gold = new Set(["REBREW_GOLD"]);
  expect(condition("defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)", gold, known)).toBe(true);
  expect(condition("defined REBREW_GOLDDETL || 0", gold, known)).toBe(false);
  expect(condition("defined(__clang__)", gold, known)).toBeUndefined();
  expect(condition("defined(__clang__) || defined(REBREW_GOLD)", gold, known)).toBe(true);
  expect(condition("_MSC_VER >= 1200", gold, known)).toBeUndefined();
});

test("each kind of definition is found with its first and last line", () => {
  const text = [
    "#define LIMIT(a) \\",
    "\t((a) < 4)",
    "extern int other;",
    "int declared(int a);",
    "struct point {",
    "\tint x;",
    "};",
    "typedef void (*handler)(int);",
    "static const int table[2] = {",
    "\t1,",
    "\t2,",
    "};",
    "int (*pick[2])(int x) = {",
    "\tf,",
    "};",
    "static int __stdcall f(int a,",
    "\tint (*g)(int))",
    "{",
    '\tchar* s = "}";',
    "\treturn a; /* } */",
    "}",
    "int count;",
  ].join("\n");
  expect(found(text)).toEqual([
    `macro LIMIT 1-2 ${ALL}`,
    `declaration other 3-3 ${ALL}`,
    `declaration declared 4-4 ${ALL}`,
    `type point 5-7 ${ALL}`,
    `type handler 8-8 ${ALL}`,
    `variable table 9-12 ${ALL}`,
    `variable pick 13-15 ${ALL}`,
    `function f 16-21 ${ALL}`,
    `variable count 22-22 ${ALL}`,
  ]);
});

test("bodies under #if belong to the programs that compile them", () => {
  const text = ["#if defined(REBREW_GOLD)", "int f(void)", "{", "\treturn 1;", "}", "#else", "int f(void)", "{", "\treturn 2;", "}", "#endif"].join("\n");
  expect(found(text)).toEqual(["function f 2-5 GOLD", "function f 7-10 GOLDTL,GOLDDETL"]);
});

test("one body with a head per program is one definition", () => {
  const text = ["#ifdef REBREW_GOLD", "int f(int a)", "{", "#else", "int f(long a)", "{", "#endif", "\treturn 1;", "}", "int g;"].join("\n");
  expect(found(text)).toEqual([`function f 2-9 ${ALL}`, `variable g 10-10 ${ALL}`]);
});

test("braces opened in both branches of an #if count once", () => {
  const text = ["void f(void)", "{", "#ifdef REBREW_GOLD", "\tif (a) {", "#else", "\tif (b) {", "#endif", "\t}", "}", "void g(void)", "{", "}"].join("\n");
  expect(found(text)).toEqual([`function f 1-9 ${ALL}`, `function g 10-12 ${ALL}`]);
});

const f = (n: number): string => `int f(void)\n{\n\treturn ${n};\n}\n`;
const row = (name: string, file: string): Record<string, string> => ({ kind: "FUNCTION", name, file, status: "RELOC" });

test("a plain name is the first program's body, a prefix names another one", () => {
  const sources = new Sources([["src/u.c", `#ifdef REBREW_GOLD\n${f(1)}#else\n${f(2)}#endif\n`]], builds, {
    "GOLD.0x00401000": row("f", "src/u.c"),
    "GOLDTL.0x00402000": row("f", "src/u.c"),
    "GOLDDETL.0x00403000": row("f", "src/u.c"),
  });
  expect(sources.resolve("f")?.start).toBe(7);
  expect(sources.resolve("GOLDDETL.f")?.start).toBe(7);
  expect(sources.resolve("GOLD.f")?.start).toBe(2);
  expect(sources.bodies("f").map((d) => sources.keyOf(d))).toEqual(["f", "GOLD.f"]);
  expect(sources.at("GOLD 0x00401000")?.start).toBe(2);
});

test("the row decides between two files with a function of one name", () => {
  const files: [string, string][] = [["src/a.c", f(1)], ["src/b.c", f(2)]];
  const sources = new Sources(files, builds, { "GOLDTL.0x00402000": row("f", "src/b.c") });
  expect(sources.resolve("f")?.path).toBe("src/b.c");
  // Without rows nothing tells them apart, so no reference is accepted.
  expect(new Sources(files, builds, {}).resolve("f")).toBeUndefined();
});

test("addresses above a definition and in its rows are both kept", () => {
  const text = `/* ADDRESS: GOLD 0x401000 */\n${f(1)}`;
  const sources = new Sources([["src/a.c", text]], builds, { "GOLDTL.0x00402000": row("f", "src/a.c") });
  expect(sources.resolve("f")?.addresses).toEqual(["GOLD 0x00401000", "GOLDTL 0x00402000"]);
  expect(sources.enclosing("src/a.c", 1)).toBeUndefined();
  expect(sources.enclosing("src/a.c", 4)?.name).toBe("f");
});

test("a row of a linked library is known although it has no body", () => {
  const library = { kind: "LIBRARY", name: "memcpy", file: "src/library.h" };
  const sources = new Sources([["src/library.h", "/* GOLDTL 0x00405000 memcpy */"]], builds, { "GOLDTL.0x00405000": library, "GOLDTL.0x00406000": { size: 4 }, format: 3 });
  expect([...sources.rows.keys()]).toEqual(["GOLDTL 0x00405000"]);
  expect(sources.at("GOLDTL 0x00405000")).toBeUndefined();
});

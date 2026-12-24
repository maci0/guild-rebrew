import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { ATLAS, loadMachines } from "../src/cli";
import { type Curiosity, validateCuriosities } from "../src/schema";

const ids = new Set(["door", "lock"]);
const good: Curiosity = { title: "A door", category: "bug", machine: "door", text: "It sticks.", evidence: ["door_Open:1"], basis: "source" };

test("a complete curiosity validates", () => {
  expect(validateCuriosities([good, { ...good, title: "Two doors", machines: ["lock"] }], ids)).toEqual([]);
});

test("a curiosity naming a missing machine fails", () => {
  expect(validateCuriosities([{ ...good, machine: "window" }], ids)).toEqual(["curiosities.json[0] A door: machine window does not exist"]);
  expect(validateCuriosities([{ ...good, machines: ["window"] }], ids)).toEqual(["curiosities.json[0] A door: machine window does not exist"]);
});

test("missing or unknown fields fail", () => {
  const { text: _, ...noText } = good;
  expect(validateCuriosities([noText], ids)).toEqual(["curiosities.json[0] A door: missing text"]);
  expect(validateCuriosities([{ ...good, evidence: [] }], ids)).toHaveLength(1);
  expect(validateCuriosities([{ ...good, category: "funny" }], ids)).toHaveLength(1);
  expect(validateCuriosities([{ ...good, basis: "rumour" }], ids)).toHaveLength(1);
  expect(validateCuriosities([good, good], ids)).toEqual(["curiosities.json[1] A door: duplicate title"]);
  expect(validateCuriosities({}, ids)).toEqual(["curiosities.json: must be an array"]);
});

test("the atlas curiosities validate", () => {
  const list = JSON.parse(readFileSync(join(ATLAS, "curiosities.json"), "utf8"));
  expect(validateCuriosities(list, new Set(loadMachines().machines.map((m) => m.id)))).toEqual([]);
}, 60_000);

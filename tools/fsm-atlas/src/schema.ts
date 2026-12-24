import { parseAction, parseExpr, varsOf } from "./expr";

export type Variable = {
  name: string;
  role: "input" | "internal" | "output";
  type: "int" | "bool";
  init: number;
  min?: number;
  max?: number;
  values?: Record<string, string>;
  doc?: string;
};
export type State = {
  id: string;
  label: string;
  value?: string;
  doc?: string;
  kind?: "normal" | "final" | "choice";
  machine?: string;
  entry?: string[];
};
export type Transition = {
  from: string;
  to: string;
  event?: string;
  guard?: string;
  actions?: string[];
  calls?: string[];
  returns?: string;
  doc?: string;
  src?: string;
};
export type Source = {
  // Filled in by the build from the function's row; the data files leave it out.
  file?: string;
  function: string;
  module?: string;
  va?: string;
  status?: string;
  basis: "source" | "native";
};
export type Machine = {
  id: string;
  title: string;
  level: 0 | 1 | 2 | 3 | 4;
  parent: string | null;
  subsystem: string;
  kind: "fsm" | "dispatcher" | "sequence" | "lifecycle" | "protocol" | "flags";
  summary: string;
  stateVar?: string;
  sources: Source[];
  variables: Variable[];
  events: { id: string; label: string; doc?: string }[];
  initial: string;
  states: State[];
  transitions: Transition[];
  notes?: string[];
  findings?: string[];
};
// One ruling on the functions of a program part, by name, so that it stays right when they
// move to another file.
export type LedgerRow = {
  functions: string[];
  verdict: "machine" | "part-of" | "lookup" | "stateless";
  machine?: string;
  reason?: string;
};

const ID = /^[a-z0-9]+(-[a-z0-9]+)*$/;
const NAME = /^[A-Za-z_][A-Za-z0-9_]*$/;
const KINDS = ["fsm", "dispatcher", "sequence", "lifecycle", "protocol", "flags"];

export function validateMachine(m: Machine): string[] {
  const e: string[] = [];
  const req = (c: unknown, msg: string) => {
    if (!c) e.push(msg);
  };
  req(typeof m.id === "string" && ID.test(m.id), `id must be kebab-case: ${m.id}`);
  req(typeof m.title === "string" && m.title.length > 0, "title missing");
  req([0, 1, 2, 3, 4].includes(m.level), "level must be 0..4");
  req(m.parent === null || typeof m.parent === "string", "parent must be an id or null");
  req(m.level === 0 || m.parent, "only level 0 machines may have a null parent");
  req(typeof m.subsystem === "string" && m.subsystem, "subsystem missing");
  req(KINDS.includes(m.kind), `kind must be one of ${KINDS.join(", ")}`);
  req(typeof m.summary === "string" && m.summary.length >= 20, "summary missing or too short");
  req(Array.isArray(m.sources) && m.sources.length > 0, "sources missing");
  for (const s of m.sources ?? []) {
    req(s.function, "source.function missing");
    req(s.basis === "source" || s.basis === "native", `source.basis must be source or native (${s.function})`);
    req(s.file === undefined, `source.file is taken from the function's row; \`bun run refs\` removes it (${s.function})`);
    req(s.basis !== "native" || (s.module && s.va), `native source needs module and va (${s.function})`);
  }
  req(Array.isArray(m.variables), "variables must be an array");
  req(Array.isArray(m.events), "events must be an array");
  req(Array.isArray(m.states) && m.states.length >= 2, "at least two states required");
  req(Array.isArray(m.transitions) && m.transitions.length >= 1, "at least one transition required");
  if (e.length) return e;

  const vars = new Set<string>();
  for (const v of m.variables) {
    req(NAME.test(v.name), `variable name invalid: ${v.name}`);
    req(!vars.has(v.name), `duplicate variable ${v.name}`);
    vars.add(v.name);
    req(["input", "internal", "output"].includes(v.role), `variable ${v.name}: bad role`);
    req(v.type === "int" || v.type === "bool", `variable ${v.name}: type must be int or bool`);
    req(Number.isInteger(v.init), `variable ${v.name}: init must be an integer`);
    req(v.min === undefined || v.max === undefined || v.min <= v.max, `variable ${v.name}: min > max`);
    req(typeof v.doc === "string" && v.doc.length >= 12, `variable ${v.name}: doc must say what the value means in the game`);
  }
  const events = new Set<string>();
  for (const ev of m.events) {
    req(ID.test(ev.id), `event id must be kebab-case: ${ev.id}`);
    req(!events.has(ev.id), `duplicate event ${ev.id}`);
    events.add(ev.id);
    req(ev.label, `event ${ev.id}: label missing`);
    req(typeof ev.doc === "string" && ev.doc.length >= 12, `event ${ev.id}: doc must say what the stimulus means in the game`);
  }
  const states = new Map<string, State>();
  for (const s of m.states) {
    req(ID.test(s.id), `state id must be kebab-case: ${s.id}`);
    req(!states.has(s.id), `duplicate state ${s.id}`);
    states.set(s.id, s);
    req(s.label, `state ${s.id}: label missing`);
    req(typeof s.doc === "string" && s.doc.length >= 12, `state ${s.id}: doc must say what the state means`);
    req(s.value === undefined || typeof s.value === "string", `state ${s.id}: value must be a string`);
    req(!s.kind || ["normal", "final", "choice"].includes(s.kind), `state ${s.id}: bad kind`);
    for (const a of s.entry ?? []) checkAction(a, vars, e, `state ${s.id} entry`);
  }
  req(states.has(m.initial), `initial state ${m.initial} is not defined`);
  const usedEvents = new Set<string>();
  m.transitions.forEach((t, i) => {
    const at = `transition ${i} (${t.from} -> ${t.to})`;
    req(t.from === "*" || states.has(t.from), `${at}: unknown from`);
    req(typeof t.doc === "string" && t.doc.length >= 12, `${at}: doc must say what the step means`);
    for (const k of ["returns", "src"] as const) req(t[k] === undefined || typeof t[k] === "string", `${at}: ${k} must be a string`);
    // `* -> *` is an internal transition: actions run and the state stays the same.
    req(states.has(t.to) || (t.to === "*" && t.from === "*"), `${at}: unknown to`);
    req(t.to !== "*" || t.event !== undefined, `${at}: an internal transition needs an event`);
    if (t.event !== undefined) {
      req(events.has(t.event), `${at}: unknown event ${t.event}`);
      usedEvents.add(t.event);
    }
    req(states.get(t.from)?.kind !== "final", `${at}: leaves a final state`);
    if (t.guard !== undefined) {
      try {
        for (const v of varsOf(parseExpr(t.guard))) req(vars.has(v), `${at}: guard uses undeclared ${v}`);
      } catch (err) {
        e.push(`${at}: guard: ${(err as Error).message}`);
      }
    }
    for (const a of t.actions ?? []) checkAction(a, vars, e, at);
  });
  for (const ev of events) req(usedEvents.has(ev), `event ${ev} is never used`);
  for (const s of states.values()) {
    if (s.kind === "choice") {
      const out = m.transitions.filter((t) => t.from === s.id);
      req(out.length > 0 && out.every((t) => t.event === undefined), `choice state ${s.id} needs only eventless exits`);
    }
  }
  // Reachability from the initial state; wildcard transitions leave every non-final state.
  const seen = new Set<string>([m.initial]);
  const queue = [m.initial];
  while (queue.length) {
    const cur = queue.pop() as string;
    for (const t of m.transitions) {
      const applies = t.from === cur || (t.from === "*" && states.get(cur)?.kind !== "final");
      if (applies && t.to !== "*" && !seen.has(t.to)) {
        seen.add(t.to);
        queue.push(t.to);
      }
    }
  }
  for (const s of states.keys()) req(seen.has(s), `state ${s} is unreachable from ${m.initial}`);
  return e;
}

function checkAction(src: string, vars: Set<string>, e: string[], at: string): void {
  try {
    const a = parseAction(src);
    if (!vars.has(a.target)) e.push(`${at}: action assigns undeclared ${a.target}`);
    for (const v of varsOf(a.value)) if (!vars.has(v)) e.push(`${at}: action uses undeclared ${v}`);
  } catch (err) {
    e.push(`${at}: action: ${(err as Error).message}`);
  }
}

export const CURIOSITY_CATEGORIES = ["exploit", "bug", "dead", "odd"] as const;
export const CURIOSITY_BASES = ["native", "source", "observed"] as const;
export type Curiosity = {
  title: string;
  category: (typeof CURIOSITY_CATEGORIES)[number];
  machine: string;
  machines?: string[];
  text: string;
  evidence: string[];
  basis: (typeof CURIOSITY_BASES)[number];
};

// Entries of curiosities.json: every field present, known category and basis, machines that exist.
export function validateCuriosities(list: unknown, ids: Set<string>): string[] {
  if (!Array.isArray(list)) return ["curiosities.json: must be an array"];
  const e: string[] = [];
  const titles = new Set<string>();
  list.forEach((c: Partial<Curiosity>, i) => {
    const at = `curiosities.json[${i}]${typeof c?.title === "string" ? ` ${c.title}` : ""}`;
    for (const f of ["title", "text"] as const) if (typeof c?.[f] !== "string" || !c[f].trim()) e.push(`${at}: missing ${f}`);
    if (typeof c?.title === "string") {
      if (titles.has(c.title)) e.push(`${at}: duplicate title`);
      titles.add(c.title);
    }
    if (!CURIOSITY_CATEGORIES.includes(c?.category as Curiosity["category"])) e.push(`${at}: category must be one of ${CURIOSITY_CATEGORIES.join(", ")}`);
    if (!CURIOSITY_BASES.includes(c?.basis as Curiosity["basis"])) e.push(`${at}: basis must be one of ${CURIOSITY_BASES.join(", ")}`);
    if (typeof c?.machine !== "string") e.push(`${at}: missing machine`);
    else if (!ids.has(c.machine)) e.push(`${at}: machine ${c.machine} does not exist`);
    if (c?.machines !== undefined) {
      if (!Array.isArray(c.machines)) e.push(`${at}: machines must be an array`);
      else for (const id of c.machines) if (!ids.has(id)) e.push(`${at}: machine ${id} does not exist`);
    }
    if (!Array.isArray(c?.evidence) || !c.evidence.length || c.evidence.some((x) => typeof x !== "string" || !x.trim())) e.push(`${at}: evidence must be a non-empty list of references`);
    for (const f of ["title", "text"] as const) if (typeof c?.[f] === "string" && c[f].includes("—")) e.push(`${at}: ${f} contains an em dash`);
  });
  return e;
}

import type { Machine } from "./schema";

// Mermaid reads < and > as markup and does not decode entities in state diagram labels.
const clean = (s: string): string => s.replace(/"/g, "'").replace(/:/g, "∶").replace(/[;#{}]/g, " ").replace(/<=/g, "≤").replace(/>=/g, "≥").replace(/</g, "＜").replace(/>/g, "＞").replace(/\s+/g, " ").trim();
const clip = (s: string, n: number): string => (s.length > n ? `${s.slice(0, n - 1)}…` : s);

export function mermaidOf(m: Machine): string {
  const alias = new Map<string, string>();
  m.states.forEach((s, i) => {
    alias.set(s.id, `s${i}`);
  });
  const lines = ["stateDiagram-v2"];
  if (m.kind === "dispatcher" || m.states.length > 14) lines.push("    direction LR");
  for (const s of m.states) lines.push(`    state "${clean(s.label)}" as ${alias.get(s.id)}`);
  const usesAny = m.transitions.some((t) => t.from === "*");
  if (usesAny) lines.push(`    state "any state" as any_state`);
  lines.push(`    [*] --> ${alias.get(m.initial)}`);
  for (const t of m.transitions) {
    const from = t.from === "*" ? "any_state" : alias.get(t.from);
    const parts: string[] = [];
    if (t.event) parts.push(clean(t.event));
    if (t.guard) parts.push(`[${clean(clip(t.guard, 48))}]`);
    lines.push(`    ${from} --> ${t.to === "*" ? "any_state" : alias.get(t.to)}${parts.length ? `: ${parts.join(" ")}` : ""}`);
  }
  for (const s of m.states) if (s.kind === "final") lines.push(`    ${alias.get(s.id)} --> [*]`);
  return lines.join("\n");
}

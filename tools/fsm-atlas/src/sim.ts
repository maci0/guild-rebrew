import { type Env, evalNode, parseAction, parseExpr, runAction } from "./expr";
import type { Machine, Transition } from "./schema";

export type Step = { index: number; transition: Transition; from: string; to: string; auto: boolean };
export type FireResult = { steps: Step[]; error?: string };

const MAX_AUTO = 64;

// One simulated instance of a machine. Deterministic: among the transitions leaving the
// current state for the fired event, the first in file order whose guard holds is taken.
export class Sim {
  state: string;
  env: Env = {};
  constructor(readonly m: Machine) {
    this.state = m.initial;
    this.reset();
  }
  reset(): void {
    this.state = this.m.initial;
    this.env = {};
    for (const v of this.m.variables) this.env[v.name] = v.init;
  }
  isFinal(): boolean {
    return this.m.states.find((s) => s.id === this.state)?.kind === "final";
  }
  private candidates(event: string | undefined): number[] {
    const out: number[] = [];
    this.m.transitions.forEach((t, i) => {
      if (t.event !== event) return;
      if (t.from === this.state || (t.from === "*" && !this.isFinal())) out.push(i);
    });
    return out;
  }
  guardHolds(t: Transition): boolean {
    return t.guard === undefined || evalNode(parseExpr(t.guard), this.env) !== 0;
  }
  // Index of the transition an event would take now, or -1.
  enabled(event: string | undefined): number {
    for (const i of this.candidates(event)) {
      try {
        if (this.guardHolds(this.m.transitions[i])) return i;
      } catch {
        return -1;
      }
    }
    return -1;
  }
  availableEvents(): { id: string; enabled: boolean }[] {
    const ids = new Set<string>();
    for (const t of this.m.transitions) {
      if (t.event && (t.from === this.state || (t.from === "*" && !this.isFinal()))) ids.add(t.event);
    }
    return [...ids].map((id) => ({ id, enabled: this.enabled(id) >= 0 }));
  }
  private take(i: number, auto: boolean): Step {
    const t = this.m.transitions[i];
    const from = this.state;
    for (const a of t.actions ?? []) runAction(parseAction(a), this.env);
    if (t.to === "*") return { index: i, transition: t, from, to: from, auto };
    this.state = t.to;
    const entered = this.m.states.find((s) => s.id === t.to);
    for (const a of entered?.entry ?? []) runAction(parseAction(a), this.env);
    return { index: i, transition: t, from, to: t.to, auto };
  }
  // Fire an event, then follow eventless transitions until none is enabled.
  fire(event: string | undefined): FireResult {
    const steps: Step[] = [];
    try {
      const first = this.enabled(event);
      if (first < 0) return { steps, error: event ? `event '${event}' is not enabled in ${this.state}` : undefined };
      steps.push(this.take(first, event === undefined));
      for (let n = 0; n < MAX_AUTO; n++) {
        const next = this.enabled(undefined);
        if (next < 0) return { steps };
        steps.push(this.take(next, true));
      }
      return { steps, error: `stopped after ${MAX_AUTO} automatic transitions` };
    } catch (err) {
      return { steps, error: (err as Error).message };
    }
  }
}

import type { Machine } from "../schema";
import { Sim } from "../sim";
import { h } from "./dom";

export function lifecyclePreview(machine: Machine): HTMLElement {
  const sim = new Sim(machine);
  const stateLabel = (id: string): string => machine.states.find((state) => state.id === id)?.label ?? id;
  const label = (id: string): string => {
    const value = machine.events.find((event) => event.id === id)?.label ?? id;
    return value.charAt(0).toUpperCase() + value.slice(1);
  };
  const current = h("p", { class: "preview-state", role: "status" });
  const description = h("p", { class: "preview-description" });
  const trail = h("ol", { class: "preview-trail", "aria-label": "Recently visited states" });
  const events = h("div", { class: "preview-events" });
  const inspect = h("a", { class: "preview-inspect", href: `#/m/${machine.id}` }, "Open full simulator →");
  const trace = h("p", { class: "preview-trace" });
  let visited = [sim.state];

  const fire = (click: Event, event: string, network?: boolean): void => {
    if (network !== undefined) sim.env.network_game = Number(network);
    const result = sim.fire(event);
    visited = [...visited, ...result.steps.filter((step) => step.from !== step.to).map((step) => step.to)].slice(-4);
    const calls = [...new Set(result.steps.flatMap((step) => step.transition.calls ?? []))];
    trace.replaceChildren(...(result.error ? [result.error] : calls.map((name) => h("code", {}, name))));
    render();
    if (click instanceof MouseEvent && click.detail === 0) (events.querySelector<HTMLButtonElement>("button:enabled") ?? inspect).focus();
  };

  function render(): void {
    current.textContent = stateLabel(sim.state);
    description.textContent = machine.states.find((state) => state.id === sim.state)?.doc ?? "";
    trail.replaceChildren(
      ...visited.slice(0, -1).map((id) => h("li", {}, stateLabel(id))),
    );
    trail.hidden = visited.length === 1;
    const params = new URLSearchParams({ s: sim.state });
    const changes = machine.variables.filter((variable) => sim.env[variable.name] !== variable.init);
    if (changes.length) params.set("v", changes.map(({ name }) => `${name}:${sim.env[name]}`).join(","));
    inspect.setAttribute("href", `#/m/${machine.id}?${params}`);
    events.replaceChildren();
    for (const { id, enabled } of sim.availableEvents()) {
      if (sim.state === "menu" && id === "choose-game" && "network_game" in sim.env) {
        events.append(
          h("button", { class: "btn primary", type: "button", onclick: (ev) => fire(ev, id, false) }, "Start local game"),
          h("button", { class: "btn", type: "button", onclick: (ev) => fire(ev, id, true) }, "Enter network lobby"),
        );
        continue;
      }
      events.append(h("button", { class: enabled && !events.children.length ? "btn primary" : "btn", type: "button", disabled: !enabled, onclick: (ev) => fire(ev, id) }, label(id)));
    }
  }

  const reset = h("button", {
    class: "preview-reset",
    type: "button",
    onclick: () => {
      sim.reset();
      visited = [sim.state];
      trace.replaceChildren();
      render();
    },
  }, "Reset");
  render();
  return h(
    "section",
    { class: "lifecycle-preview", "aria-labelledby": "preview-title" },
    h("div", { class: "preview-head" }, h("h2", { id: "preview-title" }, "Client lifecycle"), reset),
    trail,
    current,
    description,
    events,
    trace,
    h("div", { class: "preview-foot" }, inspect),
  );
}

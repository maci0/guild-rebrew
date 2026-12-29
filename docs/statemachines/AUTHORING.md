# Authoring state machine definitions

One JSON per machine in `data/<slice>/<id>.json` (scope: `src/Develop/`); Markdown, Mermaid, SVGs, coverage, and simulator generate from JSON. Validate: `bun run tools/fsm-atlas/src/cli.ts validate <slice>`. [Example](data/game-rules/card-game-round.json)

**Kinds**: `fsm` (reassigned state var), `sequence` (step counter/modal phases), `dispatcher` (switch/table router), `lifecycle` (create/use/release), `protocol` (two-party exchange), `flags` (independent gating bits). Pure constant switches are `lookup`. Model only what code/native bytes prove. Every state/transition needs `src` ([refs](#references) or `0xVA`) and 1–2 plain game-meaning sentences (don't restate guards/actions); every var/event needs `doc` (meaning/unit/`values`).

**Fields**: `id` (unique kebab-case = filename), `level` (0 process, 1 slice, 2 feature, 3 component, 4 micro), `parent` (top slice: `<slice>-overview`), `subsystem`, `summary`, optional `stateVar`, `sources[]` (`function`, `module`, `va`, `basis`: `source` vs `native` for `SIZE_MISMATCH`/`STUB`/`NEAR_MATCHING`/absent C needing `module`+`va`), `variables[]` (`name`, `role` `input`/`internal`/`output`, `type` `int`/`bool`, `init`, opt `min`/`max`/`values`, `doc`), `events[]` (`id`, `label`, `doc`), `initial`, `states[]` (`id`, `label`, opt `value`, `doc`, `kind` `normal`/`final`/`choice`, `machine`, `entry`), `transitions[]` (`from` `*`=any non-final, `to` `*` only with `from:"*"`, opt `event`/`guard`/`actions`/`calls`/`returns`/`doc`/`src`), `notes[]` (diffs/unverified), `findings[]` (C vs native divergences + ref/VA; drop once fixed per `AGENTS.md`).

## References

`def:lines` (1-based, no spaces: `gm_Open:12`, `gm_Open:12-20,31`, `GOLD.gm_Open:12`, `gm_Prices:3`; unqualified resolves GOLDTL->GOLDDETL->GOLD->GOLDDE->SERVER->SERVERDE; no file paths).

In `tools/fsm-atlas`: `bun run refs` converts `file.c:12`, tracks moved lines (prints changed statements; ambiguous -> `gm_Open:?` in `refs-open.json`), updates renamed symbols once vanished everywhere, updates `refs.json` (never hand-edit). `bun run src/cli.ts where <ref>` translates forms. `bun run check` fails on broken/out-of-range refs and warns on body drift. `validate`/`check`/`build` reject non-code `src` lines or out-of-scope targets (must be in `sources`, linked child machines, their callers, or used tables/macros/types; native VAs unchecked).

## Simulation, coverage, publish, graph, curiosities

- **Sim**: event takes first enabled transition (file order, matching state/event, nonzero guard), runs `actions` -> target `entry`, then eventless transitions (max 64; `choice` = eventless exits only). 32-bit signed C int exprs (`! ~ - * / % + - << >> < <= > >= == != & ^ | && || ?:`, `min`/`max`/`abs`; actions: assign, `++`/`--`); external conditions = `input`/events; `calls` display-only; split >~40 states via `machine`.
- **Coverage**: `coverage/<slice>[.partN].json` rules on every `src/Develop/` function once (`machine`/`part-of` need `machine`; `lookup`/`stateless` need `reason`). `scan` flags unruled likely machines (blocks publish). `native.json` covers sourceless functions (`module`, `va`, `twin`/`library`, `within` — drop obsolete `within`). `reviewed.json` lists peer-verified machines (drop id on substantive edits).
- **Publish**: after game-logic C edits, update `data/` & `coverage/`, run `bun install --frozen-lockfile && bun run refs && bun run check && bun run build` ([Bun](https://bun.sh/)) in `tools/fsm-atlas` (`python3 -m http.server -d dist` previews), commit defs + outputs (`main` push deploys when valid).
- **Graph**: auto-includes `src/Develop/` bodies (1/distinct across 6 targets), `models` and `code call` edges (double-click opens source; `nodes=machines` hides functions).
- **Curiosities**: `curiosities.json` -> `curiosities.md` + site. Verify `native` or `EXACT`/`RELOC` C; prove exploit steps (`title`, `category` `exploit`/`bug`/`dead`/`odd`, `machine`/`machines[]`, `text` 1–3 sentences effect->cause, `evidence` refs/`MODULE 0xVA`, `basis` `native`/`source`/`observed`).

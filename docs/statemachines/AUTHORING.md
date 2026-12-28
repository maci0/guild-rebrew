# Authoring state machine definitions

One JSON file per machine under `data/<slice>/<id>.json` (scope: game code under `src/Develop/`). Markdown pages, Mermaid charts, SVGs, coverage map, and simulator site are all generated from JSON. Validate: `bun run tools/fsm-atlas/src/cli.ts validate <slice>`. [Worked example](data/game-rules/card-game-round.json)

## What counts as a machine

| `kind` | Evidence |
| --- | --- |
| `fsm` | Field/global/static compared and reassigned across calls |
| `sequence` | Step counter or modal loop walking fixed phases |
| `dispatcher` | Switch or table routing command/message/opcode to handlers |
| `lifecycle` | Create, use, and release of object/connection/resource |
| `protocol` | Client-server or two-party exchange |
| `flags` | Independent bits/toggles gating behavior |

Model only what code/native bytes show. Every state/transition needs a `src` [reference](#references) (or `0xVA` for native). Pure value switches returning constants are `lookup`, not machines.

- Every variable/event needs `doc` (game meaning, unit, notable values; use `values` for enums/flags).
- Every state/transition needs `doc` (1-2 plain sentences on game meaning: who acts, what player sees, why branch exists; do not restate guards/actions).

## Fields

| Field | Rule |
| --- | --- |
| `id` | Globally unique kebab-case, matches filename |
| `level` | 0 process, 1 slice overview, 2 feature, 3 component, 4 micro (single flag/counter/toggle) |
| `parent` | Enclosing machine id (top slice machines use `<slice>-overview`) |
| `subsystem` | Slice directory name |
| `summary` | What machine controls and when it advances |
| `stateVar` | C expression holding state, if any |
| `sources[]` | `function`, `module`, `va`, `basis` (`source` when C body is evidence; `native` when read from disassembly due to `SIZE_MISMATCH`/`STUB`/`NEAR_MATCHING`/absent C--requires `module`+`va`). Build resolves file from function row. |
| `variables[]` | `name`, `role` (`input`/`internal`/`output`), `type` (`int`/`bool`), `init`, optional `min`/`max`/`values`, `doc` |
| `events[]` | `id`, `label`, `doc` (simulator stimuli) |
| `initial` | Start state id |
| `states[]` | `id`, `label`, optional `value` (native constant), `doc`, `kind` (`normal`/`final`/`choice`), `machine` (child id), `entry` (actions) |
| `transitions[]` | `from` (`*` = any non-final), `to` (`*` only with `from: "*"`, keeps state), optional `event`, `guard`, `actions`, `calls`, `returns`, `doc`, `src` |
| `notes[]` | Edition differences, open questions, unverified parts |
| `findings[]` | C vs native behavioral divergences with ref + VA; remove once C is fixed (`AGENTS.md` Behaviour fixes) |

## References

Names a definition and 1-based line offsets from its first line (`gm_Open:12`, `gm_Open:12-20,31`, `GOLD.gm_Open:12`, `gm_Prices:3`; no spaces). Unqualified names resolve in target order: GOLDTL, GOLDDETL, GOLD, GOLDDE, SERVER, SERVERDE. File paths are excluded so moves/merges leave atlas data unchanged.

Run `bun run refs` (in `tools/fsm-atlas`) to sync references with working-tree C:
- Converts editor-style `file.c:12` in new text to definition references.
- Tracks moved lines across edited bodies and prints lines whose statements changed (review them); ambiguous lines become `gm_Open:?` in `refs-open.json` with prior text for manual fixing.
- Updates renamed functions/variables once the old name disappears from all targets.
- Updates `refs.json` (addresses + line hashes; commit with definitions, never hand-edit).

`bun run src/cli.ts where gm_Open:12` (or `where file.c:12`) translates between forms. `bun run check` fails on broken/out-of-range refs and warns when cited bodies drift from `refs.json`.

`validate`, `check` and `build` also reject a transition `src` whose line holds
no code that a program compiles, or that lies outside the machine's code: the
functions in its `sources`, those of machines its states link to, functions that
call one of these, and tables, macros and types its own functions use. Read the
cited C, then correct the line, or add the function to `sources` when the
machine relies on it. A native address is not checked.

## Simulation semantics

Firing an event takes the first enabled transition (file order, matching state/event, nonzero guard), executes transition `actions` then target `entry` actions, then follows enabled eventless transitions (max 64; `choice` states have only eventless exits).

Guards/actions use 32-bit signed C integer expressions over declared variables (`! ~ - * / % + - << >> < <= > >= == != & ^ | && || ?:`, parens, `min`/`max`/`abs`; actions: assignments, `++`/`--`). Model external conditions (RNG, queries, player choices) as `input` vars or events. `calls` are displayed only. Split machines over ~40 states via child `machine` links.

## Coverage ledger

`coverage/<slice>.json` (`<slice>.partN.json`) rules on every `src/Develop/` function (and optionally data tables) exactly once via `{"functions": [...], "verdict", "machine", "reason"}`:
- `machine` (requires `machine`): primary source
- `part-of` (requires `machine`): guards/actions/helpers
- `lookup` (requires `reason`): pure value mapping
- `stateless` (requires `reason`): no persistent state or dispatch

`bun run tools/fsm-atlas/src/cli.ts scan` lists likely state-machine functions (`switch`, state-like writes, step-like names); publish fails if any lack a ruling. `native.json` rules on sourceless shipped functions (`module`, `va`, plus `twin`/`library`, and `within` for multi-function entries--remove obsolete `within` once C lands). `reviewed.json` lists peer-verified machines; remove an id on substantive edits.

## Edit and publish

After a C edit that changes game logic, update `data/` and, for new C functions, `coverage/`. Then with [Bun](https://bun.sh/):

```sh
cd tools/fsm-atlas
bun install --frozen-lockfile
bun run refs     # after C edits: follow moved lines
bun run check    # validate definitions and list functions without a ruling
bun run build    # regenerate Markdown, SVGs, coverage and dist/
python3 -m http.server -d dist
```

Commit the definitions with the regenerated files. A push to `main` publishes the site; the workflow leaves the live site unchanged when a definition is invalid or a likely state machine lacks a ruling.

## Functions in the graph

The Knowledge graph automatically includes `src/Develop/` C bodies (one per distinct body across all 6 targets), `models` edges from machines to `sources`, and `code call` edges (direct/handler/table). Double-click opens source; `nodes=machines` hides function nodes.

## Curiosities

`curiosities.json` generates `curiosities.md` and the site page. Verify cited code (`native` or C at `EXACT`/`RELOC`) before adding; describe exploit steps only as far as code proves. `bun run check` validates fields, categories, bases, and machine ids:

| Field | Rule |
| --- | --- |
| `title` | Unique, short, plain |
| `category` | `exploit` / `bug` / `dead` / `odd` |
| `machine` | Simulator machine id (optional `machines[]`) |
| `text` | 1-3 sentences: game effect, then code cause |
| `evidence` | [References](#references) or `MODULE 0xVA` |
| `basis` | `native` / `source` (`EXACT`/`RELOC`) / `observed` |

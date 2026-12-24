# Authoring state machine definitions

Each game state machine is one JSON file, `data/<slice>/<id>.json`. The
Markdown pages, Mermaid charts, SVGs, coverage map and simulator site are all
generated from these files. Scope is the game's own code under `src/Develop/`.

Validate with `bun run tools/fsm-atlas/src/cli.ts validate <slice>`.
[Worked example](data/game-rules/card-game-round.json)

## What counts as a machine

| `kind` | Evidence in the code |
| --- | --- |
| `fsm` | A field, global or static is compared and reassigned across calls |
| `sequence` | A step counter or a modal loop walks fixed phases |
| `dispatcher` | A switch or table routes a command, message or opcode to handlers |
| `lifecycle` | Create, use and release of an object, connection or resource |
| `protocol` | An exchange between client and server or between two parties |
| `flags` | Independent bits or toggles that gate behavior |

Model only what the code or the native bytes show. Every state and transition
needs a `src` reference (`file.c:line`, or `0xVA` for native evidence).
A pure value mapping (a switch that only returns a constant per case) is a
`lookup`, not a machine.

Every variable and event needs a `doc` as well: what the input, internal value
or output stands for in the game, its unit, and what its notable values mean
(use `values` for enumerations and flag words).

Every state and every transition also needs a `doc`: one or two plain sentences
on what it means in the game (who does what, what the player sees, why the
branch exists). The guard, actions, constants and addresses say how; `doc`
says what. Do not restate the expression in words.

## Fields

| Field | Rule |
| --- | --- |
| `id` | kebab-case, globally unique, equals the file name |
| `level` | 0 process, 1 slice overview, 2 feature, 3 component of a feature, 4 micro (one flag, counter or toggle) |
| `parent` | id of the enclosing machine; top machines of a slice use `<slice>-overview` |
| `subsystem` | the slice directory name |
| `summary` | what the machine controls and when it advances |
| `stateVar` | C expression holding the state, if one exists |
| `sources[]` | `function`, `file`, `module`, `va`, `basis` (`source` or `native`) |
| `variables[]` | `name`, `role` (`input`, `internal`, `output`), `type` (`int`, `bool`), `init`, optional `min`, `max`, `values` (value to label), `doc` |
| `events[]` | `id`, `label`, `doc`; the stimuli a user can fire in the simulator |
| `initial` | id of the start state |
| `states[]` | `id`, `label`, optional `value` (native constant), `doc`, `kind` (`normal`, `final`, `choice`), `machine` (id of a child machine that details this state), `entry` (actions) |
| `transitions[]` | `from` (`*` = any non-final state), `to` (`*` only together with `from` `*`: the event is handled and the state stays), optional `event`, `guard`, `actions`, `calls`, `returns`, `doc`, `src` |
| `notes[]` | edition differences, open questions, unverified parts |
| `findings[]` | places where native code behaves differently from the recovered C body, with file, line and address; remove one once the C is fixed (see "Behaviour fixes" in `AGENTS.md`) |

`basis` is `source` when the function's C body is the evidence, `native` when
the transition was read from disassembly because the C body is absent or
incomplete (status `SIZE_MISMATCH`, `STUB`, `NEAR_MATCHING` or empty). Native
sources need `module` and `va`.

## Simulation semantics

The simulator holds one current state and the variable values. Firing an event
takes the first transition in file order that leaves the current state with
that event and whose guard is nonzero. It runs the transition's `actions`, then
the target's `entry` actions, then follows transitions without an `event`
while one is enabled (at most 64). A `choice` state has only eventless exits.

Guards and actions use C integer expressions over declared variables:
literals (decimal, hex), `! ~ - * / % + - << >> < <= > >= == != & ^ | && || ?:`,
parentheses, and `min(a,b)`, `max(a,b)`, `abs(a)`. An action is
`name = expr`, a compound assignment, `name++` or `name--`. Arithmetic is
32-bit signed. Model an external condition (a random roll, a query result, a
player choice) as an `input` variable or as separate events. `calls` lists the
game functions a transition invokes; they are displayed, not executed.

Keep a machine under about 40 states. Split a larger one into a parent whose
states link to children through `machine`.

## Coverage ledger

`coverage/<slice>.json` (or `<slice>.partN.json`) holds exactly one row per
C file under `src/Develop/`: `{"file", "verdict", "machine", "reason"}`.

| `verdict` | Meaning | Required |
| --- | --- | --- |
| `machine` | the file is a primary source of that machine | `machine` |
| `part-of` | the file contributes guards, actions or helpers to it | `machine` |
| `lookup` | the control flow is a pure mapping | `reason` |
| `stateless` | no state persists between calls and nothing is dispatched | `reason` |

`bun run tools/fsm-atlas/src/cli.ts scan` lists the likely state machine files:
those with a `switch`, a write to a state-like identifier, or a step-like
function name. The publish workflow fails while one of them has no row; other
files without a row only lower the percentage.

C edits move lines. `bun run refs` (in `tools/fsm-atlas`) shifts every
`file.c:line` reference from the commit in `refs-rev.txt` to `HEAD`, gives
renamed files their new path, and lists references whose line was edited; check
those by hand. A deleted file passes its ledger row and sources to the file that
holds its functions now. When both have a row, the stronger ruling stays, and a
dropped row of another machine is listed.

`native.json` rules on functions of the shipped programs that have no source
file, keyed by `module` and `va`. It also accepts `twin` (the same function in
another edition, with its address) and `library`. When one inventory entry holds
several functions, each extra one has its own row with `within` set to the
address of the entry. Once that entry gets a C body, `bun run check` warns that
the `within` row is obsolete; remove it.

`reviewed.json` lists the machines a second reader has compared with the code,
transition by transition, after correcting what was wrong. Remove an id when
its machine changes in substance.

## Curiosities

`curiosities.json` lists funny, strange, dead or broken things in the game code,
and logic bugs a player can use. It generates `curiosities.md` and the
Curiosities page of the site. Each entry has:

| Field | Rule |
| --- | --- |
| `title` | short and plain, unique |
| `category` | `exploit` (a player can use it for an advantage), `bug` (logic error with a visible effect), `dead` (code or content the shipped game never reaches) or `odd` (strange or funny design) |
| `machine` | id of the machine to open in the simulator; optional `machines` lists more |
| `text` | one to three sentences: what happens in the game, then why in the code |
| `evidence` | list of references a reader can check: `file.c:line`, `MODULE 0xVA` |
| `basis` | `native` (read in the shipped program), `source` (C with status EXACT or RELOC), `observed` (seen in a running or replayed game) |

Open the cited code before adding an entry: native code, or a C body whose
status is EXACT or RELOC. For an exploit, describe the player's steps only as
far as the code shows them. `bun run check` fails on a missing field, an
unknown category or basis, or a machine id that does not exist.

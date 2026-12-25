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
needs a `src` [reference](#references), or `0xVA` for native evidence.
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
| `sources[]` | `function`, `module`, `va`, `basis` (`source` or `native`); the build takes the file from the function's row |
| `variables[]` | `name`, `role` (`input`, `internal`, `output`), `type` (`int`, `bool`), `init`, optional `min`, `max`, `values` (value to label), `doc` |
| `events[]` | `id`, `label`, `doc`; the stimuli a user can fire in the simulator |
| `initial` | id of the start state |
| `states[]` | `id`, `label`, optional `value` (native constant), `doc`, `kind` (`normal`, `final`, `choice`), `machine` (id of a child machine that details this state), `entry` (actions) |
| `transitions[]` | `from` (`*` = any non-final state), `to` (`*` only together with `from` `*`: the event is handled and the state stays), optional `event`, `guard`, `actions`, `calls`, `returns`, `doc`, `src` |
| `notes[]` | edition differences, open questions, unverified parts |
| `findings[]` | places where native code behaves differently from the recovered C body, with reference and address; remove one once the C is fixed (see "Behaviour fixes" in `AGENTS.md`) |

`basis` is `source` when the function's C body is the evidence, `native` when
the transition was read from disassembly because the C body is absent or
incomplete (status `SIZE_MISMATCH`, `STUB`, `NEAR_MATCHING` or empty). Native
sources need `module` and `va`.

## References

A reference names a definition and counts lines from its first line, which is
line 1:

| Form | Meaning |
| --- | --- |
| `gm_Open:12` | line 12 of the function `gm_Open` |
| `gm_Open:12-20,31` | a range and a line; no spaces |
| `GOLD.gm_Open:12` | the body of one program, when `gm_Open` alone means another one |
| `gm_Prices:3` | a table, macro or type |

A plain name means the body of the first program that has one: GOLDTL, GOLDDETL,
GOLD, GOLDDE, SERVER, SERVERDE. The file is never part of a reference, so moving
functions between files, merging files into a unit or moving a table to a header
changes no atlas data.

`bun run refs` (in `tools/fsm-atlas`) brings the references up to the sources in
the working tree:

- It turns `file.c:12`, as an editor shows it, into a reference to the
  definition there. Write that form in new text and run the command.
- Where a cited body changed, each line follows its statement. The command
  prints lines whose statement was edited; read those.
- A line without one clear place becomes `gm_Open:?` and is listed in
  `refs-open.json` with its old text. Write the right line in its place.
- A function or variable that has a new name at its old address gets that name
  in all definitions, once the old name is gone from every program.
- `refs.json` keeps the address of every name the definitions use, and of a
  cited body a hash of each line and the cited lines. Commit it with the
  definitions; do not edit it.

`bun run src/cli.ts where gm_Open:12` prints the file, line and text of a
reference, and `where file.c:12` the reference of a line.
`bun run check` fails on a reference that names no definition or a line past its
end, and warns while cited bodies differ from `refs.json`.

`validate`, `check` and `build` also reject a transition `src` whose line holds
no code that a program compiles, or that lies outside the machine's code: the
functions in its `sources`, those of machines its states link to, functions that
call one of these, and tables, macros and types its own functions use. Read the
cited C, then correct the line, or add the function to `sources` when the
machine relies on it. A native address is not checked.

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

`coverage/<slice>.json` (or `<slice>.partN.json`) rules on every function of the
C files under `src/Develop/`. A row is
`{"functions": [...], "verdict", "machine", "reason"}`; each function is in
exactly one row. A row can also name data tables.

| `verdict` | Meaning | Required |
| --- | --- | --- |
| `machine` | the functions are a primary source of that machine | `machine` |
| `part-of` | the functions contribute guards, actions or helpers to it | `machine` |
| `lookup` | the control flow is a pure mapping | `reason` |
| `stateless` | no state persists between calls and nothing is dispatched | `reason` |

`bun run tools/fsm-atlas/src/cli.ts scan` lists the likely state machine
functions: those with a `switch`, a write to a state-like identifier, or a
step-like name. The publish workflow fails while one of them has no row; other
functions without a row only lower the percentage.

`native.json` rules on functions of the shipped programs that have no source
file, keyed by `module` and `va`. It also accepts `twin` (the same function in
another edition, with its address) and `library`. When one inventory entry holds
several functions, each extra one has its own row with `within` set to the
address of the entry. Once that entry gets a C body, `bun run check` warns that
the `within` row is obsolete; remove it.

`reviewed.json` lists the machines a second reader has compared with the code,
transition by transition, after correcting what was wrong. Remove an id when
its machine changes in substance.

## Functions in the graph

The Knowledge graph also shows the C functions under `src/Develop/` as small
dots, one for each body that a program has of its own. The build reads them
from the sources; nothing is entered by hand. A `models` edge joins a machine
to each function its `sources` name. A `code call` edge means a function names
another in its body, directly, as a handler or through a table. The graph
joins the code of all six targets, and the inspector lists the targets that
compile a function. Double-click a function to open its source. **Machines
only** (`nodes=machines` in the address) hides this layer.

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
| `evidence` | list of [references](#references) a reader can check, or `MODULE 0xVA` |
| `basis` | `native` (read in the shipped program), `source` (C with status EXACT or RELOC), `observed` (seen in a running or replayed game) |

Open the cited code before adding an entry: native code, or a C body whose
status is EXACT or RELOC. For an exploit, describe the player's steps only as
far as the code shows them. `bun run check` fails on a missing field, an
unknown category or basis, or a machine id that does not exist.

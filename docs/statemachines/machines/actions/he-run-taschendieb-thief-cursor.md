# Taschendieb thief cursor

Generated from [`data/actions/he-run-taschendieb-thief-cursor.json`](../../data/actions/he-run-taschendieb-thief-cursor.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Taschendieb (pickpocket) round](he-run-taschendieb.md)

Byte +0xd2 of the Taschendieb action selects which of the six actor ids acts on a call. The scan starts at the cursor, skips ids that do not resolve and stops at the first live thief. Reaching 6 without a thief resets the cursor to 0 and ends the call. Kind 0x61 is HE_TASCHENDIEB (pickpocket) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-taschendieb-thief-cursor)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 5 | `((HE_ACTION_RECORD*) event)->f_d0.u8[2]` |

Reviewed: a second reader compared every transition with the code.

![Taschendieb thief cursor](../../svg/actions/he-run-taschendieb-thief-cursor.svg)

```mermaid
stateDiagram-v2
    state "Scanning" as s0
    state "Thief chosen" as s1
    state "No thief, cursor reset" as s2
    [*] --> s0
    s0 --> s2: probe [cursor ≥ 6]
    s0 --> s1: probe [slot_live]
    s0 --> s0: probe
    s1 --> s0: next-call
    s2 --> s0: next-call
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Scanning |  | initial | Loop at he_RunTaschendieb:33-45. |  |
| Thief chosen |  | normal | Cursor already points behind the chosen thief, modulo 6. |  |
| No thief, cursor reset |  | normal | The call returned at he_RunTaschendieb:37. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Scanning | probe | `cursor >= 6` | No thief, cursor reset | All six places were looked at without finding a living thief: start again from the first place next time, nobody acts now. | `cursor = 0`<br>`picked = -1` |  | `he_RunTaschendieb:36` |
| 1 | Scanning | probe | `slot_live` | Thief chosen | A living thief sits at this place: it is this call's actor, and the next call starts with the place after it. | `picked = cursor`<br>`cursor = (cursor + 1) % 6` |  | `he_RunTaschendieb:49` |
| 2 | Scanning | probe |  | Scanning | This place is empty or the thief is gone: look at the next place. | `cursor++` |  | `he_RunTaschendieb:44` |
| 3 | Thief chosen | next-call |  | Scanning | Six minutes later the next call picks the next thief. |  |  | `he_RunTaschendieb:33` |
| 4 | No thief, cursor reset | next-call |  | Scanning | The next call scans again from the first place. |  |  | `he_RunTaschendieb:33` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `probe` | probe actor id at cursor | One iteration of the while loop. |
| `next-call` | next he_RunTaschendieb() | The next call starts a new scan. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cursor` | internal | int | 0 | 0..6 | f_d0.u8[2], byte +0xd2. |
| `slot_live` | input | bool | 1 |  | gm_LookupEntityRecordById of the actor id at the cursor finds an entity. |
| `picked` | output | int | -1 | -1..5 | Index of the thief chosen for this call, -1 for none. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunTaschendieb` | C source | RELOC | GOLDTL `0x00552a60` | [`he_RunTaschendieb.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunTaschendieb.c) |

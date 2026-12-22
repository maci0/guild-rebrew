# Chronicle law change

Generated from [`data/events/history-law-command.json`](../../data/events/history-law-command.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md) / [Town chronicle reader](history-text-reader.md) / [Chronicle command line](history-command-dispatch.md)

The commands GESETZ and GESETZ_REL change one of two town laws: RECHTSPRECHUNG_HAERTE (severity of justice, law 0) or AEMTEREINKOMMEN (income of offices, law 0xf). GESETZ sets a value; GESETZ_REL was meant to add to or subtract from the current one.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/history-law-command)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 3 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Chronicle law change](../../svg/events/history-law-command.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Read the argument" as s0
    state "Law unchanged" as s1
    state "Law changed" as s2
    [*] --> s0
    s0 --> s1: [relative]
    s0 --> s1: [!syntax_ok || !law_known]
    s0 --> s1: [strict && (n ＜ lo || n ＞ hi)]
    s0 --> s2
    s1 --> [*]
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Read the argument |  | initial, choice | The law name and the number are read from the command word. |  |
| Law unchanged |  | final | The command has no effect. The chronicle goes on without an error. |  |
| Law changed |  | final | The new value is in force for the town. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Read the argument | automatic | `relative` | Law unchanged | GESETZ_REL never works in the shipped game. After PLUS or MINUS the handler skips the length of a law name instead of the length of the sign word, does not find the underscore there and gives up. | returns `0` |  | `hst_HandleGesetzRel.c:58` |
| 1 | Read the argument | automatic | `!syntax_ok \|\| !law_known` | Law unchanged | The command word is written wrongly or the law does not exist. | returns `0` | `gm_GetLawEntry` | `hst_HandleGesetz.c:59` |
| 2 | Read the argument | automatic | `strict && (n < lo \|\| n > hi)` | Law unchanged | The law does not accept values outside its range. | returns `0` |  | `hst_HandleGesetz.c:62` |
| 3 | Read the argument | automatic |  | Law changed | The town gets the new law value, adjusted to the allowed range if needed. | `law = max(min(hi, n), lo)`<br>returns `1` | `gm_SetLawValue` | `hst_HandleGesetz.c:67` |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `relative` | input | bool | 0 |  | The command is GESETZ_REL, a change relative to the law in force. |
| `syntax_ok` | input | bool | 1 |  | The argument starts with a dash and has the expected words and underscores. |
| `law_known` | input | bool | 1 |  | The law exists in this game (gm_GetLawEntry). |
| `strict` | input | bool | 0 |  | The law refuses values outside its range instead of adjusting them. |
| `n` | input | int | 5 | -100..100 | Value for the law written in the chronicle command. |
| `lo` | input | int | 0 | -100..100 | Smallest value the game allows for this law. |
| `hi` | input | int | 10 | -100..100 | Largest value the game allows for this law. |
| `law` | output | int | 0 | -100..100 | Value of the law that is in force after the command. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `hst_HandleGesetz` | C source | RELOC | GOLDTL `0x004b0b30` | [`hst_HandleGesetz.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleGesetz.c) |
| `hst_HandleGesetzRel` | C source | RELOC | GOLDTL `0x004b0c90` | [`hst_HandleGesetzRel.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleGesetzRel.c) |

## Notes

- The GESETZ_REL defect is in the original program, not in the reconstruction: native 0x004b0d8c to 0x004b0d9f computes the name table address (index * 32) before the strlen. For MINUS it skips 21 characters, for PLUS 15; both positions lie inside the two possible law names.
- GESETZ_REL is also hidden by the prefix match of GESETZ in the command table (see history-command-dispatch).

# Relation matrix update (command 0x1b)

Generated from [`data/commands/cm-relation-matrix-update.json`](../../data/commands/cm-relation-matrix-update.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Command 0x1b changes sympathy values between characters. The kind field at +0x1c selects one of five operations on the two 0x300 by 0x300 byte matrices: a global decay pass, a scale of one column, or three ways to add a delta to one cell.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-relation-matrix-update)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 10 | 17 |  |

Reviewed: a second reader compared every transition with the code.

![Relation matrix update (command 0x1b)](../../svg/commands/cm-relation-matrix-update.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "4 Decay all pairs" as s1
    state "Find target slot" as s2
    state "3 Scale target column of the second matrix" as s3
    state "Find source slot" as s4
    state "2 Add delta, clear second matrix cell" as s5
    state "1 Add delta to both matrices" as s6
    state "0 Add delta to first matrix" as s7
    state "Other kind∶ no change" as s8
    state "Unknown or dead slot, returns 1" as s9
    [*] --> s0
    s0 --> s1: exec [kind == 4]
    s0 --> s2: exec
    s2 --> s9: [!target_ok]
    s2 --> s3: [kind == 3]
    s2 --> s4
    s4 --> s9: [!source_ok]
    s4 --> s5: [kind == 2]
    s4 --> s6: [kind == 1]
    s4 --> s7: [kind == 0]
    s4 --> s8
    s1 --> s0: return
    s3 --> s0: return
    s5 --> s0: return
    s6 --> s0: return
    s7 --> s0: return
    s8 --> s0: return
    s9 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No relation command is being handled. |  |
| 4 Decay all pairs | `4` | normal | Time passes: strong likes and dislikes between all characters fade toward the middle. Higher modes fade faster. For every pair of distinct live slots: value above hi gets step_down, value below lo gets step_up, result clamped to -0x7f..0x7f. |  |
| Find target slot |  | choice | Finds the character whose standing is to change. |  |
| 3 Scale target column of the second matrix | `3` | normal | Everybody's remembered change of opinion about one character is scaled, for example reduced after some time. Every row whose entity id differs from the target's field +0x210 is multiplied by the float at +0x20. |  |
| Find source slot |  | choice | Finds the character whose opinion is to change. |  |
| 2 Add delta, clear second matrix cell | `2` | normal | One character's opinion of another changes and the remembered recent change is wiped. |  |
| 1 Add delta to both matrices | `1` | normal | One character's opinion of another changes and the new opinion is also added to the second matrix. First matrix: add the delta and clamp. Second matrix: add the new clamped opinion value, halved when the delta is not negative, and clamp. |  |
| 0 Add delta to first matrix | `0` | normal | One character's opinion of another changes by the given amount, within -127..127. |  |
| Other kind: no change |  | normal | An unknown kind. Accepted without effect. |  |
| Unknown or dead slot, returns 1 |  | normal | One of the two characters does not exist or is dead. Nothing changes. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec | `kind == 4` | 4 Decay all pairs | The periodic fading of all relations. The four numbers say above which value sympathy shrinks, below which value antipathy shrinks, and by how much. Thresholds as in the server body, command.c:5320-5387. Both ids at +0x10 and +0x14 are first rewritten by cm_ResolveSpecialEntityId. | `hi = mode >= 4 ? 0x28 : mode == 3 ? 0x37 : mode == 2 ? 0x46 : mode == 1 ? 0x55 : 0x64`<br>`lo = mode >= 4 ? -115 : mode == 3 ? -105 : mode == 2 ? -95 : mode == 1 ? -85 : -75`<br>`step_down = mode >= 4 ? -20 : mode == 3 ? -16 : mode == 2 ? -12 : mode == 1 ? -8 : -5`<br>`step_up = mode >= 4 ? 3 : mode == 3 ? 5 : mode == 2 ? 7 : mode == 1 ? 9 : 11`<br>`ret = 0` | `cm_ResolveSpecialEntityId` | `0x004c8e0a` |
| 1 | Idle | exec |  | Find target slot | A command about specific characters arrives. Both ids at +0x10 and +0x14 were first rewritten by cm_ResolveSpecialEntityId. |  | `cm_ResolveSpecialEntityId` | `0x004c8f72` |
| 2 | Find target slot | automatic | `!target_ok` | Unknown or dead slot, returns 1 | The target character is gone. | `ret = 1` |  | `0x004c8f89` |
| 3 | Find target slot | automatic | `kind == 3` | 3 Scale target column of the second matrix | The command concerns everybody's view of the target. | `ret = 0` |  | `0x004c8fb5` |
| 4 | Find target slot | automatic |  | Find source slot | The command concerns one pair of characters. |  |  | `0x004c900b` |
| 5 | Find source slot | automatic | `!source_ok` | Unknown or dead slot, returns 1 | The source character is gone. | `ret = 1` |  | `0x004c8f89` |
| 6 | Find source slot | automatic | `kind == 2` | 2 Add delta, clear second matrix cell | Kind 2: change and forget the remembered delta. | `ret = 0` |  | `0x004c9053` |
| 7 | Find source slot | automatic | `kind == 1` | 1 Add delta to both matrices | Kind 1: change and remember. | `ret = 0` |  | `0x004c909d` |
| 8 | Find source slot | automatic | `kind == 0` | 0 Add delta to first matrix | Kind 0: one character's opinion of another simply changes by the given amount. | `ret = 0` |  | `0x004c9113` |
| 9 | Find source slot | automatic |  | Other kind: no change | The kind is none of the known ones, so no opinion changes. | `ret = 0` |  | `0x004c9115` |
| 10 | 4 Decay all pairs | return |  | Idle | The handler sets the done byte the second argument points to (when it is not null) and returns, and the queue walker goes on to the next queued command. | `done = 1` |  | `0x004c913d` |
| 11 | 3 Scale target column of the second matrix | return |  | Idle | The handler sets the done byte the second argument points to (when it is not null) and returns, and the queue walker goes on to the next queued command. | `done = 1` |  | `0x004c913d` |
| 12 | 2 Add delta, clear second matrix cell | return |  | Idle | The handler sets the done byte the second argument points to (when it is not null) and returns, and the queue walker goes on to the next queued command. | `done = 1` |  | `0x004c913d` |
| 13 | 1 Add delta to both matrices | return |  | Idle | The handler sets the done byte the second argument points to (when it is not null) and returns, and the queue walker goes on to the next queued command. | `done = 1` |  | `0x004c913d` |
| 14 | 0 Add delta to first matrix | return |  | Idle | The handler sets the done byte the second argument points to (when it is not null) and returns, and the queue walker goes on to the next queued command. | `done = 1` |  | `0x004c913d` |
| 15 | Other kind: no change | return |  | Idle | The handler sets the done byte the second argument points to (when it is not null) and returns, and the queue walker goes on to the next queued command. | `done = 1` |  | `0x004c913d` |
| 16 | Unknown or dead slot, returns 1 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `0x004c8f89` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec` | handler called | The command reaches the front of the execute queue and its handler is called. |
| `return` | handler returns | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 0 | 0..8 | Dword at +0x1c. |
| `mode` | input | int | 0 | 0..8 | Dword at +0x24, the decay strength for kind 4. |
| `target_ok` | input | bool | 1 |  | The target id at +0x14 is a live entity slot. |
| `source_ok` | input | bool | 1 |  | The source id at +0x10 is a live entity slot. |
| `hi` | output | int | 0 |  | Kind 4: values above this decay. |
| `lo` | output | int | 0 |  | Kind 4: values below this recover. |
| `step_down` | output | int | 0 |  | Kind 4: added to values above hi. |
| `step_up` | output | int | 0 |  | Kind 4: added to values below lo. |
| `ret` | output | int | 0 |  | Return value. |
| `done` | output | bool | 0 |  | Byte the second argument points to. The common exit sets it to 1 when the pointer is not null; the reject exit leaves it alone. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExUpdateRelationMatrix` | native disassembly | NEAR_MATCHING | GOLDTL `0x004c8de0` | [`cm_ExUpdateRelationMatrix.c`](../../../../src/Develop/DieGildeAddOn/command/cm_ExUpdateRelationMatrix.c) |
| `cm_ExCopyEntityData` | C source | EXACT | SERVER `0x1000ec00` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- The client function is NEAR_MATCHING in GOLDTL and SIZE_MISMATCH in GOLDDETL. The kind tests, the two slot lookups, the reject path and the common exit were read from the GOLDTL binary at the cited addresses.
- The decay constants were decoded from the GOLDTL client bytes (0x004c8e16 to 0x004c8ee3) and agree with the server twin cm_ExCopyEntityData (EXACT in SERVER) and the client C body: mode 0 100, -75, -5, +11; mode 1 85, -85, -8, +9; mode 2 70, -95, -12, +7; mode 3 55, -105, -16, +5; mode 4 or more 40, -115, -20, +3 (the mode is compared unsigned, so a negative mode also takes this set) (upper threshold, lower threshold, change above, change below). The result is clamped to -127..127 (0x004c8f2c to 0x004c8f67).
- The server function name cm_ExCopyEntityData is inherited. Its body is this relation update.
- Matrix names in the client C are gm_EntityRelationMatrix and gm_RelationDeltaMatrix. Rows are source slots, columns are target slots.

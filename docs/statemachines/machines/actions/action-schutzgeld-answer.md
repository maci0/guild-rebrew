# Schutzgeld answer field (f_b8)

Generated from [`data/actions/action-schutzgeld-answer.json`](../../data/actions/action-schutzgeld-answer.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Schutzgeld (protection money) action](action-schutzgeld.md)

The answer to a protection money demand, kept in f_b8 of the Schutzgeld action record. State 2 of the action writes it for computer owners, the owner's dialog action writes it for human owners, and state 3 and 4 read it. Kind 0x62 is HE_SCHUTZGELD (protection money) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-schutzgeld-answer)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 5 | 8 | `((HE_ACTION_RECORD*) self)->f_b8` |

Reviewed: a second reader compared every transition with the code.

![Schutzgeld answer field (f_b8)](../../svg/actions/action-schutzgeld-answer.svg)

```mermaid
stateDiagram-v2
    state "Not initialised" as s0
    state "-1 Unset" as s1
    state "0 Refused" as s2
    state "1 Pays" as s3
    state "2 No answer / already protected" as s4
    [*] --> s0
    s0 --> s1: init
    s1 --> s4: demand-npc [already_protected]
    s1 --> s3: demand-npc [npc_gives_in]
    s1 --> s3: demand-npc [coin == 1]
    s1 --> s2: demand-npc
    s1 --> s4: demand-player
    s4 --> s3: dialog-pay
    s4 --> s2: dialog-refuse
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not initialised |  | initial | The Schutzgeld record exists but its start handler has not run, so the field holds no meaningful value. |  |
| -1 Unset | `-1` | normal | No answer yet: the collector is still on his way to the building. |  |
| 0 Refused | `0` | normal | State 3 posts text 0x1a8e. |  |
| 1 Pays | `1` | normal | State 3 transfers the money, state 4 posts text 0x1a90. |  |
| 2 No answer / already protected | `2` | normal | State 3 posts text 0x1a8f. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not initialised | init |  | -1 Unset | The start handler marks the demand as unanswered before the collector sets out. Only the driving peer does this (record flag 4 clear); a follower copy gets the field through the SetHE payload. |  |  | `he_InitSchutzgeld.c:14` |
| 1 | -1 Unset | demand-npc | `already_protected` | 2 No answer / already protected | A computer owner whose building already pays protection is not charged again; the demand counts as no deal. |  |  | `0x005536d3` |
| 2 | -1 Unset | demand-npc | `npc_gives_in` | 1 Pays | A computer owner gives in and will pay, because of his slot class or a successful chance roll. |  |  | `0x00553731` |
| 3 | -1 Unset | demand-npc | `coin == 1` | 1 Pays | A computer owner who did not give in outright still pays when the coin flip comes up 1. |  |  | `0x00553729` |
| 4 | -1 Unset | demand-npc |  | 0 Refused | The coin flip comes up 0 and the computer owner refuses to pay. |  |  | `0x00553729` |
| 5 | -1 Unset | demand-player |  | 2 No answer / already protected | Default while the dialog is open. |  |  | `0x005537f8` |
| 6 | 2 No answer / already protected | dialog-pay |  | 1 Pays | The human owner pressed the pay button in the Schutzgeld dialog. The dialog itself already sets building bit 0x100 and transfers the demand, and state 3 then transfers it a second time (see action-schutzgeld). |  |  | `he_RunSchutzgeldDialog.c:87` |
| 7 | 2 No answer / already protected | dialog-refuse |  | 0 Refused | The human owner pressed the refuse button in the Schutzgeld dialog. |  |  | `he_RunSchutzgeldDialog.c:104` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | he_InitSchutzgeld | Action start. |
| `demand-npc` | State 2, computer owner | he_RunSchutzgeld state 2 when the owner's slot kind is not 6 or 7. |
| `demand-player` | State 2, human owner | he_RunSchutzgeld state 2 when the owner's slot kind is 6 or 7. |
| `dialog-pay` | Dialog button 2 | he_RunSchutzgeldDialog. |
| `dialog-refuse` | Dialog button 1 | he_RunSchutzgeldDialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `already_protected` | input | bool | 0 |  | Building state flag 0x100 is set. |
| `npc_gives_in` | input | bool | 0 |  | Slot class is 11 or slot float +0x112 * 0.001 > gm_RandomFloat01(). |
| `coin` | input | int | 0 | 0..1 | gm_RandomMod(2). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_InitSchutzgeld` | C source | RELOC | GOLDTL `0x00553420` | [`he_InitSchutzgeld.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitSchutzgeld.c) |
| `he_RunSchutzgeld` | native disassembly | NEAR_MATCHING | GOLDTL `0x00553490` | [`he_RunSchutzgeld.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunSchutzgeld.c) |
| `he_RunSchutzgeldDialog` | C source | RELOC | GOLDTL `0x00553110` | [`he_RunSchutzgeldDialog.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunSchutzgeldDialog.c) |

## Notes

- The dialog handler does not check the current value of f_b8 before writing it; the b2 source state reflects the only path on which the dialog is created.

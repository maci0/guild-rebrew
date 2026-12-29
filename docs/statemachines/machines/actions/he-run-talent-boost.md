# Talent gain of a player character

Generated from [`data/actions/he-run-talent-boost.json`](../../data/actions/he-run-talent-boost.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_State.he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 96. One shot: when due in state 0 it raises one talent byte of the house's character by f_ac byte 0 minus a random part, capped at 252, notifies a human player and frees the record. Kind 0x60 is HE_TALENT_SPIELER (talent of a player character) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-talent-boost)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 8 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Talent gain of a player character](../../svg/actions/he-run-talent-boost.svg)

```mermaid
stateDiagram-v2
    state "0 Boost pending" as s0
    state "-2 Abort requested" as s1
    state "-1 or other value" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s1: abort
    s0 --> s2: cancel
    s2 --> s1: abort
    s2 --> s2: step
    s1 --> s3: step
    s0 --> s3: step [human && level_up]
    s0 --> s3: step [human]
    s0 --> s3: step
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Boost pending | `0` | initial | A talent gain is waiting for its due time. |  |
| -2 Abort requested | `-2` | normal | The boost was aborted before it was applied. |  |
| -1 or other value | `-1` | normal | The handler returns without freeing for every state other than 0 and -2. |  |
| Freed |  | final | The action is over: he_FreeHandlungsEinheit released the record and its slot can be reused. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Boost pending | abort |  | -2 Abort requested | The game aborts the boost, for example when the house is removed. |  |  | `he_RunTalentSpieler:16` |
| 1 | 0 Boost pending | cancel |  | -1 or other value | A plain cancel (-1) arrives. The handler has no branch for it. |  |  | `he_RunTalentSpieler:17` |
| 2 | -1 or other value | abort |  | -2 Abort requested | An abort still works on a record stuck after a cancel. |  |  | `he_RunTalentSpieler:16` |
| 3 | -1 or other value | step |  | -1 or other value | Nothing happens: the handler returns for every state except 0 and -2, so the record stays allocated. |  |  | `he_RunTalentSpieler:18` |
| 4 | -2 Abort requested | step |  | Freed | Aborted: the record is released, the talent is unchanged. |  | `he_FreeHandlungsEinheit` | `he_RunTalentSpieler:97` |
| 5 | 0 Boost pending | step | `human && level_up` | Freed | Packet kind 0x6a, sub kind 9, with the talent index and the new level. | `notice = 1` | `gm_RandomMod` `cm_RequestModifyEntityLevel` `cm_SendCopyEntityData` `cm_RequestUpdateResidenceDecor` `he_FreeHandlungsEinheit` | `he_RunTalentSpieler:82` |
| 6 | 0 Boost pending | step | `human` | Freed | Text 0x16f2 with the talent name 0x16f3 + index, icon 0x5fd. | `notice = 2` | `gm_RandomMod` `cm_RequestModifyEntityLevel` `he_PostEntityMessage` `cm_RequestUpdateResidenceDecor` `he_FreeHandlungsEinheit` | `he_RunTalentSpieler:90` |
| 7 | 0 Boost pending | step |  | Freed | A computer house gets the talent gain without any message. |  | `gm_RandomMod` `cm_RequestModifyEntityLevel` `cm_RequestUpdateResidenceDecor` `he_FreeHandlungsEinheit` | `he_RunTalentSpieler:94` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | he_RunTalentSpieler() | One call of the run handler for this action record. |
| `abort` | action_state = -2 | Abort request. |
| `cancel` | action_state = -1 | Cancel request. The handler has no case for it. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `human` | input | bool | 1 |  | entity_state of the house slot is 6. |
| `level_up` | input | bool | 0 |  | The talent level (value * 0.0238, 42 points per level) rises through the boost. |
| `notice` | output | int | 0 | 0 = nothing, 1 = level-up packet 0x6a, 2 = text message 0x16f2 | What the player gets. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunTalentSpieler` | C source | EXACT | GOLDTL `0x00551d50` | [`he_events.c`](../../../../src/Develop/DieGildeAddOn/messages/he_events.c) |

## Notes

- f_ac bytes: 0 = base gain, 1 = random range subtracted, 2 = talent index (byte at slot +0x80 + index).
- The create handler he_AllocTalentSpieler is not covered by this machine.

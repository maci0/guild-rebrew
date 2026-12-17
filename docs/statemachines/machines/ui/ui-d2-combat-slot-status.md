# Combat slot status banner

Generated from [`data/ui/ui-d2-combat-slot-status.json`](../../data/ui/ui-d2-combat-slot-status.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Fight and cannon screens](map-ui-combat.md)

Formats the status banner for one fighter from the state field +4 of its combat entity slot. State 2 also tints the opponent red when it maps onto the super map.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-combat-slot-status)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 6 | 6 | `rec->f_4` |

Reviewed: a second reader compared every transition with the code.

![Combat slot status banner](../../svg/ui/ui-d2-combat-slot-status.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Read slot state" as s0
    state "1 Moving" as s1
    state "2 Attacking" as s2
    state "3 Escaping" as s3
    state "4 Conquering" as s4
    state "No banner" as s5
    [*] --> s0
    s0 --> s5: call [!haveSlot]
    s0 --> s1: call [state == 1]
    s0 --> s2: call [state == 2]
    s0 --> s3: call [state == 3]
    s0 --> s4: call [state == 4]
    s0 --> s5: call
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Read slot state |  | initial | A fighter is hovered or selected during a battle and its status line is about to be composed. |  |
| 1 Moving | `1` | normal | The fighter has a move order to a clicked map cell. The banner shows text 0x1174 with the fighter's weapon and name, '... advances.' (key _K_C2C_INFOZEILE_GEHEN in the game's text data). |  |
| 2 Attacking | `2` | normal | Combat slot state 2: the fighter has an opponent. The banner names both fighters and their weapons (text 0x1177, '... attacks ...!') and the opponent model is tinted red. |  |
| 3 Escaping | `3` | normal | The fighter has an escape order. The banner shows text 0x1175, '... escapes!' (key _K_C2C_INFOZEILE_FLUCHT). |  |
| 4 Conquering | `4` | normal | The fighter has an order to take a conquer object (scene object sp_CONQUER). The banner shows text 0x117c, '... leads a battle of conquest!' (key _K_C2C_INFOZEILE_EINGANGSFELD_EROBERN). |  |
| No banner |  | final | The fighter has no combat slot or is in a state without a status text, so no banner is shown. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Read slot state | call | `!haveSlot` | No banner | No combat slot could be found or created for this fighter, so there is nothing to report. |  |  | `d2_ShowCombatSlotStatus.c:29` |
| 1 | Read slot state | call | `state == 1` | 1 Moving | The fighter is in slot state 1 and the matching one line status is shown. | `textId = 0x1174` | `d2_ShowStatusBanner` | `d2_ShowCombatSlotStatus.c:33` |
| 2 | Read slot state | call | `state == 2` | 2 Attacking | The fighter is engaged with an opponent; the banner names both and the opponent is highlighted in red. | `textId = 0x1177` | `gm_LookupEntityRecordIn32SlotTable` `d3sm_3D2SuperMap` `d3_SetObjectColorRgb` `d2_ShowStatusBanner` | `d2_ShowCombatSlotStatus.c:37` |
| 3 | Read slot state | call | `state == 3` | 3 Escaping | The fighter is in slot state 3 and the matching status line is shown. | `textId = 0x1175` | `d2_ShowStatusBanner` | `d2_ShowCombatSlotStatus.c:56` |
| 4 | Read slot state | call | `state == 4` | 4 Conquering | The fighter is in slot state 4 and the matching status line is shown. | `textId = 0x117c` | `d2_ShowStatusBanner` | `d2_ShowCombatSlotStatus.c:60` |
| 5 | Read slot state | call |  | No banner | The slot is in a state that has no banner text (0 or above 4). |  |  | `d2_ShowCombatSlotStatus.c:32` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | The function is called. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `state` | input | int | 1 | 0 = 0 no order, 1 = 1 move to map cell, 2 = 2 attack target, 3 = 3 escape, 4 = 4 conquer object, 7 = 7 guard | rec->f_4 of the slot from gm_FindOrCreateEntitySlot: the combat order the player gave this fighter. A new slot starts at 0. |
| `haveSlot` | input | bool | 1 |  | gm_FindOrCreateEntitySlot returned a record. |
| `textId` | output | int | 0 |  | Banner text id. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowCombatSlotStatus` | C source | RELOC | GOLDTL `0x004cfe60` | [`d2_ShowCombatSlotStatus.c`](../../../../src/Develop/Units/d2.v1/d2_ShowCombatSlotStatus.c) |

## Notes

- This function only reads the slot state. The writers are the order functions, which send the new slot through cm_SendUpdateCutsceneEntitySlot (all RELOC): 1 from cut_DispatchTacticalOrder.c:95 (move to the clicked grid cell, f_10 and f_14 hold the cell), 2 from cut_AssignTargetOrder.c:74 to 111 (attack, f_10 holds the target id), 3 from gm_IssueEscapeOrder.c:48 (escape), 4 from cut_AssignConquerTarget.c:44 (conquer object), 7 from cut_AssignGuardOrder.c:45 (guard, no banner). gm_FindOrCreateEntitySlot (EXACT) creates slots with 0.

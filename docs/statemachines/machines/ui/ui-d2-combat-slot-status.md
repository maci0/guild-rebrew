# Combat slot status banner

Generated from [`data/ui/ui-d2-combat-slot-status.json`](../../data/ui/ui-d2-combat-slot-status.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Fight and cannon screens](map-ui-combat.md)

Formats the status banner for one fighter from the state field +4 of its combat entity slot. State 2 also tints the opponent red when it maps onto the super map.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-combat-slot-status)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 6 | 6 | `rec->f_4` |

![Combat slot status banner](../../svg/ui/ui-d2-combat-slot-status.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Read slot state" as s0
    state "1∶ banner 0x1174" as s1
    state "2∶ banner 0x1177 with opponent" as s2
    state "3∶ banner 0x1175" as s3
    state "4∶ banner 0x117c" as s4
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
| 1: banner 0x1174 | `1` | normal | Combat slot state 1. The banner shows text 0x1174 with the fighter's weapon and name; the wording of that text was not read. |  |
| 2: banner 0x1177 with opponent | `2` | normal | Combat slot state 2: the fighter has an opponent. The banner names both fighters and their weapons and the opponent model is tinted red. |  |
| 3: banner 0x1175 | `3` | normal | Combat slot state 3. The banner shows text 0x1175; its wording was not read. |  |
| 4: banner 0x117c | `4` | normal | Combat slot state 4. The banner shows text 0x117c; its wording was not read. |  |
| No banner |  | final | The fighter has no combat slot or is in a state without a status text, so no banner is shown. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Read slot state | call | `!haveSlot` | No banner | No combat slot could be found or created for this fighter, so there is nothing to report. |  |  | `d2_ShowCombatSlotStatus.c:29` |
| 1 | Read slot state | call | `state == 1` | 1: banner 0x1174 | The fighter is in slot state 1 and the matching one line status is shown. | `textId = 0x1174` | `d2_ShowStatusBanner` | `d2_ShowCombatSlotStatus.c:33` |
| 2 | Read slot state | call | `state == 2` | 2: banner 0x1177 with opponent | The fighter is engaged with an opponent; the banner names both and the opponent is highlighted in red. | `textId = 0x1177` | `gm_LookupEntityRecordIn32SlotTable` `d3sm_3D2SuperMap` `d3_SetObjectColorRgb` `d2_ShowStatusBanner` | `d2_ShowCombatSlotStatus.c:37` |
| 3 | Read slot state | call | `state == 3` | 3: banner 0x1175 | The fighter is in slot state 3 and the matching status line is shown. | `textId = 0x1175` | `d2_ShowStatusBanner` | `d2_ShowCombatSlotStatus.c:56` |
| 4 | Read slot state | call | `state == 4` | 4: banner 0x117c | The fighter is in slot state 4 and the matching status line is shown. | `textId = 0x117c` | `d2_ShowStatusBanner` | `d2_ShowCombatSlotStatus.c:60` |
| 5 | Read slot state | call |  | No banner | The slot is in a state that has no banner text (0 or above 4). |  |  | `d2_ShowCombatSlotStatus.c:32` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | The function is called. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `state` | input | int | 1 | 0..5 | rec->f_4 of the slot from gm_FindOrCreateEntitySlot. |
| `haveSlot` | input | bool | 1 |  | gm_FindOrCreateEntitySlot returned a record. |
| `textId` | output | int | 0 |  | Banner text id. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowCombatSlotStatus` | C source | RELOC | GOLDTL `0x004cfe60` | [`d2_ShowCombatSlotStatus.c`](../../../../src/Develop/Units/d2.v1/d2_ShowCombatSlotStatus.c) |

## Notes

- This function only reads the combat slot state; the writers are not covered by this machine. The meaning of values 1 to 4 was not derived here beyond the texts they select.

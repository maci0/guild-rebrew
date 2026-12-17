# Building panel worker row

Generated from [`data/ui/ui-d2-building-worker-row.json`](../../data/ui/ui-d2-building-worker-row.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

One of 32 rows in the worker list of a building panel. A row binds to an employee of the building, shows portrait, name, health and up to two gear icons, and has a toggle that marks the worker as selected. The assign button sends all selected workers to the building's action.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-building-worker-row)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 9 | `d2_PlayerBarWorkerSlots[i].entity` |

Reviewed: a second reader compared every transition with the code.

![Building panel worker row](../../svg/ui/ui-d2-building-worker-row.svg)

```mermaid
stateDiagram-v2
    state "Row free" as s0
    state "Worker listed" as s1
    state "Worker selected" as s2
    [*] --> s0
    s0 --> s1: update [new_worker && !selected]
    s0 --> s2: update [new_worker && selected]
    s1 --> s0: update [!worker_exists]
    s2 --> s0: update [!worker_exists]
    s1 --> s2: toggle-click [enabled]
    s2 --> s1: toggle-click
    s1 --> s1: update
    s2 --> s2: update
    s2 --> s1: assign-click
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Row free |  | initial | The row's entity slot is 0xffff and it has no elements. |  |
| Worker listed |  | normal | The row shows the worker. The toggle is off. |  |
| Worker selected |  | normal | The toggle is on and the worker counts for the next assignment. A click sound was played. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Row free | update | `new_worker && !selected` | Worker listed | A new employee gets a row: frame 0x5dc, portrait toggle, name label, and for building classes 0x10 (Robber Baron's Fortress), 0x13 (Guard House, Town Watch, Garrison) and 4 (Smugglers' Hole, Hide-Out, Thieves' Guild) a small window with two skill bars. The toggle starts in the state of the worker's selection byte, so it is off here. | `enabled = at_work` | `gm_FormatEntityTitleAndName` `d2_AddElementToWindow` `d2_ShowTxt` `d2_DrawSkillBar` | `0x00529a68` |
| 1 | Row free | update | `new_worker && selected` | Worker selected | Same as the row above, but the worker is already selected (byte +0x188 set, for example by a click in the world), so the new row starts with its toggle on. | `enabled = at_work` | `gm_FormatEntityTitleAndName` `d2_AddElementToWindow` `d2_ShowTxt` `d2_DrawSkillBar` | `0x00529c41` |
| 2 | Worker listed | update | `!worker_exists` | Row free | The worker died or was removed. All elements of the row are destroyed. | `enabled = 0` | `d2_DestroyElement` `d2_CloseWindow` | `0x0052991c` |
| 3 | Worker selected | update | `!worker_exists` | Row free | The worker died or was removed. All elements of the row are destroyed. | `enabled = 0`<br>`selected = 0` | `d2_DestroyElement` `d2_CloseWindow` | `0x0052991c` |
| 4 | Worker listed | toggle-click | `enabled` | Worker selected | The player marks the worker. The worker's click sound plays. | `selected = 1` | `d3snd_PlayObjectClickSound` | `0x00529cdb` |
| 5 | Worker selected | toggle-click |  | Worker listed | The player unmarks the worker. | `selected = 0` |  | `0x00529cc0` |
| 6 | Worker listed | update |  | Worker listed | Health text, gear icons and the toggle's enabled state are refreshed. Workers who are away or busy cannot be toggled. | `enabled = at_work` | `d2_SetElementEnabled` `gm_GetEntityHealthRatio` `d2_GetEntityGearIcons` | `0x00529d36` |
| 7 | Worker selected | update |  | Worker selected | The row is refreshed and the worker's portrait is counted in the display counter. | `enabled = at_work` | `d2_AddDisplayCounter` `d2_SetElementValue` `d2_SetElementEnabled` `gm_GetEntityHealthRatio` `d2_GetEntityGearIcons` | `0x00529d92` |
| 8 | Worker selected | assign-click |  | Worker listed | Every selected worker is assigned to the building's action slot, then the whole selection is cleared. | `selected = 0` | `he_AssignActionSlot` `sv_ClearObjectSelection` | `0x0052a080` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d2_UpdateBuildingWorkerSlots(building) | Per frame update while the panel is open. |
| `toggle-click` | click on the row's portrait toggle | The player clicks the worker's toggle. |
| `assign-click` | button action 0x51d | The player presses the assign button of the panel. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `worker_exists` | input | bool | 1 |  | The bound entity still has a character object and is alive (entity +0x184 and +8 nonzero). |
| `new_worker` | input | bool | 0 |  | An entity employed by this building passes the list filter and has no row yet. |
| `at_work` | input | bool | 1 |  | The worker is in this building, not flagged 8 at +0x1ca and not doing action 0x14. |
| `selected` | output | bool | 0 |  | Entity byte +0x188: the worker is selected. |
| `enabled` | output | bool | 0 |  | The row's toggle can be clicked. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateBuildingWorkerSlots` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00529890` | [`d2_UpdateBuildingWorkerSlots.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateBuildingWorkerSlots.c) |

## Notes

- GOLDTL 0x00529890 (2095 bytes) is SIZE_MISMATCH in all editions. Verified from the native body: the row table bounds (0x7e35d0 with stride 0x28, 32 rows), the 0xffff free marker, the filter mode test and category slots 0xa, 0xb, 0xc, building kinds 0x10, 0x13 and 4, the toggle read at control +0x38, the selected byte at entity +0x188, the row spacing 0x4e, the 0x51d action and the call order.
- Gear icons, read from 0x00529db5 to 0x00529fe2: each refresh first destroys both icon elements of a bound row and sets them to -1, then asks d2_GetEntityGearIcons for up to two picture ids and creates the icons again (ids 0xdf to 0x3bb as image elements with d2_AddWindowImage, others with d2_AddElementToWindow). The keep-if-unchanged branches at 0x00529ee6 and 0x00529f8e follow the same pattern as the C body but cannot run, because the elements were just reset to -1, so the icons are rebuilt every refresh.
- List filter (native 0x005299b7 to 0x00529a17, same as d2_UpdateBuildingWorkerSlots.c:131 to 151): mode 0 shows workers whose job byte (entity +0x165) equals building prototype byte +0x22f or +0x230 and whose byte +0x164 (profession and its level in one byte) is zero; mode 1 (set only by d2_ShowTrainingDialog through d2_InitPlayerBar(obj, 1)) shows workers whose job byte maps through gm_MapEntityToCategorySlot to slot 0xa (job 19 Mercenary or 20 Town Bailiff), 0xb (job 1 Journeyman Thief or 2 Apprentice Thief) or 0xc (job 15 Companion or 16 Apprentice Robber), the fighting staff that can be trained. Job names were read from the game's text data: job n is text 0x20d + n (male) or 0x230 + n (female), the formula used in gm_HandleMsg1eDamageWorker.c:83. Byte +0x164 holds the person's own profession and its level, 0 for none, so mode 0 lists only workers without a profession of their own.
- d2_SelectedPerson is cleared at the end when the selected person is no longer marked (0x0052a0ad).
- Byte +0x188 has other writers (the world selection and sv_ClearObjectSelection). The refresh loop at 0x00529d57 copies it into the toggle on every update, so a worker selected or deselected elsewhere moves its row between listed and picked on the next update; the model shows only the panel's own writers.
- The free-row search (0x00529a38 to 0x00529a55) gives up only when its index is above 0x20. With all 32 rows bound the index is exactly 0x20, so a 33rd new worker is written to row 32, past the end of the table at 0x7e35c0.

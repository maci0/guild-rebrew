# Bepflanzung (planting) placement loop

Generated from [`data/characters/ob-bepflanzung-dialog.json`](../../data/characters/ob-bepflanzung-dialog.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md)

ob_HandleBepflanzung is the modal loop for planting on a building's plot (Bepflanzung = planting). It opens the plant bar, shows a preview object under the cursor, colors it red where planting is not allowed, sends a plant command on a left click and runs until the frame loop reports the dialog as closed. Verified against the native body.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ob-bepflanzung-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 4 | 25 |  |

Reviewed: a second reader compared every transition with the code.

![Bepflanzung (planting) placement loop](../../svg/characters/ob-bepflanzung-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not active" as s0
    state "Placing, cell allowed" as s1
    state "Placing, cell refused" as s2
    state "Waiting for the plant command" as s3
    [*] --> s0
    s0 --> s0: open [!has_floor]
    s0 --> s0: open [!building_found]
    s0 --> s0: open [!form_ok]
    s0 --> s1: open
    s1 --> s2: pick [hit && has_preview && !cell_ok]
    s1 --> s1: pick
    s2 --> s1: pick [hit && has_preview && cell_ok]
    s2 --> s2: pick
    s1 --> s3: left-click [hit]
    s1 --> s1: left-click
    s2 --> s2: left-click
    s3 --> s1: server-reply [cmd_result]
    s3 --> s1: server-reply
    s1 --> s1: right-release
    s2 --> s2: right-release
    s1 --> s1: key-n
    s2 --> s2: key-n
    s1 --> s1: key-j
    s2 --> s2: key-j
    s1 --> s1: radio-click
    s2 --> s2: radio-click
    s1 --> s0: frame-end [!loop_alive || close_requested]
    s2 --> s0: frame-end [!loop_alive || close_requested]
    s1 --> s1: frame-end
    s2 --> s2: frame-end
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not active |  | initial | The planting tool is not open. |  |
| Placing, cell allowed | `can_plant 1` | normal | Preview in normal color. |  |
| Placing, cell refused | `can_plant 0` | normal | Preview tinted (0xc0, 0x40, 0x40). |  |
| Waiting for the plant command |  | normal | Inner loop on cm_GetCommandStatus. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not active | open | `!has_floor` | Not active | The scene has no ground to plant on, so the tool does not open. |  |  | `0x005c5310` |
| 1 | Not active | open | `!building_found` | Not active | No building belongs to the plot, so the tool does not open. |  | `gm_QueryEntities` | `0x005c53bb` |
| 2 | Not active | open | `!form_ok` | Not active | The plant bar could not be loaded, so the tool does not open. |  | `d2_LoadForm` | `0x005c540f` |
| 3 | Not active | open |  | Placing, cell allowed | Hides the info panel, builds one radio button per plant type and loads the first preview in the first loop pass. | `sel = 0`<br>`has_preview = preview_ok`<br>`close_requested = !preview_ok`<br>`planted = 0`<br>`fee = 0` | `gm_NextEntityQueryMatch` `d2_SetFormVisibility` `d2_SetForm` `d2_AddElementToWindow` `d2_CreateRadioGroup` `d2_AddToRadioGroup` `plt_FindPlantInfo` `d3_LoadObjectFile` | `0x005c543e` |
| 4 | Placing, cell allowed | pick | `hit && has_preview && !cell_ok` | Placing, cell refused | The cursor moved to a spot where planting is not allowed and the preview turns red. |  | `d3_PickFloorPoint` `d3_SetNodePosition` `plt_CheckZoneAvailability` `d3_SetSubtreeColor` | `0x005c5655` |
| 5 | Placing, cell allowed | pick |  | Placing, cell allowed | The cursor is still on a spot where planting is allowed, or it points at no ground. |  | `d3_PickFloorPoint` `d3_SetSubtreeColor` | `0x005c5506` |
| 6 | Placing, cell refused | pick | `hit && has_preview && cell_ok` | Placing, cell allowed | The cursor moved back to a spot where planting is allowed and the preview loses its red color. |  | `d3_PickFloorPoint` `d3_SetNodePosition` `plt_CheckZoneAvailability` `d3_SetSubtreeColor` | `0x005c5629` |
| 7 | Placing, cell refused | pick |  | Placing, cell refused | Without a hit the last verdict is kept. |  | `d3_PickFloorPoint` `d3_SetSubtreeColor` | `0x005c5655` |
| 8 | Placing, cell allowed | left-click | `hit` | Waiting for the plant command | Sends building id, cell and plant type. |  | `cm_SendChainRecordLookup` `cm_GetCommandStatus` | `0x005c56ac` |
| 9 | Placing, cell allowed | left-click |  | Placing, cell allowed | The click is not over the ground (no floor point under the cursor), so it cannot plant. A missing preview does not block the click: the last verdict, 1 at the start, still applies. |  |  | `0x005c5664` |
| 10 | Placing, cell refused | left-click |  | Placing, cell refused | A click on a spot where planting is not allowed does nothing. |  |  | `0x005c5664` |
| 11 | Waiting for the plant command | server-reply | `cmd_result` | Placing, cell allowed | The new plant object starts 60 units below the spot and rises in 0x32 steps. | `fee = max(price / 2, 0x400)`<br>`planted++` | `cm_GetCommandResult` `eval_ObjektPreis2Credits` `cm_RequestMoveCredits` `init_SetPflanzenMap` `d3_SetNodePosition` `d3_AnimateObjectTransform` | `0x005c5743` |
| 12 | Waiting for the plant command | server-reply |  | Placing, cell allowed | The plant command was answered and the player can place the next plant. |  | `cm_GetCommandResult` | `0x005c56da` |
| 13 | Placing, cell allowed | right-release |  | Placing, cell allowed | The player asked to leave the tool. It closes at the end of the frame. | `close_requested = 1` |  | `0x005c57a5` |
| 14 | Placing, cell refused | right-release |  | Placing, cell refused | The player asked to leave the tool. It closes at the end of the frame. | `close_requested = 1` |  | `0x005c57a5` |
| 15 | Placing, cell allowed | key-n |  | Placing, cell allowed | The next plant of the list is selected and its preview model replaces the old one. | `sel = sel + 1 > count - 1 ? 0 : sel + 1`<br>`has_preview = preview_ok`<br>`close_requested = close_requested \|\| !preview_ok` | `d2_SelectRadioGroup` `plt_FindPlantInfo` `d3_DestroyObject` `d3_LoadObjectFile` | `0x005c583e` |
| 16 | Placing, cell refused | key-n |  | Placing, cell refused | The next plant of the list is selected and its preview model replaces the old one. | `sel = sel + 1 > count - 1 ? 0 : sel + 1`<br>`has_preview = preview_ok`<br>`close_requested = close_requested \|\| !preview_ok` | `d2_SelectRadioGroup` `plt_FindPlantInfo` `d3_DestroyObject` `d3_LoadObjectFile` | `0x005c583e` |
| 17 | Placing, cell allowed | key-j |  | Placing, cell allowed | The previous plant of the list is selected and its preview model replaces the old one. | `sel = sel - 1 < 0 ? count - 1 : sel - 1`<br>`has_preview = preview_ok`<br>`close_requested = close_requested \|\| !preview_ok` | `d2_SelectRadioGroup` `plt_FindPlantInfo` `d3_DestroyObject` `d3_LoadObjectFile` | `0x005c583e` |
| 18 | Placing, cell refused | key-j |  | Placing, cell refused | The previous plant of the list is selected and its preview model replaces the old one. | `sel = sel - 1 < 0 ? count - 1 : sel - 1`<br>`has_preview = preview_ok`<br>`close_requested = close_requested \|\| !preview_ok` | `d2_SelectRadioGroup` `plt_FindPlantInfo` `d3_DestroyObject` `d3_LoadObjectFile` | `0x005c583e` |
| 19 | Placing, cell allowed | radio-click |  | Placing, cell allowed | The clicked plant is selected and its preview model replaces the old one. | `sel = clicked`<br>`has_preview = preview_ok`<br>`close_requested = close_requested \|\| !preview_ok` | `plt_FindPlantInfo` `d3_DestroyObject` `d3_LoadObjectFile` | `0x005c57ef` |
| 20 | Placing, cell refused | radio-click |  | Placing, cell refused | The clicked plant is selected and its preview model replaces the old one. | `sel = clicked`<br>`has_preview = preview_ok`<br>`close_requested = close_requested \|\| !preview_ok` | `plt_FindPlantInfo` `d3_DestroyObject` `d3_LoadObjectFile` | `0x005c57ef` |
| 21 | Placing, cell allowed | frame-end | `!loop_alive \|\| close_requested` | Not active | The tool closes: the preview is removed and the plant bar is destroyed. | `has_preview = 0` | `main_RunFrameLoop` `d3_DestroyObject` `d2_ClearRadioGroup` `d2_SetFormVisibility` `d2_DestroyForm` | `0x005c5939` |
| 22 | Placing, cell refused | frame-end | `!loop_alive \|\| close_requested` | Not active | The tool closes: the preview is removed and the plant bar is destroyed. | `has_preview = 0` | `main_RunFrameLoop` `d3_DestroyObject` `d2_ClearRadioGroup` `d2_SetFormVisibility` `d2_DestroyForm` | `0x005c5939` |
| 23 | Placing, cell allowed | frame-end |  | Placing, cell allowed | The tool stays open for another frame. |  | `main_RunFrameLoop` | `0x005c5939` |
| 24 | Placing, cell refused | frame-end |  | Placing, cell refused | The tool stays open for another frame. |  | `main_RunFrameLoop` | `0x005c5939` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | ob_HandleBepflanzung() | The player opens the planting tool for a building plot. |
| `pick` | cursor over floor | A frame of the dialog finds the ground point under the mouse cursor. |
| `left-click` | left click | The player clicks to plant the selected plant at the cursor. |
| `server-reply` | command status arrives | The answer to the plant command arrives. |
| `right-release` | right button released | The player releases the right mouse button to leave the tool. |
| `key-n` | key N | The player presses N to select the next plant. |
| `key-j` | key J | The player presses J to select the previous plant. |
| `radio-click` | click on a plant button | The player clicks one of the plant buttons in the bar. |
| `frame-end` | main_RunFrameLoop() | The dialog finished one frame of the game loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_floor` | input | bool | 1 |  | d3_CurrentFloor is not null. |
| `building_found` | input | bool | 1 |  | gm_QueryEntities found the building's record. |
| `form_ok` | input | bool | 1 |  | d2_LoadForm loaded Misc\PlantBar. |
| `count` | input | int | 3 | 1..8 | Number of plant types offered (the local arrays hold 8; the code does not check the count, so more than 8 types would overrun them). |
| `hit` | input | bool | 1 |  | d3_PickFloorPoint returned a floor cell under the cursor. |
| `cell_ok` | input | bool | 1 |  | The cell has the PFLANZBAR texture and plt_CheckZoneAvailability accepts it. |
| `cmd_result` | input | bool | 1 |  | cm_GetCommandResult returned a plant record. |
| `price` | input | int | 4000 | 0.. | eval_ObjektPreis2Credits of the plant type at 100 percent. |
| `preview_ok` | input | bool | 1 |  | d3_LoadObjectFile loaded the preview group. |
| `clicked` | input | int | 0 | 0..7 | Radio group value after a click on a plant button. |
| `loop_alive` | input | bool | 1 |  | main_RunFrameLoop returned nonzero. |
| `sel` | internal | int | 0 | 0..7 | Selected plant index. |
| `has_preview` | internal | bool | 0 |  | A preview object exists. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested was set by this function. |
| `fee` | output | int | 0 |  | Credits moved for the last planting. |
| `planted` | output | int | 0 |  | Plants placed in this session. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ob_HandleBepflanzung` | C source | RELOC | GOLDTL `0x005c5310` | [`ob_HandleBepflanzung.c`](../../../../src/Develop/DieGildeAddOn/game/ob_HandleBepflanzung.c) |
| `ob_HandleBepflanzung` | C source | RELOC | GOLDDETL `0x005a7590` | [`ob_HandleBepflanzung.c`](../../../../src/Develop/DieGildeAddOn/game/ob_HandleBepflanzung.c) |

## Notes

- Native evidence: GOLDTL 0x005c5310, 1664 bytes, decompiler output and call list. The C body agrees on every branch.
- The loop only ends when main_RunFrameLoop returns 0. main_RunFrameLoop (GOLDTL 0x005373e0, RELOC) called with this handler returns 1 while the handler is on top of its stack; when d2_DialogCloseRequested is nonzero it decrements the flag, pops the handler and returns 0 (main_RunFrameLoop:91-98). It returns 0 at once only if the handler is already registered lower on the stack (main_RunFrameLoop:78-83). The flag is also set by the frame loop itself when the local player is in a cutscene of type 8 (main_RunFrameLoop:38) or at a round end on the world HUD (main_RunFrameLoop:506). The frame-end guard !loop_alive || close_requested models this.
- A failed preview load reports "ob_HandleBepflanzung(): Could not load 3D-Objekt-roup" and requests the close (0x005c58e3).
- The preview path is <groups>vegetation/*pfl_<name>_04.ogr.
- Before the first preview is loaded at the end of the first pass, a left click over the ground sends the plant command with a null plant info pointer (0x005c5697 reads its type through [esp+0x24], still 0); the model does not cover this first-frame case.
- The plant command wait runs main_RunFrameLoop(0, 0x677c7) until cm_GetCommandStatus is nonzero; there is no timeout.
- ob_HandleBepflanzung: GOLD 0x005b9880, GOLDDE 0x005b9730, GOLDTL 0x005c5310 and GOLDDETL 0x005a7590. GOLDDETL 0x005a7590 was disassembled and compared with GOLDTL 0x005c5310: both are 485 instructions with the same opcodes and operands apart from addresses; the only call targets that differ are unnamed runtime library routines (for example 0x0064d470 against 0x00605860).

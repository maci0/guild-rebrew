# Scene checker debug dialog

Generated from [`data/ui/ui-d2-scene-checker.json`](../../data/ui/ui-d2-scene-checker.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Developer dialog misc\scenechecker. Seven buttons open diagnostic views. Every 128th frame it redraws a map of the active scene's cell types. A right click closes it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-scene-checker)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Scene checker debug dialog](../../svg/ui/ui-d2-scene-checker.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Dialog loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: btn-dummies
    s1 --> s1: btn-script
    s1 --> s1: btn-memory
    s1 --> s1: btn-market
    s1 --> s1: btn-theatre
    s1 --> s1: btn-potions
    s1 --> s1: btn-player
    s1 --> s1: right-click
    s1 --> s2: frame [close_requested]
    s1 --> s1: frame
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of this dialog is on screen. |  |
| Dialog loop |  | normal | The debug window is on screen with its seven buttons and a small map picture of the current scene. Frame mask is the saved main_LoopFlags. Cell types 0, 10 and 13 are drawn red (13 with blue 0xff), 12 green, 11 green with red 0x60, others grey from the per cell data byte (its meaning is not named here). |  |
| Closed |  | final | The debug window is removed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Dialog loop | The debug window is built with its seven buttons. | `frame_no = 0`<br>`opened = 0`<br>`redraws = 0`<br>`close_requested = 0` | `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` | `d2_RunSceneChecker.c:69` |
| 1 | Dialog loop | btn-dummies |  | Dialog loop | Shows diagnostics for the scene's dummy and map data. | `opened = 1` | `d2_ShowSmapDiagnostics` | `d2_RunSceneChecker.c:84` |
| 2 | Dialog loop | btn-script |  | Dialog loop | Shows how much memory the scripts use. | `opened = 2` | `d2_ShowScriptMemory` | `d2_RunSceneChecker.c:87` |
| 3 | Dialog loop | btn-memory |  | Dialog loop | Shows general memory statistics. | `opened = 3` | `d2_ShowMemoryStats` | `d2_RunSceneChecker.c:90` |
| 4 | Dialog loop | btn-market |  | Dialog loop | Shows the storage (Lager) inventory debug view. | `opened = 4` | `d2_ShowLagerInventoryDebug` | `d2_RunSceneChecker.c:93` |
| 5 | Dialog loop | btn-theatre |  | Dialog loop | Lets the developer pick and play a cutscene. The form is hidden while the sub view runs. The same holds for the potions and player buttons. | `opened = 5` | `d2_SetFormVisibility` `d2_RunTheatreCutscenePicker` | `d2_RunSceneChecker.c:96` |
| 6 | Dialog loop | btn-potions |  | Dialog loop | Shows object counts per player. | `opened = 6` | `d2_SetFormVisibility` `d2_ShowPlayerObjektCounts` | `d2_RunSceneChecker.c:101` |
| 7 | Dialog loop | btn-player |  | Dialog loop | Shows what the characters are currently doing. | `opened = 7` | `d2_SetFormVisibility` `d2_ShowCharacterActionDebug` | `d2_RunSceneChecker.c:106` |
| 8 | Dialog loop | right-click |  | Dialog loop | The developer dismisses the tool with the right mouse button. | `close_requested = 1` |  | `d2_RunSceneChecker.c:160` |
| 9 | Dialog loop | frame | `close_requested` | Closed | The close request takes effect: the form is removed and the caller continues. |  | `d2_DestroyForm` | `d2_RunSceneChecker.c:164` |
| 10 | Dialog loop | frame |  | Dialog loop | The tool stays open. Every 128th frame the scene map picture is redrawn, with one colour family per group of cell types; what each cell type number stands for is not named in this function. | `redraws += has_map && frame_no % 128 == 0`<br>`frame_no++` | `d2_Plot` | `d2_RunSceneChecker.c:113` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSceneChecker() | A developer opens the scene checker tool. |
| `btn-dummies` | Button ib_Dummies_checken | The developer presses the button that checks the scene's dummies (placement markers). |
| `btn-script` | Button ib_Script_Info | The developer asks for script memory information. |
| `btn-memory` | Button ib_Memory_Info | The developer asks for memory statistics. |
| `btn-market` | Button ib_Market_Info | The developer asks for market and storage inventory information. |
| `btn-theatre` | Button ib_Theatre | The developer opens the cutscene (Theatre) picker. |
| `btn-potions` | Button ib_Show_potions | The developer presses Show potions. The handler it starts is named d2_ShowPlayerObjektCounts, a per player object count view. |
| `btn-player` | Button ib_Show_player | The developer presses Show player, which shows character action debug data. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the standard way to dismiss a dialog. |
| `frame` | main_RunFrameLoop returns | One pass of the shared frame loop ends. It returns 0 once a close was requested, which ends the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_map` | input | bool | 1 |  | d3_ActiveScene+0xb0 holds a map pointer. |
| `frame_no` | internal | int | 0 |  | Local frame counter, starts at 0 and counts loop passes. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `opened` | output | int | 0 | 0 = none, 1 = d2_ShowSmapDiagnostics, 2 = d2_ShowScriptMemory, 3 = d2_ShowMemoryStats, 4 = d2_ShowLagerInventoryDebug, 5 = d2_RunTheatreCutscenePicker, 6 = d2_ShowPlayerObjektCounts, 7 = d2_ShowCharacterActionDebug | Last diagnostic view started. |
| `redraws` | output | int | 0 |  | Number of map redraws. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSceneChecker` | C source | RELOC | GOLDTL `0x005b4f70` | [`d2_RunSceneChecker.c`](../../../../src/Develop/Units/d2.v1/d2_RunSceneChecker.c) |

## Notes

- Only a GOLDTL address (0x005b4f70, RELOC) is recorded for this function.
- The redraw and the frame counter increment run inside the loop body after the button dispatch. The model attaches them to the frame event.

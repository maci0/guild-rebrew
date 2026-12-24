# Fire extinguish dialog

Generated from [`data/ui/ui-d2-fire-extinguish-dialog.json`](../../data/ui/ui-d2-fire-extinguish-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Offered on a burning Gebaeude (building). Three efforts cost 1, 2 or 4 action points and put the fire out with a chance of 20, 50 or 80 percent. The dialog closes by itself when the fire ends or the building is gone.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-fire-extinguish-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 3 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Fire extinguish dialog](../../svg/ui/ui-d2-fire-extinguish-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Efforts offered" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: open
    s1 --> s1: click-effort [!can_act]
    s1 --> s2: click-effort [roll_ok]
    s1 --> s1: click-effort
    s1 --> s2: click-cancel
    s1 --> s2: right-click
    s1 --> s2: fire-gone
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Efforts offered |  | normal | Form Panel\Gebaeude_Brand_loeschen with text 0x17e4 and the three options of text 0x17e5. |  |
| Closed |  | final | The form is destroyed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Efforts offered | The player clicks a burning building. | `spent = 0`<br>`out = 0` | `d2_LoadForm` `d2_SetOverlayAnimation` `main_RunFrameLoop` | `d2_RunFireExtinguishDialog:14` |
| 1 | Efforts offered | click-effort | `!can_act` | Efforts offered | Not enough action points for this effort. |  |  | `d2_RunFireExtinguishDialog:49` |
| 2 | Efforts offered | click-effort | `roll_ok` | Closed | The attempt succeeds: the fire Handlung (type 0x4f) of this building is ended and a success box is shown. If no type 0x4f Handlung of this building is found, nothing is ended and no box appears, but the points are spent and the dialog still closes. | `spent += effort`<br>`out = 1` | `gm_ModifyHealth` `gm_RandomFloat01` `he_StartHandlungSearch` `cm_SendSetHE` `d2_ShowModalMessageBox` | `d2_RunFireExtinguishDialog:52` |
| 3 | Efforts offered | click-effort |  | Efforts offered | The attempt fails; text 0x17f8 says so and the player may try again. | `spent += effort` | `gm_ModifyHealth` `d2_ShowModalMessageBox` | `d2_RunFireExtinguishDialog:68` |
| 4 | Efforts offered | click-cancel |  | Closed | The player presses the cancel button. |  |  | `d2_RunFireExtinguishDialog:73` |
| 5 | Efforts offered | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  |  | `d2_RunFireExtinguishDialog:31` |
| 6 | Efforts offered | fire-gone |  | Closed | The fire has ended or the building is gone, so there is nothing left to put out. The dialog closes itself. |  | `gm_SearchTable67` | `d2_RunFireExtinguishDialog:27` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunFireExtinguishDialog(building) | The game calls this function. |
| `click-effort` | Accept on one of the three list items | The player clicks this control of the dialog. |
| `click-cancel` | Cancel (action 1) | The player presses the cancel button. d2_DialogButtonAction is 1. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |
| `fire-gone` | Building flag 0x400 set or gm_SearchTable67 fails | The building stops being a valid burning building, for example because it burnt down or the fire ended. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `effort` | input | int | 1 | 1 = 1 point, 20 percent, 2 = 2 points, 50 percent, 4 = 4 points, 80 percent | Chosen list item: points to spend. |
| `can_act` | input | bool | 1 |  | d2_CheckActionBlocker(local player, effort) is nonzero. |
| `roll_ok` | input | bool | 1 |  | gm_RandomFloat01() is below the chance of the effort. |
| `spent` | output | int | 0 |  | Action points spent in this dialog. |
| `out` | output | bool | 0 |  | The fire Handlung was ended. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunFireExtinguishDialog` | C source | RELOC | GOLDTL `0x005c3cc0` | [`d2_RunFireExtinguishDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunFireExtinguishDialog.c) |
| `d2_RunFireExtinguishDialog` | C source | RELOC | GOLD `0x005b83f0` | [`d2_RunFireExtinguishDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunFireExtinguishDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The scan listed this file for a state write; it is the Handlung field pending_command_id (d2_RunFireExtinguishDialog:58), not dialog state.
- One frame is pumped with main_RunFrameLoop(0, 0x677c7) before the loop starts (d2_RunFireExtinguishDialog:24). GoldTL and GoldDETL only.

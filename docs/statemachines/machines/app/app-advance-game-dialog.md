# Fast-forward dialog (main_RunAdvanceGameDialog)

Generated from [`data/app/app-advance-game-dialog.json`](../../data/app/app-advance-game-dialog.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Frame loop body (main_RunFrameLoop)](app-frame-loop.md) / [Frame loop key dispatch](app-frame-hotkeys.md)

In a local game in the world HUD, the End key (0xcf) or a click on the HUD clock opens a small dialog (main_RunFrameLoop.c:635; when gm_AllEntitiesControllable is set the same input requests the round end instead) that runs the game at speed 0x2ee until any key or mouse button is pressed or a cutscene starts. main_AdvanceDialogActive marks the mode; the previous game speed is restored on close.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-advance-game-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Fast-forward dialog (main_RunAdvanceGameDialog)](../../svg/app/app-advance-game-dialog.svg)

```mermaid
stateDiagram-v2
    state "Closed" as s0
    state "Fast-forward running" as s1
    state "Closing" as s2
    [*] --> s0
    s0 --> s1: open [tutorial_allows]
    s0 --> s0: open
    s1 --> s2: user-input
    s1 --> s2: cutscene
    s2 --> s0: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Closed | `0` | initial | Normal play at the speed the player set in the options. |  |
| Fast-forward running | `1` | normal | Form misc\advancegame with text 0x82. ch_GameWalkSpeedScale = 4.9375. Loop flags: the caller's flags with bits 0x3c18 cleared and 0xc0 set. |  |
| Closing |  | normal | The player or a cutscene stopped the fast-forward; the dialog closes on its next frame. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Closed | open | `tutorial_allows` | Fast-forward running | The player pressed End: time now runs at top speed and a small notice is shown. | `saved = user_speed`<br>`active = 1`<br>`speed = 0x2ee`<br>`close_req = 0` | `d2_DispatchTutorialInput` `d2_LoadForm` `d2_CenterDialogWindows` `io_AppendText` | `main_RunAdvanceGameDialog.c:27` |
| 1 | Closed | open |  | Closed | The tutorial forbids the dialog. |  |  | `main_RunAdvanceGameDialog.c:27` |
| 2 | Fast-forward running | user-input |  | Closing | Any key or mouse button stops the fast-forward. | `close_req = 1` |  | `main_RunAdvanceGameDialog.c:37` |
| 3 | Fast-forward running | cutscene |  | Closing | Only in the world HUD, outside buildings, without flag 0x10000. | `close_req = 1` |  | `main_RunFrameLoop.c:341` |
| 4 | Closing | frame |  | Closed | The game runs again at the speed the player had before the fast-forward. ch_GameWalkSpeedScale = saved * 0.00625 + 0.25. | `speed = saved`<br>`active = 0`<br>`close_req = 0` | `d2_DestroyForm` `d2_DispatchTutorialInput` | `main_RunAdvanceGameDialog.c:41` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | main_RunAdvanceGameDialog() | The game opens the fast-forward dialog, which lets time run on until something stops it. |
| `user-input` | Key, left click or right release | The player presses a key, clicks the left button or releases the right button to stop the fast-forward. |
| `cutscene` | cut_UpdateCutscenes() != 0 | A cutscene became active while time was running on, which also ends the fast-forward. |
| `frame` | main_RunFrameLoop returns 0 | One frame of the dialog passed with nothing that ends it. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tutorial_allows` | input | bool | 1 |  | d2_TutorialAllowsFlag(8). |
| `user_speed` | input | int | 80 | 0..160 | io_OptGameSpeed before the dialog. |
| `saved` | internal | int | 0 |  | Local copy of io_OptGameSpeed. |
| `active` | output | bool | 0 |  | main_AdvanceDialogActive. |
| `speed` | output | int | 80 |  | io_OptGameSpeed. |
| `close_req` | output | bool | 0 |  | d2_DialogCloseRequested set for this loop. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_RunAdvanceGameDialog` | C source | RELOC | GOLDTL `0x00537210` | [`main_RunAdvanceGameDialog.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunAdvanceGameDialog.c) |
| `main_RunFrameLoop` | C source | RELOC | GOLDTL `0x005373e0` | [`main_RunFrameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunFrameLoop.c) |

## Notes

- The file's ADDRESS comments list Gold (0x530820) and GoldDETL (0x51ebc0). functions.tsv also lists GoldTL 0x537210 as RELOC.

# Frame loop key dispatch

Generated from [`data/app/app-frame-hotkeys.json`](../../data/app/app-frame-hotkeys.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Frame loop body (main_RunFrameLoop)](app-frame-loop.md)

Routes io_LastKeyScancode (a DirectInput scan code) to its handler at the end of a frame. The keys are spread over main_RunFrameLoop, main_HandleHotkeyAction and main_ProcessGameHotkeys; several handlers can match in one frame, the machine shows them one at a time.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-frame-hotkeys)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 10 | 18 |  |

Reviewed: a second reader compared every transition with the code.

![Frame loop key dispatch](../../svg/app/app-frame-hotkeys.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No key handled" as s0
    state "Pause and options menu" as s1
    state "Chat console" as s2
    state "End round or fast-forward" as s3
    state "Pause game loop" as s4
    state "Screenshot" as s5
    state "Quick save" as s6
    state "Game speed" as s7
    state "Building hotkeys dialog" as s8
    state "Camera bookmark" as s9
    [*] --> s0
    s0 --> s1: key-pressed [key == 1 && (flags & 0x2000)]
    s0 --> s2: key-pressed [key == 0x1c && in_world_hud && network && chat_…]
    s0 --> s3: key-pressed [key == 0xcf && in_world_hud && !(flags & 0x1000…]
    s0 --> s4: key-pressed [key == 0x39 && in_world_hud && !pause_open && !…]
    s0 --> s5: key-pressed [key == 0x1f && in_world_hud && !(flags & 0x3000…]
    s0 --> s6: key-pressed [key == 0x10 && in_world_hud && !(flags & 0x3100…]
    s0 --> s7: key-pressed [(key == 0x4e || key == 0x4a) && in_world_hud &&…]
    s0 --> s8: key-pressed [key == 0x58 && in_world_hud && at_base_depth &&…]
    s0 --> s9: key-pressed [key != 0 && in_world_hud && at_base_depth && (f…]
    s1 --> s0: done
    s2 --> s0: done
    s3 --> s0: done
    s4 --> s0: done
    s5 --> s0: done
    s6 --> s0: done
    s7 --> s0: done
    s8 --> s0: done
    s9 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No key handled |  | initial | No shortcut is being handled; the game waits for the next key. |  |
| Pause and options menu | `0x01` | normal | Music and effects volume drop to one third while d2_RunPauseOptionsMenu runs. |  |
| Chat console | `0x1c` | normal | In a network game Enter opens the chat line so the player can type a message. |  |
| End round or fast-forward | `0xcf` | normal | Also triggered by a left click on the HUD clock (sv_ActiveSceneDialogId == d2_HudClockRectSlot). See app-round-end-request. | [Fast-forward dialog (main_RunAdvanceGameDialog)](app-advance-game-dialog.md) |
| Pause game loop | `0x39` | normal | Space freezes the single player game until the player resumes. |  |
| Screenshot | `0x1f` | normal | The current screen is written to a picture file. |  |
| Quick save | `0x10` | normal | The game is saved to the quick save slot without a dialog. |  |
| Game speed | `0x4e, 0x4a` | normal | The player changes how fast game time runs. | [Game speed level keys (main_HandleHotkeyAction)](app-game-speed-hotkeys.md) |
| Building hotkeys dialog | `0x58` | normal | A dialog lists the building shortcut keys. |  |
| Camera bookmark |  | normal | d2_FocusBookmarkSlot runs for every other key. With Shift held, a key that matches one of the 11 entries of main_CameraBookmarks stores the camera with d2_SaveBookmarkSlot. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No key handled | key-pressed | `key == 1 && (flags & 0x2000)` | Pause and options menu | Esc opens the pause and options menu; the sound is turned down while it is open. |  | `SetMasterVolume` `sb_SetMasterVolume` `d2_RunPauseOptionsMenu` | `main_RunFrameLoop.c:602` |
| 1 | No key handled | key-pressed | `key == 0x1c && in_world_hud && network && chat_field_free && (flags & 0x2000)` | Chat console | Enter opens the chat console, only in a network game and when no text field has the focus. |  | `d2_RunChatConsole` | `main_RunFrameLoop.c:615` |
| 2 | No key handled | key-pressed | `key == 0xcf && in_world_hud && !(flags & 0x10000) && !network` | End round or fast-forward | End (or a click on the HUD clock) ends the round or starts the fast-forward. Not available in network games, and ignored while the fast-forward dialog is already open (main_AdvanceDialogActive). |  | `main_RunAdvanceGameDialog` `main_ExitToFrameHandler` | `main_RunFrameLoop.c:619` |
| 3 | No key handled | key-pressed | `key == 0x39 && in_world_hud && !pause_open && !network && !(flags & 0x8000)` | Pause game loop | Space pauses a single player game, unless the pause menu is already open. |  | `d2_PauseGameLoop` | `main_RunFrameLoop.c:632` |
| 4 | No key handled | key-pressed | `key == 0x1f && in_world_hud && !(flags & 0x300000) && !inside_building` | Screenshot | S takes a screenshot while in the world view. |  | `d2_SaveScreenshot` | `main_HandleHotkeyAction.c:24` |
| 5 | No key handled | key-pressed | `key == 0x10 && in_world_hud && !(flags & 0x310000) && !inside_building && chat_field_free` | Quick save | Q quick saves, unless a text field has the focus or saving is suppressed by the loop flags. |  | `ls_QuickSave` | `main_HandleHotkeyAction.c:27` |
| 6 | No key handled | key-pressed | `(key == 0x4e \|\| key == 0x4a) && in_world_hud && !(flags & 0x300000) && !inside_building` | Game speed | Numpad plus or minus changes the game speed. |  | `cm_RequestIncreaseGameSpeed` `cm_SendDecreaseGameSpeed` | `main_HandleHotkeyAction.c:30` |
| 7 | No key handled | key-pressed | `key == 0x58 && in_world_hud && at_base_depth && (flags & 0x2000) && !(flags & 0x100000) && !inside_building` | Building hotkeys dialog | F12 shows the list of building shortcuts. |  | `d2_RunGebHotkeysDialog` `d2_FocusBookmarkSlot` | `main_ProcessGameHotkeys.c:22` |
| 8 | No key handled | key-pressed | `key != 0 && in_world_hud && at_base_depth && (flags & 0x2000) && !(flags & 0x100000) && !inside_building` | Camera bookmark | Any other key is tried as a camera bookmark: it jumps to the stored view, or stores the view when Shift is held. |  | `d2_FocusBookmarkSlot` `d2_SaveBookmarkSlot` | `main_ProcessGameHotkeys.c:25` |
| 9 | Pause and options menu | done |  | No key handled | The pause menu closed; the previous volume is restored. |  |  | `main_RunFrameLoop.c:609` |
| 10 | Chat console | done |  | No key handled | The chat line has closed and keys work as shortcuts again. |  |  | `main_RunFrameLoop.c:616` |
| 11 | End round or fast-forward | done |  | No key handled | The round end was requested or the fast-forward dialog closed. |  |  | `main_RunFrameLoop.c:629` |
| 12 | Pause game loop | done |  | No key handled | The player resumed the game. |  |  | `main_RunFrameLoop.c:634` |
| 13 | Screenshot | done |  | No key handled | The picture file is written and play goes on. |  |  | `main_HandleHotkeyAction.c:25` |
| 14 | Quick save | done |  | No key handled | The game is saved to the quick save slot and play goes on. |  |  | `main_HandleHotkeyAction.c:28` |
| 15 | Game speed | done |  | No key handled | The speed change was applied or sent. |  |  | `main_HandleHotkeyAction.c:57` |
| 16 | Building hotkeys dialog | done |  | No key handled | The shortcut list was closed. |  |  | `main_ProcessGameHotkeys.c:23` |
| 17 | Camera bookmark | done |  | No key handled | The bookmark was applied or stored. |  |  | `main_ProcessGameHotkeys.c:32` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `key-pressed` | Key in io_LastKeyScancode | The keyboard poll reported a key this frame; its scan code selects the hotkey handler. |
| `done` | Handler returns | The hotkey handler finished and the frame goes on. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `key` | input | int | 1 | 1 = Esc, 16 = Q (0x10), 28 = Enter (0x1c), 31 = S (0x1f), 57 = Space (0x39), 74 = Numpad - (0x4a), 78 = Numpad + (0x4e), 88 = F12 (0x58), 207 = End (0xcf) | io_LastKeyScancode. |
| `flags` | input | int | 8447 |  | Frame loop flags. |
| `in_world_hud` | input | bool | 1 |  | gm_InWorldHud. |
| `network` | input | bool | 0 |  | Mode bit 0x04. |
| `chat_field_free` | input | bool | 1 |  | tp_d2_SelectedControl == 0. |
| `pause_open` | input | bool | 0 |  | main_PauseMenuOpen. |
| `inside_building` | input | bool | 0 |  | d2_InsideBuildingActive == 1. |
| `at_base_depth` | input | bool | 1 |  | main_FrameLoopDepth == main_BaseFrameLoopDepth and a HUD theme is loaded. |
| `shift` | input | bool | 0 |  | io_ShiftKeyDown. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_RunFrameLoop` | C source | RELOC | GOLDTL `0x005373e0` | [`main_RunFrameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunFrameLoop.c) |
| `main_HandleHotkeyAction` | C source | RELOC | GOLDTL `0x005924d0` | [`main_HandleHotkeyAction.c`](../../../../src/Develop/DieGildeAddOn/game/main_HandleHotkeyAction.c) |
| `main_ProcessGameHotkeys` | C source | RELOC | GOLDTL `0x00592470` | [`main_ProcessGameHotkeys.c`](../../../../src/Develop/DieGildeAddOn/game/main_ProcessGameHotkeys.c) |

## Sub-machines

- [Fast-forward dialog (main_RunAdvanceGameDialog)](app-advance-game-dialog.md): In a local game in the world HUD, the End key (0xcf) or a click on the HUD clock opens a small dialog (main_RunFrameLoop.c:619; when gm_AllEntitiesControllable is set the same input requests the round end instead) that runs the game at speed 0x2ee until any key or mouse button is pressed or a cutscene starts. main_AdvanceDialogActive marks the mode; the previous game speed is restored on close.
- [Game speed level keys (main_HandleHotkeyAction)](app-game-speed-hotkeys.md): Numpad plus (0x4e) and minus (0x4a) change the game speed. In a local game the level derived from io_OptGameSpeed (steps of 40, levels 0 to 4) moves by one and the settings are applied. A network host only sends the speed command; a network guest gets a status banner.

## Notes

- Key names follow the DirectInput keyboard scan code table (DIK_ESCAPE 0x01, DIK_Q 0x10, DIK_RETURN 0x1c, DIK_S 0x1f, DIK_SPACE 0x39, DIK_SUBTRACT 0x4a, DIK_ADD 0x4e, DIK_F12 0x58, DIK_END 0xcf). The code compares raw numbers only.
- In the code a bookmark scan also runs after key 0x58 and for the keys handled elsewhere; the dispatcher shows only the first match.
- main_ProcessGameHotkeys: GOLD 0x00589f60, GOLDDE 0x00589c90, GOLDTL 0x00592470 and GOLDDETL 0x00578120. main_HandleHotkeyAction: GOLD 0x00589fc0, GOLDDE 0x00589cf0, GOLDTL 0x005924d0 and GOLDDETL 0x00578180.

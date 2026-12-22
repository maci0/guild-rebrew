# Pause options menu

Generated from [`data/ui/ui-d2-pause-options-menu.json`](../../data/ui/ui-d2-pause-options-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

In game pause menu (form menu_options). It builds seven option buttons, pauses the timer in single player and mutes the ambient sound, then routes button clicks to the load, save, options and quit paths. Right click, Escape or the resume button close it. Load and confirmed quit leave the game loop through main_ExitToFrameHandler.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-pause-options-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Pause options menu](../../svg/ui/ui-d2-pause-options-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "Left the game loop" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: right-click-or-esc
    s1 --> s2: click-load [load_ok]
    s1 --> s1: click-load
    s1 --> s1: click-save [!net_game]
    s1 --> s1: click-save
    s1 --> s2: click-quit [quit_confirmed]
    s1 --> s1: click-quit
    s1 --> s1: click-game-options
    s1 --> s1: click-graphics-options
    s1 --> s1: click-sound-options
    s1 --> s1: click-resume
    s1 --> s3: frame [close_requested]
    s1 --> s1: frame
    s2 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The game is running normally and the pause menu is not on screen. |  |
| Menu loop |  | normal | The pause menu is on screen and waits for a button. In single player the game clock is stopped and ambient sound is muted. The form is hidden while a sub screen runs. Frame mask 0x24087. |  |
| Left the game loop |  | final | The player loaded another game or quit. main_ExitToFrameHandler(main_RunGameLoop) only sets d2_DialogCloseRequested to the number of loops above the game loop, so the next frame call returns 0 and the usual cleanup runs (HUD restored, clock resumed in single player, ambient sound back), except that tutorial updates stay paused because main_ExitGameLoopFlag is set. The loops below the menu then close down to main_RunGameLoop. |  |
| Closed |  | final | The player is back in the game: HUD restored, clock resumed in single player, ambient sound back on, tutorial updates resumed if the tutorial is running. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Menu loop | The menu opens. A screenshot for the save preview is captured first, the seven buttons are built, load and save are greyed out where the game mode forbids them, the clock stops in single player and the market ambience goes silent. | `close_requested = 0`<br>`opened = 0`<br>`pause_menu_open = 1`<br>`load_enabled = !net_game && !tutorial`<br>`save_enabled = (!net_game \|\| net_host) && !tutorial`<br>`timer_paused = !net_game` | `ls_CaptureSavePreview` `d2_EnterMenuScreen` `d2_LoadForm` `d2_AddMenuOptionButton` `d2_SetElementEnabled` `d2_PauseTutorialUpdates` `d2_CreateRadioGroup` `msx_SetAmbientVolume` `snd_StopMarketAmbient` | `d2_RunPauseOptionsMenu.c:223` |
| 1 | Menu loop | right-click-or-esc |  | Menu loop | The player dismisses the menu with the right mouse button or Escape and returns to the game. | `close_requested = 1` |  | `d2_RunPauseOptionsMenu.c:272` |
| 2 | Menu loop | click-load | `load_ok` | Left the game loop | The player picked a save in the load screen. The current game is abandoned and control jumps back to the game loop entry to start the loaded game. | `opened = 1`<br>`quit_app = 1`<br>`exit_game_loop = 1` | `d2_SetFormVisibility` `d2_ShowLoadGameMenu` `main_ExitToFrameHandler` | `d2_RunPauseOptionsMenu.c:280` |
| 3 | Menu loop | click-load |  | Menu loop | The player opened the load screen and cancelled it. The pause menu is shown again. | `opened = 1` | `d2_SetFormVisibility` `d2_ShowLoadGameMenu` | `d2_RunPauseOptionsMenu.c:286` |
| 4 | Menu loop | click-save | `!net_game` | Menu loop | Single player save: the save game dialog runs with the preview picture captured on entry, then the pause menu returns. | `opened = 2` | `d2_SetFormVisibility` `d2_RunSaveGameDialog` | `d2_RunPauseOptionsMenu.c:292` |
| 5 | Menu loop | click-save |  | Menu loop | Network game save: the network save screen (d2_ShowNetworkLoadGame) runs instead of the normal save dialog, then the pause menu returns. | `opened = 3` | `d2_SetFormVisibility` `d2_ShowNetworkLoadGame` | `d2_RunPauseOptionsMenu.c:295` |
| 6 | Menu loop | click-quit | `quit_confirmed` | Left the game loop | The player confirmed quitting. The quit command is sent and the client waits until it is processed (skipped when no command id was returned), then leaves the game. | `opened = 7`<br>`exit_game_loop = 1` | `io_FormatTextBuffer` `d2_ConfirmTextIdMessageBox` `cm_SendQuitGameCommand` `cm_GetCommandStatus` `cm_StepCommandQueue` `main_ExitToFrameHandler` | `d2_RunPauseOptionsMenu.c:302` |
| 7 | Menu loop | click-quit |  | Menu loop | The player answered no to the quit question. The pause menu is shown again. | `opened = 7` | `d2_ConfirmTextIdMessageBox` `d2_SetFormVisibility` | `d2_RunPauseOptionsMenu.c:314` |
| 8 | Menu loop | click-game-options |  | Menu loop | The game options screen runs on top of the hidden pause menu and returns to it. | `opened = 4` | `d2_ShowGameOptions` | `d2_RunPauseOptionsMenu.c:319` |
| 9 | Menu loop | click-graphics-options |  | Menu loop | The graphics options screen runs on top of the hidden pause menu and returns to it. | `opened = 5` | `d2_ShowGraphicsOptions` | `d2_RunPauseOptionsMenu.c:324` |
| 10 | Menu loop | click-sound-options |  | Menu loop | The sound options screen runs on top of the hidden pause menu and returns to it. | `opened = 6` | `d2_ShowSoundOptions` | `d2_RunPauseOptionsMenu.c:329` |
| 11 | Menu loop | click-resume |  | Menu loop | The player chose to continue playing; the menu closes on the next frame. | `close_requested = 1` |  | `d2_RunPauseOptionsMenu.c:333` |
| 12 | Menu loop | frame | `close_requested` | Closed | The menu is torn down and the game continues: HUD back, clock running again in single player, ambient volume and market ambience restored. | `pause_menu_open = 0`<br>`timer_paused = net_game ? timer_paused : 0` | `d2_RestoreHudAfterPause` `d2_ClearRadioGroup` `d2_DestroyForm` `msx_SetAmbientVolume` `snd_PlayMarketAmbient` `d2_ResumeTutorialUpdates` | `d2_RunPauseOptionsMenu.c:338` |
| 13 | Menu loop | frame |  | Menu loop | An idle frame: the menu stays up and the button highlight follows the mouse. |  | `d2_UpdateRadioGroup` | `d2_RunPauseOptionsMenu.c:271` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunPauseOptionsMenu() | The player opens the pause menu during a game. |
| `right-click-or-esc` | Right button released or scancode 1 | The player backs out of the menu with the right mouse button or Escape. |
| `click-load` | Left click on button 0 (load) | The player clicks Load game. The code does not test the enabled state itself; a disabled button is assumed not to become the current element. |
| `click-save` | Left click on button 1 (save) | The player clicks Save game. |
| `click-game-options` | Left click on button 2 | The player clicks Game options. |
| `click-graphics-options` | Left click on button 3 | The player clicks Graphics options. |
| `click-sound-options` | Left click on button 4 | The player clicks Sound options. |
| `click-quit` | Left click on button 5 (quit) | The player clicks Quit game. |
| `click-resume` | Left click on button 7 (resume) | The player clicks the button that returns to the game. |
| `frame` | main_RunFrameLoop returns | One rendered frame of the menu has passed. The call returns 0 once a close was requested. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `net_game` | input | bool | 0 |  | The session is a network game (gm_ClientModeFlags & 4). Loading is disabled, the game clock keeps running and the save button opens the network save screen. |
| `net_host` | input | bool | 0 |  | gm_ClientModeFlags & 0x10, presumably the network host. In a network game only this player may save. |
| `tutorial` | input | bool | 0 |  | The tutorial is running (gm_ClientModeFlags & 0x80). Load and save are disabled and tutorial updates are paused while the menu is open. |
| `load_ok` | input | bool | 0 |  | The player actually loaded a save in the load screen (d2_ShowLoadGameMenu returned nonzero). |
| `quit_confirmed` | input | bool | 0 |  | The player answered yes to the quit question (text 0x1ca4). |
| `close_requested` | internal | bool | 0 |  | The menu was asked to close (d2_DialogCloseRequested); the frame loop ends on its next call. |
| `timer_paused` | output | bool | 0 |  | The game clock is stopped (tb_TimerPaused). Only done in single player. |
| `pause_menu_open` | output | bool | 0 |  | main_PauseMenuOpen, tells the rest of the client that the pause menu is on screen. |
| `load_enabled` | output | bool | 1 |  | The load button can be clicked. |
| `save_enabled` | output | bool | 1 |  | The save button can be clicked. |
| `exit_game_loop` | output | bool | 0 |  | main_ExitGameLoopFlag, the running game is being left. |
| `quit_app` | output | bool | 0 |  | main_QuitAppFlag, set after a successful load. It makes WinMain start another session, the loaded game, once the current game loop has ended. |
| `opened` | output | int | 0 | 0 = none, 1 = d2_ShowLoadGameMenu, 2 = d2_RunSaveGameDialog, 3 = d2_ShowNetworkLoadGame, 4 = d2_ShowGameOptions, 5 = d2_ShowGraphicsOptions, 6 = d2_ShowSoundOptions, 7 = quit confirmation | Which sub screen the player opened last. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunPauseOptionsMenu` | C source | RELOC | GOLDTL `0x005e43f0` | [`d2_RunPauseOptionsMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunPauseOptionsMenu.c) |

## Notes

- main_ExitToFrameHandler (GOLDTL 0x005356b0, RELOC) returns to this function: it only sets d2_DialogCloseRequested to the number of frame loops above main_RunGameLoop on the handler stack. The next main_RunFrameLoop call of this menu then returns 0, so the cleanup (lines 175 to 186) always runs, here with main_ExitGameLoopFlag set; the final test then skips d2_ResumeTutorialUpdates.
- GOLDDETL uses the same code with different global addresses (see the ADDR_ macros). No GOLD entry exists in functions.tsv, but GOLD.d2_RunPauseOptionsMenu.c holds the GOLD body: the same control flow, buttons, flag tests and exits, with GOLD names for the helpers (d2_AddMenuOptionButton, d2_SetElementEnabled, d2_PauseTutorialUpdates and d2_ResumeTutorialUpdates for the tutorial pause, main_ExitToFrameHandler(0x53bd80)). Its status is not recorded, so it is unproven.
- Button index 6 is not used: the buttons are created with indexes 0 to 5 and 7.
- Bit 0x10 of gm_ClientModeFlags marks the hosting side: it is set only by d2_StartLocalSessionSetup (GOLD name d2_StartLocalSessionSetup, RELOC), which sets the host name to 127.0.0.1 and publishes the local session, and by ls_LoadNetworkSaveHeader (0x50) when a network save is loaded for hosting. With bit 4 (network game) set, the save button stays enabled only for the host.

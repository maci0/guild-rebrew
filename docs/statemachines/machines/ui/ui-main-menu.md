# Main menu screen

Generated from [`data/ui/ui-main-menu.json`](../../data/ui/ui-main-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

main_Menue fades the screen to black, loads the two menu 3D scenes and the MENU_MAIN_MENU form, adds the buttons and starts one of three music tracks. Its frame loop sends each button click to a sub screen. A sub screen that starts a game requests the close, otherwise the menu is shown again. Teardown fades the music out before the function returns.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-main-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 27 | `d2_DialogCloseRequested, gm_ClientModeFlags` |

Reviewed: a second reader compared every transition with the code.

![Main menu screen](../../svg/ui/ui-main-menu.svg)

```mermaid
stateDiagram-v2
    state "Not in the menu" as s0
    state "Fade to black" as s1
    state "Pick music" as s2
    state "Menu loop" as s3
    state "Close requested" as s4
    state "Wait for music stop" as s5
    state "Menu left" as s6
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: fade-done
    s2 --> s3: [musicEnabled && trackRoll == 0]
    s2 --> s3: [musicEnabled && trackRoll == 1]
    s2 --> s3: [musicEnabled && trackRoll == 2]
    s2 --> s3
    s3 --> s4: click-new-game [subOk]
    s3 --> s3: click-new-game
    s3 --> s4: click-tutorial [subOk]
    s3 --> s3: click-tutorial
    s3 --> s4: click-load-game [subOk]
    s3 --> s3: click-load-game
    s3 --> s4: click-network [subOk]
    s3 --> s3: click-network
    s3 --> s3: click-game-options
    s3 --> s4: click-graphics-options [!saveToolMode && gfxApplyPending]
    s3 --> s3: click-graphics-options [!saveToolMode]
    s3 --> s3: click-sound-options [!saveToolMode]
    s3 --> s3: click-credits
    s3 --> s4: click-quit
    s3 --> s3: click-create-save-ini [saveToolMode]
    s3 --> s3: click-create-save-network [saveToolMode]
    s3 --> s3: click-check-textfile [saveToolMode]
    s3 --> s4: key-escape
    s4 --> s5: loop-end [musicTrack != 0]
    s4 --> s6: loop-end
    s5 --> s6: music-stopped
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not in the menu |  | initial | The main menu is not on screen: the program is starting, in a game or ending. main_Menue is not running. |  |
| Fade to black |  | normal | d2_StartScreenFade with texture BLACK, flags 1. main_RunFrameLoop(0, 0x24087) runs until bit 4 of the fade sprite's first byte is set. |  |
| Pick music |  | choice | Choose one of three menu tracks when music is enabled. |  |
| Menu loop |  | normal | Each frame: d2_UpdateRadioGroup on the nine buttons, optional backdrop reload, click dispatch on d2_CurrentElementId when io_LeftButtonPressed is set, Escape test. |  |
| Close requested |  | normal | d2_DialogCloseRequested is 1. The loop ends when main_RunFrameLoop returns 0. |  |
| Wait for music stop |  | normal | The menu is closing and the game waits until its music has faded out. msx_StopTrack runs on the menu track with the overlay suppressed, then main_RunFrameLoop(0, main_LoopFlags) until byte +0x104 of the track is 0, then Sleep(1000). |  |
| Menu left |  | final | The player has left the main menu to start a game or to quit. msx_SetFadeDuration(5000) is called and the function returns; the caller reads gm_ClientModeFlags and main_QuitRequested. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not in the menu | enter |  | Fade to black | The old picture fades to black before the menu is built. The last key scancode is cleared; d2_DialogCloseRequested, main_QuitRequested and main_ExitGameLoopFlag are not written here. |  | `main_PumpWindowMessages` `io_PopQueuedInputState` `evt_ResetCurrentContextId` `d2_StartScreenFade` | `d2_AddStatusTextButton.c:480` |
| 1 | Fade to black | fade-done |  | Pick music | Behind the black screen the city and player scenes, the menu form and its buttons are set up. Seven buttons always exist; slots 5 and 6 are options for players and save tools for developers. | `clientMode = 0`<br>`menuVisible = 1`<br>`restoreBackdrop = 0` | `d3_SelectSceneContext` `d3_ClearSceneState` `d3_LoadScene` `d3_SetViewport` `d2_ClearScreen` `d2_SetBackdropResource` `d2_LoadForm` `d2_CenterForm` `d2_AddMainMenuButton` `d2_CreateRadioGroup` | `d2_AddStatusTextButton.c:493` |
| 2 | Pick music | automatic | `musicEnabled && trackRoll == 0` | Menu loop | The menu appears with the track Rittersleut. | `musicTrack = 1` | `msx_StartTrack` `d2_ReleaseOverlaySprite` `d2_StartScreenFade` `msx_SetFadeDuration` | `d2_AddStatusTextButton.c:617` |
| 3 | Pick music | automatic | `musicEnabled && trackRoll == 1` | Menu loop | The menu appears with the track MauerUndTor. | `musicTrack = 2` | `msx_StartTrack` `d2_ReleaseOverlaySprite` `d2_StartScreenFade` `msx_SetFadeDuration` | `d2_AddStatusTextButton.c:620` |
| 4 | Pick music | automatic | `musicEnabled && trackRoll == 2` | Menu loop | The menu appears with the track KraeuterUndPhiolen. | `musicTrack = 3` | `msx_StartTrack` `d2_ReleaseOverlaySprite` `d2_StartScreenFade` `msx_SetFadeDuration` | `d2_AddStatusTextButton.c:623` |
| 5 | Pick music | automatic |  | Menu loop | Music is switched off, so the menu appears in silence. With or without music the black cover is replaced by a fade in. |  | `d2_ReleaseOverlaySprite` `d2_StartScreenFade` `msx_SetFadeDuration` | `d2_AddStatusTextButton.c:627` |
| 6 | Menu loop | click-new-game | `subOk` | Close requested | City choice confirmed: set mask 1 of the client mode flags and request the close. The menu stays hidden. | `menuVisible = 0`<br>`clientMode \|= 1`<br>`closeRequested = 1` | `d2_SetSlotVisibility` `d2_ClearBackdropResource` `gm_ResetHistoricalCursors` `d2_StartSinglePlayerChooseCity` | `d2_AddStatusTextButton.c:639` |
| 7 | Menu loop | click-new-game |  | Menu loop | City choice cancelled: the menu is shown again. The backdrop was cleared and is not reloaded on this path. | `menuVisible = 1` | `d2_SetSlotVisibility` `d2_ClearBackdropResource` `gm_ResetHistoricalCursors` `d2_StartSinglePlayerChooseCity` | `d2_AddStatusTextButton.c:648` |
| 8 | Menu loop | click-tutorial | `subOk` | Close requested | Player count 1, player name "Tutorial". | `menuVisible = 0`<br>`clientMode = 0x89`<br>`closeRequested = 1` | `d2_SetSlotVisibility` `d2_ChooseTutorial` `d2_InitDefaultMenueProfile` | `d2_AddStatusTextButton.c:653` |
| 9 | Menu loop | click-tutorial |  | Menu loop | Tutorial choice cancelled: show the menu again. | `menuVisible = 1` | `d2_SetSlotVisibility` `d2_ChooseTutorial` | `d2_AddStatusTextButton.c:662` |
| 10 | Menu loop | click-load-game | `subOk` | Close requested | A save was loaded: request the close. The menu window is made visible again first. | `menuVisible = 1`<br>`closeRequested = 1` | `d2_SetSlotVisibility` `d2_ShowLoadGameMenu` | `d2_AddStatusTextButton.c:699` |
| 11 | Menu loop | click-load-game |  | Menu loop | The player backed out of the load dialog and sees the menu again. | `menuVisible = 1` | `d2_SetSlotVisibility` `d2_ShowLoadGameMenu` | `d2_AddStatusTextButton.c:702` |
| 12 | Menu loop | click-network | `subOk` | Close requested | A network game is ready, so the menu closes for good. | `menuVisible = 0`<br>`closeRequested = 1` | `d2_SetSlotVisibility` `d2_ShowChooseNetworkDialog` | `d2_AddStatusTextButton.c:706` |
| 13 | Menu loop | click-network |  | Menu loop | Network dialog cancelled: the client mode flags are reset to 0. | `menuVisible = 1`<br>`clientMode = 0` | `d2_SetSlotVisibility` `d2_ShowChooseNetworkDialog` | `d2_AddStatusTextButton.c:710` |
| 14 | Menu loop | click-game-options |  | Menu loop | Open the game options dialog, then show the menu again. | `menuVisible = 1` | `d2_SetSlotVisibility` `d2_ShowGameOptions` | `d2_AddStatusTextButton.c:728` |
| 15 | Menu loop | click-graphics-options | `!saveToolMode && gfxApplyPending` | Close requested | A pending graphics change closes the menu so the caller can apply it. | `menuVisible = 1`<br>`restoreBackdrop = 1`<br>`closeRequested = 1` | `d2_SetSlotVisibility` `d2_ShowGraphicsOptions` | `d2_AddStatusTextButton.c:719` |
| 16 | Menu loop | click-graphics-options | `!saveToolMode` | Menu loop | The flag is set here and cleared at the top of the next frame, which reloads backdrop 0x797. | `menuVisible = 1`<br>`restoreBackdrop = 0` | `d2_SetSlotVisibility` `d2_ShowGraphicsOptions` `d2_SetBackdropResource` | `d2_AddStatusTextButton.c:714` |
| 17 | Menu loop | click-sound-options | `!saveToolMode` | Menu loop | Open the sound options dialog, then show the menu again. | `menuVisible = 1` | `d2_SetSlotVisibility` `d2_ShowSoundOptions` | `d2_AddStatusTextButton.c:723` |
| 18 | Menu loop | click-credits |  | Menu loop | With music on, cd2 ZumGutenEnd plays during the credits (fade 1000) and the menu track restarts afterwards. | `menuVisible = 1` | `d2_SetSlotVisibility` `msx_SetFadeDuration` `msx_StartTrack` `d2_ShowCreditsScreen` `msx_StartTrackInternal` | `d2_AddStatusTextButton.c:741` |
| 19 | Menu loop | click-quit |  | Close requested | The player leaves the program, so both the menu and the outer game loop end. | `exitGameLoop = 1`<br>`quit = 1`<br>`closeRequested = 1` |  | `d2_AddStatusTextButton.c:733` |
| 20 | Menu loop | click-create-save-ini | `saveToolMode` | Menu loop | File selector for an INI under main_CitiesDataPath. On a pick the city name is read from section A_ALLGEMEIN, key Stadtname, and main_LoadCitySelectionScene(name, 0) runs. | `menuVisible = 1` | `d2_SetSlotVisibility` `d2_OpenFileSelector` `GetPrivateProfileStringA` `main_LoadCitySelectionScene` | `d2_AddStatusTextButton.c:665` |
| 21 | Menu loop | click-create-save-network | `saveToolMode` | Menu loop | Same with main_LoadCitySelectionScene(name, 1). | `menuVisible = 1` | `d2_SetSlotVisibility` `d2_OpenFileSelector` `GetPrivateProfileStringA` `main_LoadCitySelectionScene` | `d2_AddStatusTextButton.c:681` |
| 22 | Menu loop | click-check-textfile | `saveToolMode` | Menu loop | The text file check runs over the open menu. |  | `d2_ShowAmountDialog` | `d2_AddStatusTextButton.c:738` |
| 23 | Menu loop | key-escape |  | Close requested | Escape requests quit without setting main_ExitGameLoopFlag. | `quit = 1`<br>`closeRequested = 1` |  | `d2_AddStatusTextButton.c:755` |
| 24 | Close requested | loop-end | `musicTrack != 0` | Wait for music stop | The menu screen is taken down and its music starts to fade. |  | `d2_ClearRadioGroup` `d2_DestroyForm` `d2_ClearScreen` `d3_SelectSceneContext` `d3_ClearSceneState` `msx_SetFadeDuration` `msx_StopTrack` | `d2_AddStatusTextButton.c:760` |
| 25 | Close requested | loop-end |  | Menu left | No menu music is playing, so the function returns at once. |  | `d2_ClearRadioGroup` `d2_DestroyForm` `d2_ClearScreen` `d3_SelectSceneContext` `d3_ClearSceneState` `msx_SetFadeDuration` | `d2_AddStatusTextButton.c:777` |
| 26 | Wait for music stop | music-stopped |  | Menu left | The music is silent. After one more second the caller continues with the chosen game or the exit. |  |  | `d2_AddStatusTextButton.c:775` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | main_Menue() | The program start or the end of a game leads to the main menu. |
| `fade-done` | Fade sprite flag 4 set | The screen has become completely black. |
| `click-new-game` | Click New Game (button slot 0) | The player wants to start a new single player game. |
| `click-load-game` | Click Load Game (slot 1) | The player wants to continue a saved game. |
| `click-tutorial` | Click Tutorial (slot 2) | The player wants to play a tutorial. |
| `click-network` | Click Network (slot 3) | The player wants to host or join a network game. |
| `click-game-options` | Click Game Options (slot 4) | The player opens the game options. In save tool mode the Create Save with INI button lies on top of this one and takes the clicks. |
| `click-graphics-options` | Click Graphics Options (slot 5) | The player opens the graphics options. |
| `click-sound-options` | Click Sound Options (slot 6) | The player opens the sound options. |
| `click-credits` | Click Credits (slot 7) | The player wants to see the credits. |
| `click-quit` | Click Quit (slot 8) | The player wants to leave the program. |
| `click-create-save-ini` | Click Create Save with INI (slot 4, save tool mode) | A developer builds a start save from a city INI file. |
| `click-create-save-network` | Click Create Save for Network (slot 5, save tool mode) | A developer builds a start save for network games from a city INI file. |
| `click-check-textfile` | Click Check Textfile (slot 6, save tool mode) | A developer checks the text file. |
| `key-escape` | Escape (scancode 1) | The player presses Escape in the menu. |
| `loop-end` | main_RunFrameLoop returns 0 | The menu frame loop has handled the close request. |
| `music-stopped` | Music track byte +0x104 is 0 | The menu track has faded out completely. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `saveToolMode` | input | bool | 0 |  | Global at 0x774814 (GOLDDETL 0x71d934). When set the menu shows three developer buttons in place of the graphics and sound options. |
| `musicEnabled` | input | bool | 1 |  | msx_MusicEnabled. |
| `trackRoll` | input | int | 0 | 0 = cd1 Rittersleut, 1 = cd1 MauerUndTor, 2 = cd2 KraeuterUndPhiolen | rand() % 3 for the menu music. |
| `subOk` | input | bool | 1 |  | Return value of the sub screen opened by the clicked button (city choice, tutorial choice, load game, network dialog, file selector). |
| `gfxApplyPending` | input | bool | 0 |  | main_PendingGfxApply after the graphics options dialog. |
| `menuVisible` | internal | bool | 0 |  | Visibility of the menu window, switched with d2_SetSlotVisibility around each sub screen. |
| `restoreBackdrop` | internal | bool | 0 |  | Local flag. Set after the graphics options so the next frame reloads backdrop 0x797. |
| `musicTrack` | output | int | 0 | 0 = none, 1 = cd1 Rittersleut, 2 = cd1 MauerUndTor, 3 = cd2 KraeuterUndPhiolen | Track started into main_MenuMusicTrack. |
| `clientMode` | output | int | 0 |  | gm_ClientModeFlags. 0 at menu start, mask 1 for a new single player game, 0x89 for the tutorial. |
| `closeRequested` | output | bool | 0 |  | d2_DialogCloseRequested. |
| `quit` | output | bool | 0 |  | main_QuitRequested. |
| `exitGameLoop` | output | bool | 0 |  | main_ExitGameLoopFlag. Set by the Quit button only, not by Escape. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_Menue` | C source | RELOC | GOLDTL `0x0053a400` | [`d2_AddStatusTextButton.c`](../../../../src/Develop/Units/d2.v1/d2_AddStatusTextButton.c) |

## Notes

- The teardown test reads main_MenuMusicTrack, not the local roll. With music disabled the global keeps whatever value it had before the call. The model treats it as 0 in that case.
- The click tests run in a fixed if/else order: New Game, Tutorial, Create Save with INI, Create Save for Network, Load Game, Network, Graphics Options, Sound Options, Game Options, Quit, Check Textfile, Credits. Button ids that were not created stay -1 and never match because the dispatch requires d2_CurrentElementId != -1.
- In save tool mode the Game Options button (slot 4) is still created first and the Create Save with INI button is added on the same slot. The radio group then lists New Game, Load Game, Tutorial, Network, Game Options, both Create Save buttons, Credits and Quit, so Check Textfile is clickable but not in the group. d2_AddMainMenuButton (GOLDTL 0x0053a3a0, RELOC) places slot n at x 0x20, y n * 0x2b + 10 with resource 0xbf and width 0x12c, so the two slot 4 buttons occupy exactly the same rectangle. The later Create Save with INI button is on top: d2_AddWindowTextButton (0x00468df0) allocates through d2_AllocateElement (above the highest used z-order entry) and d2_AddWindowChild then calls d2_InsertControlAfterWindow (0x00465efb), which places it right after the window's last child in d2_ZOrderStack. d2_RenderAllElements draws the stack from index 0 upward and d2_HitTestGui tests it from 0x2ff downward, so Create Save with INI hides Game Options and takes the clicks on that rectangle.
- Button labels come from text pointers at fixed addresses (GOLDTL 0x14ac4ac and others, GOLDDETL 0x145140c and others). The C body covers GOLDTL (0x0053a400) and GOLDDETL (0x00521c00); functions.tsv also lists GOLD main_Menue at 0x005338c0 as SIZE_MISMATCH under d2_AddStatusTextButton.c, which was not compared here.

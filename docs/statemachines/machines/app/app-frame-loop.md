# Frame loop body (main_RunFrameLoop)

Generated from [`data/app/app-frame-loop.json`](../../data/app/app-frame-loop.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md)

One call of main_RunFrameLoop(handler, flags) is one frame of the client. Every modal loop in the game (world HUD, dialogs, fades, loading) calls it with its own flag word. The phases always run in the same order; the flag bits and the modal overlay counter decide which ones do work. The return value tells the caller whether its loop may continue.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-frame-loop)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 14 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Frame loop body (main_RunFrameLoop)](../../svg/app/app-frame-loop.svg)

```mermaid
stateDiagram-v2
    state "Pump messages and queued input" as s0
    state "Handler stack" as s1
    state "Queued actions and commands" as s2
    state "Modal overlay count" as s3
    state "Render 3D scene" as s4
    state "Characters, weather, audio" as s5
    state "Hover and click picking" as s6
    state "Draw 2D layer" as s7
    state "Poll mouse" as s8
    state "Present" as s9
    state "Keys and HUD buttons" as s10
    state "Round end and mission checks" as s11
    state "Pending saves" as s12
    state "Return result" as s13
    [*] --> s0
    s0 --> s1: step
    s1 --> s2: step
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s5: step
    s5 --> s6: step
    s6 --> s7: step
    s7 --> s8: step
    s8 --> s9: step
    s9 --> s10: [modal == 0 && (flags & 0x80)]
    s9 --> s10
    s10 --> s11: step
    s11 --> s12: step
    s12 --> s13: step
    s13 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Pump messages and queued input |  | initial | The frame starts by taking in what Windows and the player did since the last one. main_LoopFlags = flags, then main_PumpWindowMessages and io_PopQueuedInputState. A new handler also clears the input state, so an old click does not reach a new window. A local player whose character is dead and who is in a kind 8 cutscene is taken back to the base depth, which closes all open windows, and sees banner txt_TextEntries[0x89]. | [Per-frame input polling order](app-io-input-frame-poll.md) |
| Handler stack |  | normal | Registers or confirms handler_fn and applies pending close requests. | [Frame handler stack and loop unwinding](app-frame-handler-stack.md) |
| Queued actions and commands |  | normal | Bit 0x1 and no exit: he_RunQueuedActions, offline game time request, cut_UpdateCutscenes. Bit 0x20000: flush, poll and execute the command queue when gm_GameTicks passed cm_NextLocalTickDeadline, next deadline 7 ticks later. |  |
| Modal overlay count |  | normal | Decides whether this frame may draw at all. A closing loop or a half-entered building blocks drawing. | [Scene overlay modal counter](app-modal-overlay-counter.md) |
| Render 3D scene |  | normal | Only when the modal count is 0, bit 0x40 is set and main_RenderSceneLayerFlag is set. |  |
| Characters, weather, audio |  | normal | Context characters, building scene scripts and worker slots, ch_Update, weather wave, cannon projectiles, hourly weather blend, ambient audio, voice queue, lightning, rain lines, selection box, sound sources. |  |
| Hover and click picking |  | normal | The game finds out what is under the cursor in the 3D scene and what the player clicked. Calls sv_UpdateSceneHover (not in alternate selection mode, bit 0x8000), then sv_HandleObjects (bit 0x10) and sv_UpdateObjectSelection (bit 0x20). The last two, and the tooltip and hover reset done without bit 0x10, are skipped while the player drags with the right button, that is while the right-drag latch (symbol io_MiddleButtonHeld) is set. | [Scene hover target and cursor (sv_UpdateSceneHover)](app-sv-scene-hover.md) |
| Draw 2D layer |  | normal | Town view refresh, d2_RenderAllElements, hover labels, camera arrows, mouse tooltip, status banner, quad flush. |  |
| Poll mouse |  | normal | The mouse movement and clicks since the last poll are read for the coming frames and the view centre is updated. Calls io_PollMouseInput and d2_UpdateViewportCenter. | [DirectInput mouse event dispatch](app-io-mouse-event-dispatch.md) |
| Present |  | choice | Decides whether the finished frame is shown on screen. |  |
| Keys and HUD buttons |  | normal | Also app-hud-button-dispatch for the HUD buttons. | [Frame loop key dispatch](app-frame-hotkeys.md) |
| Round end and mission checks |  | normal | The game checks whether the day is over and whether the active mission has ended. main_FrameCounter goes up by one, then the round end request is tested and the mission turn end dialog is shown when a mission is active. | [Round end request flag](app-round-end-request.md) |
| Pending saves |  | normal | Save requests that had to wait for a safe moment are carried out here. | [Deferred save requests in the frame loop](app-pending-save.md) |
| Return result |  | final | d2_SceneOverlayModalCount is decremented if positive. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Pump messages and queued input | step |  | Handler stack | Windows messages and the oldest queued mouse snapshot are taken in, so the frame works on fresh input. |  | `main_PumpWindowMessages` `io_PopQueuedInputState` `io_ClearInputState` `cut_FindCutsceneById` `d2_ShowStatusBanner` `d2_ProcessMouseInput` `d2_UpdateBuildingCameraAndUi` | `main_RunFrameLoop.c:237` |
| 1 | Handler stack | step |  | Queued actions and commands | The handler stack decided whether the calling loop may continue. | `result = handler_ok` |  | `main_RunFrameLoop.c:286` |
| 2 | Queued actions and commands | step |  | Modal overlay count | Game logic that must run every frame has run: queued character actions, cutscenes and network commands. |  | `d2_UpdateActionPopupFocus` `he_RunQueuedActions` `cm_RequestUpdateGameTime` `cut_UpdateCutscenes` `cm_FlushCommandQueue` `cm_PollCommandQueue` `cm_ExecCommand` | `main_RunFrameLoop.c:321` |
| 3 | Modal overlay count | step |  | Render 3D scene | The draw permission for this frame is fixed. | `modal = minimized ? 1 : modal`<br>`modal += (result == 0 \|\| inside_building) ? 1 : 0` | `ProcessActiveContexts` | `main_RunFrameLoop.c:346` |
| 4 | Render 3D scene | step |  | Characters, weather, audio | The town or interior was rendered, unless drawing is blocked. | `scene_drawn = modal == 0 && (flags & 0x40) != 0` | `d3_UpdateDaylightPhase` `d3_UpdateFrustumCellVisibility` `d3_UpdateCameraAnimAndSunRays` `d3_RenderDefaultFrame` | `main_RunFrameLoop.c:352` |
| 5 | Characters, weather, audio | step |  | Hover and click picking | Characters moved, weather and sound were updated. |  | `ch_CollectContextCharacters` `d3_UpdateBuildingSceneScripts` `d2_UpdateBuildingWorkerSlots` `ch_UpdatePendingPositions` `ch_Update` `ch_UpdateCharacterObjectPositions` `gm_UpdateWeatherWave` `d3_UpdateCannonProjectiles` `d3_UpdateWeatherAndSkyBlend` `gm_UpdateAmbientAudio` `d3snd_UpdateVoiceQueue` `msx_StopOutdoorTrackOnSeason` `d3snd_UpdateRainSoundTier` `d3_UpdateLightningAndThunder` `d3_RenderRainLines` `d3_UpdateSelectionBoxCharacters` `d3_UpdateCharacterBoxSelection` `d3_DrawSelectionBox` `d3snd_UpdateSoundSources` `d3snd_UpdateAmbientSources` `sb_UpdateVoices` | `main_RunFrameLoop.c:371` |
| 6 | Hover and click picking | step |  | Draw 2D layer | The object under the mouse was determined and clicks on the scene were handled. | `picked = !close_req && (flags & 0x100000) == 0` | `sv_UpdateSceneHover` `d2_SetMouseTooltip` `d2_SetOverlayAnimation` `sv_HandleObjects` `sv_UpdateObjectSelection` `d2_UpdateHoverTooltip` `d2_UpdateSceneTooltip` | `main_RunFrameLoop.c:454` |
| 7 | Draw 2D layer | step |  | Poll mouse | With a positive modal count or without bit 0x80 nothing is drawn; d2_SweepFadeOverlays runs instead when inside a building. |  | `d2_RefreshTownView` `d2_RenderAllElements` `d2_DrawElapsedTimer` `d2_RenderHoverTooltips` `d2_DrawBuildingUpgradeLabels` `d2_DrawBuildingItemLabels` `d2_DrawCameraPanArrows` `d2_DrawCameraScrollArrows` `d2_DrawMouseTooltip` `d2_DrawStatusBannerText` `d2_UpdateMouseCursorOffset` `d2_FlushQueuedQuads` `d2_ResetDrawState` `d2_SweepFadeOverlays` | `main_RunFrameLoop.c:543` |
| 8 | Poll mouse | step |  | Present | New mouse movement and button events were read from DirectInput for the next frame. |  | `io_PollMouseInput` `d2_UpdateViewportCenter` | `main_RunFrameLoop.c:592` |
| 9 | Present | automatic | `modal == 0 && (flags & 0x80)` | Keys and HUD buttons | The frame is complete and is shown to the player. | `presented = 1` | `d3_PresentFrame` | `main_RunFrameLoop.c:599` |
| 10 | Present | automatic |  | Keys and HUD buttons | Drawing was blocked or not requested, so the screen keeps its old picture. | `presented = 0` |  | `main_RunFrameLoop.c:598` |
| 11 | Keys and HUD buttons | step |  | Round end and mission checks | Keyboard shortcuts and HUD button clicks were handled. | `hotkeys_ran = (flags & 0x2000) != 0 && (flags & 0x100000) == 0` | `d2_RunPauseOptionsMenu` `d2_UpdateQuickChatOverlay` `d2_RunChatConsole` `main_RunAdvanceGameDialog` `d2_PauseGameLoop` `main_HandleHotkeyAction` `main_ProcessGameHotkeys` | `main_RunFrameLoop.c:602` |
| 12 | Round end and mission checks | step |  | Pending saves | The frame counter went up and the checks for round end and mission end ran. |  | `tb_SetCallbackPaused` `d2_RunMessageBox` `main_ExitToFrameHandler` `d2_HandleMissionTurnEnd` | `main_RunFrameLoop.c:705` |
| 13 | Pending saves | step |  | Return result | Pending saves were written and the caller learns whether its loop goes on. | `modal = modal > 0 ? modal - 1 : 0` | `ls_SaveNetworkGame` `cm_SaveGameAndWait` | `main_RunFrameLoop.c:734` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | Next phase | The current phase of the frame is complete and the next phase of the same frame starts. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `flags` | input | int | 131079 |  | Second argument, also stored in main_LoopFlags (0x7e46ac). Bits: 0x1 run queued actions and cutscenes, 0x4 d2_ProcessMouseInput, 0x8 camera scroll arrows, 0x10 click handling (sv_HandleObjects), 0x20 person selection, 0x40 render the 3D scene, 0x80 draw and present the 2D layer, 0x100 building camera, HUD and town view, 0x200 ProcessActiveContexts, 0x400 scene tooltip, 0x1000 hover labels and mouse tooltip, 0x2000 keyboard hotkeys and HUD buttons, 0x4000 weather, 0x8000 alternate selection mode, 0x10000 suppress round end, cutscenes and daylight, 0x20000 pump the command queue every 7 ticks, 0x40000 daylight phase and outdoor music, 0x80000 camera pan arrows, 0x100000 no hover, picking or hotkeys, 0x200000 hold pending saves. |
| `handler_ok` | input | bool | 1 |  | Result of the handler stack phase (see app-frame-handler-stack). |
| `inside_building` | input | bool | 0 |  | d2_InsideBuildingActive. |
| `minimized` | input | bool | 0 |  | main_WindowMinimized. |
| `close_req` | input | bool | 0 |  | d2_DialogCloseRequested != 0. |
| `modal` | internal | int | 0 |  | d2_SceneOverlayModalCount (0x774670). |
| `scene_drawn` | output | bool | 0 |  | The 3D scene was rendered this frame. |
| `presented` | output | bool | 0 |  | The 2D layer was drawn and d3_PresentFrame was called. |
| `picked` | output | bool | 0 |  | Hover and click picking ran. |
| `hotkeys_ran` | output | bool | 0 |  | HUD hotkeys and buttons were evaluated. |
| `result` | output | int | 1 |  | Return value: 1 continue, 0 the caller must leave its loop. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_RunFrameLoop` | C source | RELOC | GOLDTL `0x005373e0` | [`main_RunFrameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunFrameLoop.c) |

## Sub-machines

- [Deferred save requests in the frame loop](app-pending-save.md): Two save requests are parked until a frame runs without flag 0x200000 in main_LoopFlags. A nonempty title in g_774988 with cm_SaveRequestSlot triggers ls_SaveNetworkGame; a positive main_FrameCountdownTicks triggers cm_SaveGameAndWait once per frame.
- [Frame handler stack and loop unwinding](app-frame-handler-stack.md): Every modal loop passes its own function address to main_RunFrameLoop. The addresses are kept on a stack (main_FrameHandlerStack, 8 bytes per level, depth main_FrameLoopDepth). d2_DialogCloseRequested holds the number of levels that must still unwind: while it is positive each frame call from the top handler pops one level and returns 0, so that loop ends.
- [Frame loop key dispatch](app-frame-hotkeys.md): Routes io_LastKeyScancode (a DirectInput scan code) to its handler at the end of a frame. The keys are spread over main_RunFrameLoop, main_HandleHotkeyAction and main_ProcessGameHotkeys; several handlers can match in one frame, the machine shows them one at a time.
- [Round end request flag](app-round-end-request.md): main_RoundEndRequested (0x774960) latches the end of the playable part of a round. The frame loop sets it when the clock reaches 23:00 offline, when the server announced the round end, or when the player ends the round with the End key or the HUD clock. While set, the world HUD loop is told to close. main_RunGameLoop clears it before the next world HUD loop.
- [Scene click handling (sv_HandleObjects)](app-sv-click-target.md): Runs once per frame when the loop allows clicks (flag 0x10). A left click inside the 3D view on the hovered object is turned into one of several reactions: fly the camera to a spot, select a character, focus a building or an item, or drop the selection. The same path is taken without a click when the player has just entered a building and its entrance object must be activated.
- [Scene hover target and cursor (sv_UpdateSceneHover)](app-sv-scene-hover.md): Each frame the object under the mouse in the 3D view is found and classified by its kind byte (+0x4b): 1 Objekt (item or fitting), 2 Gebaeude (building), 3 character. The result fills the hover pointers used by click handling, the tooltip text and the cursor shape (d2_CursorStateId).
- [Scene overlay modal counter](app-modal-overlay-counter.md): d2_SceneOverlayModalCount (0x774670) blocks 3D rendering and the 2D present while it is positive. Each frame adds one when the handler result is 0 or the player is inside a building, and subtracts one at the end, so a frame that would show a half-built scene is skipped. Loaders set it higher to skip several frames.
- [Selected people, selection box and move orders](app-sv-person-selection.md): Keeps the set of selected characters inside a building (selected flag per entity slot, sv_SelectedPersonCount) and turns clicks into orders for them: walk to a floor point, use a gate, or redirect a Streife (patrol). A left drag pulls a selection box. A right click clears the selection. The count is rebuilt from the slot flags every frame.
- [World HUD button dispatch](app-hud-button-dispatch.md): When a HUD control was activated (d2_DialogButtonAction != -1) the frame loop compares d2_CurrentElementId with the seven HUD button ids and opens the matching dialog. A player whose character is dead gets a status banner instead.

## Notes

- Addresses: GOLD 0x005309d0, GOLDDE 0x005309a0, GOLDTL 0x005373e0 and GOLDDETL 0x0051ed60. main_RunFrameLoop.c holds one body with small REBREW_GOLD branches.
- hotkeys_ran also needs d2_HudThemeResourceId != -1 and main_FrameLoopDepth == main_BaseFrameLoopDepth (line 526); the simulator output shows the flag part only.
- The mission overlay check at line 592 runs d2_HandleMissionTurnEnd(0x65fff) once per frame while gm_ActiveMissionEntityId != -1 in the world HUD, guarded against re-entry by main_HudOverlayTriggered.

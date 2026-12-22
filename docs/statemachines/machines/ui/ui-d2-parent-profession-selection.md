# Parent profession selection scene

Generated from [`data/ui/ui-d2-parent-profession-selection.json`](../../data/ui/ui-d2-parent-profession-selection.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

3D chooser in the new game chain where the player picks the father's and then the mother's profession by clicking one of nine figures. The picks are stored in slots 4 and 5 of the table at 0x7e1fc0. With both slots filled it runs the talent, profession and character model dialogs. Returns 1 when that chain succeeds, else 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-parent-profession-selection)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 9 | 20 | `i (edi): first slot of 0x7e1fc0[4..5] that is -1, or 6` |

Reviewed: a second reader compared every transition with the code.

![Parent profession selection scene](../../svg/ui/ui-d2-parent-profession-selection.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Scene setup" as s1
    state "4 Pick father" as s2
    state "5 Pick mother" as s3
    state "6 Talent and profession dialogs" as s4
    state "6 Chain not finished" as s5
    state "Close requested" as s6
    state "Fade to black" as s7
    state "Cleanup and return" as s8
    [*] --> s0
    s0 --> s1: enter
    s1 --> s8: [!first_frame_ok]
    s1 --> s2
    s2 --> s3: click-figure [(figure == 0 || figure == 2 || figure == 4 || f…]
    s2 --> s2: click-figure
    s3 --> s4: click-figure [(figure == 1 || figure == 3 || figure == 6 || f…]
    s3 --> s3: click-figure
    s5 --> s5: click-figure [(figure == 0 || figure == 2 || figure == 4 || f…]
    s2 --> s6: right-click
    s3 --> s6: right-click
    s5 --> s6: right-click
    s4 --> s6: [!talent_ok]
    s4 --> s6: [profession_ok && model_ok]
    s4 --> s5
    s5 --> s4: frame
    s2 --> s2: frame
    s3 --> s3: frame
    s6 --> s7: frame [ret == 1]
    s6 --> s8: frame
    s7 --> s8: fade-done
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen and the function has not been called. |  |
| Scene setup |  | choice | The scene for choosing the parents is prepared: nine figures stand for the professions a parent can have. Clears the slot table (0x2c bytes zero, first 0x18 bytes -1), selects scene context 1, creates nine figures with ch_CreateCharacterAtSceneObject, loads the header form (0x6a3dd4), starts the sky layer and lighting preset 4, destroys the previous form (0x6a37f8) when present. |  |
| 4 Pick father | `4` | normal | The player is asked to choose the father's profession by clicking one of the male figures. Header text 0x1ae6 with 0x1aee. Camera moves to the pose at camera +0xe4. Only the five male figures are accepted. |  |
| 5 Pick mother | `5` | normal | The player is asked to choose the mother's profession by clicking one of the female figures. Header text 0x1ae6 with 0x1aef. Camera moves to the pose at camera +0xfc. Only the four female figures are accepted. |  |
| 6 Talent and profession dialogs | `6` | choice | Both parents are chosen. The player now goes through the talent, profession and character model dialogs. Hides the form, moves the camera to the pose at +0x114 and runs the dialog chain. |  |
| 6 Chain not finished | `6` | normal | The player backed out of the profession or model dialog, so the scene is shown again before the talent dialog reopens. The talent dialog succeeded but the profession or model dialog did not. The form is visible again and the chain runs again on the next frame. |  |
| Close requested |  | normal | The chooser is ending, either finished or cancelled. Waits for main_RunFrameLoop to return 0. |  |
| Fade to black |  | normal | The character is complete and the screen fades to black before the game goes on. d2_StartScreenFade(0, 0, width, height, BLACK, 0x5a, 1), then main_RunFrameLoop(0, 0xc6) until sprite byte 0 has bit 4. |  |
| Cleanup and return |  | final | The figures, the header and the scene effects are removed and the caller learns whether a character was completed. Destroys the nine figures and the form, stops the script recorded on entry (evt_LastGfxScriptId), frees scene field +0xb0, destroys the sky layer, frees the camera animation and the fade sprite. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Scene setup | The new game setup reaches the step where the player chooses the parents' professions. | `ret = 0`<br>`father_mode = -1`<br>`mother_mode = -1`<br>`close_requested = 0` | `d3_ClearSceneObjectCache` `d2_ClearStatusTextSlots` `d3_SelectSceneContext` `ch_CreateCharacterAtSceneObject` `d2_LoadForm` `d2_CenterForm` `d3_InitSkyLayer` `d3_BlendSceneLightingPreset` | `0x0053c6fc` |
| 1 | Scene setup | automatic | `!first_frame_ok` | Cleanup and return | The frame loop ended before the scene could be shown, so everything is torn down again. |  |  | `0x0053c886` |
| 2 | Scene setup | automatic |  | 4 Pick father | The scene is shown and the camera turns to the father's side. |  | `d2_SetForm` `io_AppendText` `d3_FreeObjectAnimation` `d3_AnimateObjectTransform` | `0x0053c8b0` |
| 3 | 4 Pick father | click-figure | `(figure == 0 \|\| figure == 2 \|\| figure == 4 \|\| figure == 5 \|\| figure == 7)` | 5 Pick mother | The player clicks a male figure; that profession becomes the father's and the figure walks to the father's place. Writes the mode into slot 4 and 4 into figure field +0x23c. The figure walks to dummy_VATER. | `father_mode = figure < 2 ? 2 : figure < 4 ? 1 : figure == 4 ? 3 : figure < 7 ? 0 : 4` | `d3_FindSceneObject` `ch_QueueWalkToDummyRotate` | `0x0053ca94` |
| 4 | 4 Pick father | click-figure |  | 4 Pick father | The player clicks a female figure while the father is being chosen; it is not accepted. A female figure only sets the redraw flag. |  |  | `0x0053c9d1` |
| 5 | 5 Pick mother | click-figure | `(figure == 1 \|\| figure == 3 \|\| figure == 6 \|\| figure == 8)` | 6 Talent and profession dialogs | The player clicks a female figure; that profession becomes the mother's and the figure walks to the mother's place. Writes the mode into slot 5. The figure walks to dummy_MUTTER. The next frame finds no free slot, so i becomes 6. | `mother_mode = figure < 2 ? 2 : figure < 4 ? 1 : figure == 4 ? 3 : figure < 7 ? 0 : 4` | `d3_FindSceneObject` `ch_QueueWalkToDummyRotate` | `0x0053ca94` |
| 6 | 5 Pick mother | click-figure |  | 5 Pick mother | The player clicks a figure that cannot be the mother; it is not accepted. A male figure, or the figure already used as father, only sets the redraw flag. |  |  | `0x0053c9d1` |
| 7 | 6 Chain not finished | click-figure | `(figure == 0 \|\| figure == 2 \|\| figure == 4 \|\| figure == 5 \|\| figure == 7)` | 6 Chain not finished | After backing out of a later dialog the player clicks a male figure that is still free (+0x23c is -1). With i at 6 the parity test treats it as a father pick: slot 4 is overwritten with its profession and it walks to dummy_VATER, while the old father figure stays there. The chain is skipped for this frame and runs again on the next one. | `father_mode = figure < 2 ? 2 : figure < 4 ? 1 : figure == 4 ? 3 : figure < 7 ? 0 : 4` | `d3_FindSceneObject` `ch_QueueWalkToDummyRotate` | `0x0053ca82` |
| 8 | 4 Pick father | right-click |  | Close requested | The player cancels with the right mouse button while choosing the father. | `close_requested = 1` |  | `0x0053c9ac` |
| 9 | 5 Pick mother | right-click |  | Close requested | The player cancels with the right mouse button while choosing the mother. | `close_requested = 1` |  | `0x0053c9ac` |
| 10 | 6 Chain not finished | right-click |  | Close requested | The player cancels with the right mouse button after backing out of a later dialog. The chain still runs once more in the same frame. That run is not modeled. | `close_requested = 1` |  | `0x0053c9ac` |
| 11 | 6 Talent and profession dialogs | automatic | `!talent_ok` | Close requested | The player cancelled the talent dialog, so the whole chooser ends without a character. | `close_requested = 1`<br>`ret = 0` | `d2_RunChooseTalentDialog` `d2_SetFormVisibility` | `0x0053cb5c` |
| 12 | 6 Talent and profession dialogs | automatic | `profession_ok && model_ok` | Close requested | The player finished talents, profession and character model; the character is complete. | `close_requested = 1`<br>`ret = 1` | `d2_RunChooseTalentDialog` `d2_ShowChooseProfessionDialog` `d2_ChooseCharacterModel` | `0x0053cb51` |
| 13 | 6 Talent and profession dialogs | automatic |  | 6 Chain not finished | The player backed out of the profession or model dialog; the scene is shown again and the talent dialog will reopen. |  | `d2_RunChooseTalentDialog` `d2_ShowChooseProfessionDialog` `d2_ChooseCharacterModel` `d2_SetFormVisibility` | `0x0053cb75` |
| 14 | 6 Chain not finished | frame |  | 6 Talent and profession dialogs | With both parents chosen the dialog chain starts again. |  |  | `0x0053cac5` |
| 15 | 4 Pick father | frame |  | 4 Pick father | The player has not chosen the father yet; the scene stays on screen. |  |  | `0x0053cb87` |
| 16 | 5 Pick mother | frame |  | 5 Pick mother | The player has not chosen the mother yet; the scene stays on screen. |  |  | `0x0053cb87` |
| 17 | Close requested | frame | `ret == 1` | Fade to black | The character is complete, so the screen starts fading to black. |  | `d2_StartScreenFade` | `0x0053cbb7` |
| 18 | Close requested | frame |  | Cleanup and return | The chooser was cancelled, so it is torn down without a fade. |  | `ch_DestroyCharacter` `d2_DestroyForm` `evt_RequestScriptExit` `evt_WaitForScriptExit` `d3_DestroySkyLayer` | `0x0053cb87` |
| 19 | Fade to black | fade-done |  | Cleanup and return | The screen is black; the scene is torn down and success is reported. |  | `ch_DestroyCharacter` `d2_DestroyForm` `evt_RequestScriptExit` `evt_WaitForScriptExit` `d3_DestroySkyLayer` `d2_ReleaseOverlaySprite` | `0x0053cbc1` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunParentProfessionSelection() | The game calls the function and the screen or dialog opens. |
| `click-figure` | Click on a figure | The player clicks one of the nine profession figures in the scene. sv_ClickedObjekt (0x7746a0) is set and its field +0x204 holds a figure. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |
| `frame` | main_RunFrameLoop returns | One pass of the game's frame loop has finished: input was read and the screen drawn. The loop reports whether the dialog should stay open. |
| `fade-done` | Fade sprite flag bit 4 set | The fade to black has finished. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `first_frame_ok` | input | bool | 1 |  | The first main_RunFrameLoop(fn, 0x12d6) call returned nonzero. |
| `figure` | input | int | 0 | 0 = NACHT_UND_NEBEL_MANN, 1 = NACHT_UND_NEBEL_FRAU, 2 = HANDWERKSKUNST_MANN, 3 = HANDWERKSKUNST_FRAU, 4 = KAMPF_MANN, 5 = VERHANDELN_MANN, 6 = VERHANDELN_FRAU, 7 = RHETORIK_MANN, 8 = RHETORIK_FRAU | Clicked figure (sv_ClickedObjekt field +0x204). |
| `talent_ok` | input | bool | 1 |  | d2_RunChooseTalentDialog() returned nonzero. |
| `profession_ok` | input | bool | 1 |  | d2_ShowChooseProfessionDialog(0xc6) returned nonzero. |
| `model_ok` | input | bool | 1 |  | d2_ChooseCharacterModel(d2_PlayerProfession) returned nonzero. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested (0x774654). |
| `father_mode` | output | int | -1 | 0 = Verhandeln, 1 = Handwerkskunst, 2 = Nacht und Nebel, 3 = Kampf, 4 = Rhetorik, -1 = empty | Slot 4 of 0x7e1fc0. |
| `mother_mode` | output | int | -1 | 0 = Verhandeln, 1 = Handwerkskunst, 2 = Nacht und Nebel, 4 = Rhetorik, -1 = empty | Slot 5 of 0x7e1fc0. |
| `ret` | output | bool | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunParentProfessionSelection` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0053c560` | [`d2_RunParentProfessionSelection.c`](../../../../src/Develop/Units/d2.v1/d2_RunParentProfessionSelection.c) |

## Notes

- GOLDTL 0x0053c560 and GOLDDETL 0x00523d60 are SIZE_MISMATCH. All transitions were read from the GOLDTL listing.
- Mode values per figure: Nacht und Nebel 2, Handwerkskunst 1, Kampf 3, Verhandeln 0, Rhetorik 4. There is no female Kampf figure.
- The slot index is found by scanning slots 4 and 5 for -1 whenever the redraw flag is set (0x0053c8b0). A female figure is checked only while i is 5, a male figure whenever i is even, so with both slots filled (i = 6) a click on a free male figure replaces the father's profession (0x0053ca36-0x0053ca87). The mother's pick cannot be changed.
- In chain-retry no slot is free, so every frame runs the dialog chain again until it succeeds or the talent dialog is cancelled.
- Exit condition, from main_RunFrameLoop (GOLDTL 0x005373e0, RELOC; main_RunFrameLoop.c:292-324): when d2_DialogCloseRequested is nonzero and the handler passed in is the one on top of the handler stack, the call decrements d2_DialogCloseRequested, pops the handler and returns 0. So the call after the close request ends the loop. A death cutscene of the local player can also set d2_DialogCloseRequested to the number of nested loops (line 240), which closes this dialog without a button.
- The four grandparent dummy names in the local table (slots 0 to 3) are never used by this function.

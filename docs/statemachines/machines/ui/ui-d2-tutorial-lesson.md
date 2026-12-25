# Tutorial lesson sequencer

Generated from [`data/ui/ui-d2-tutorial-lesson.json`](../../data/ui/ui-d2-tutorial-lesson.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [New game, mission and network screens](map-ui-session.md)

Walks the linked list of tutorial lessons. Each lesson shows a page with a voice line, waits for the player to confirm it, then either waits for the player to perform the taught action, plays a chain of cue boxes, or just lingers before the next lesson. d2_StepTutorialStateMachine runs once per frame while the tutorial is active. Input handlers and per lesson callbacks write the same state word from outside.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-tutorial-lesson)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 15 | 52 | `d2_TutorialState[0]` |

Reviewed: a second reader compared every transition with the code.

![Tutorial lesson sequencer](../../svg/ui/ui-d2-tutorial-lesson.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Tutorial inactive" as s0
    state "1 Show lesson page" as s1
    state "2 Page open, wait for confirm" as s2
    state "3 Page reopened" as s3
    state "Return to saved state" as s4
    state "Lesson defined next state" as s5
    state "4 Wait for the player's action" as s6
    state "5 Start cue boxes" as s7
    state "6 Cue boxes" as s8
    state "7 Cue boxes finished" as s9
    state "9 Action in progress" as s10
    state "10 Completion countdown" as s11
    state "11 Linger" as s12
    state "12 Advance to next lesson" as s13
    state "1 with no lesson" as s14
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: start
    s0 --> s0: step
    any_state --> s0: shutdown
    s14 --> s14: step
    s2 --> s4: step [!popup_focused]
    s2 --> s4: step [can_run && page_confirmed]
    s2 --> s2: step
    s3 --> s4: step [!popup_focused]
    s3 --> s4: step [can_run && page_confirmed]
    s3 --> s3: step
    s4 --> s1: [resume == 1]
    s4 --> s6: [resume == 4]
    s4 --> s8: [resume == 6]
    s4 --> s9: [resume == 7]
    s4 --> s10: [resume == 9]
    s4 --> s11: [resume == 10]
    s4 --> s12: [resume == 11]
    s4 --> s13: [resume == 12]
    s4 --> s7: [resume == 5]
    s5 --> s11: [next_state == 10]
    s5 --> s12
    any_state --> s3: step [popup_focused && can_run]
    s1 --> s2: step [can_run && !popup_focused]
    s6 --> s5: step [can_run && !popup_focused && node_kind != 2 && …]
    s6 --> s6: step [can_run && !popup_focused && input_is_timer]
    s6 --> s6: step [can_run && !popup_focused]
    s6 --> s7: input-press [node_kind == 2 && mode == 1]
    s6 --> s10: input-press [node_kind == 2 && mode == 3]
    s6 --> s5: input-press [node_kind != 2]
    s6 --> s12: input-release [node_kind != 2]
    s6 --> s12: lesson-event-done
    s7 --> s8: step [can_run && !popup_focused && cue_count ＞ 0]
    s7 --> s9: step [can_run && !popup_focused]
    s8 --> s8: step [can_run && !popup_focused && cue_clicked && cue…]
    s8 --> s9: step [can_run && !popup_focused && cue_clicked]
    s8 --> s8: step [can_run && !popup_focused]
    s9 --> s10: step [can_run && !popup_focused && has_alt_input]
    s9 --> s11: step [can_run && !popup_focused]
    s10 --> s10: step [can_run && !popup_focused]
    s10 --> s11: alt-input [node_kind == 2 && mode == 3]
    s10 --> s6: input-release [node_kind == 2]
    s11 --> s12: step [can_run && !popup_focused && timer_elapsed]
    s11 --> s11: step [can_run && !popup_focused && !banner_shown && h…]
    s11 --> s11: step [can_run && !popup_focused]
    s11 --> s12: input-release [node_kind == 2 && mode == 3]
    s11 --> s12: input-release [node_kind != 2]
    s11 --> s5: input-press [node_kind != 2]
    s12 --> s13: step [can_run && !popup_focused && timer_elapsed]
    s12 --> s12: step [can_run && !popup_focused && !banner_shown && h…]
    s12 --> s12: step [can_run && !popup_focused]
    s13 --> s1: step [can_run && !popup_focused && has_next]
    s13 --> s14: step [can_run && !popup_focused]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Tutorial inactive |  | initial | d2_TutorialActive is 0. The step returns -4 and nothing is shown. |  |
| 1 Show lesson page | `1` | normal | A new lesson starts. The page popup with the lesson text is built and its enter callback runs. |  |
| 2 Page open, wait for confirm | `2` | normal | The player reads the lesson page and hears its voice line. Nothing advances until the page is confirmed or loses focus. |  |
| 3 Page reopened | `3` | normal | The player brought the tutorial page back while a lesson was running. The lesson pauses until the page is confirmed again. |  |
| Return to saved state |  | choice | Picks the state stored in d2_TutorialState[1] after the page closes. |  |
| Lesson defined next state |  | choice | Picks the state named by lesson field +0x48. |  |
| 4 Wait for the player's action | `4` | normal | The page is closed and the player must do what the lesson taught. A hint box blinks in and out while waiting. | [Tutorial hint box blink](ui-d2-tutorial-hint-blink.md) |
| 5 Start cue boxes | `5` | normal | The player did the first action of a kind 2 lesson. The hint is hidden and the cue chain is prepared. |  |
| 6 Cue boxes | `6` | normal | Small cue boxes explain the screen one after another. The game clock is frozen while a cue waits for its click. | [Tutorial cue box placement](ui-d2-tutorial-cue-form.md) |
| 7 Cue boxes finished | `7` | normal | The cue chain is over, the game clock runs again and the lesson decides how it completes. |  |
| 9 Action in progress | `9` | normal | The player is inside the taught action (for example a panel is open). A prompt and a moving arrow point at the next control. | [Tutorial pointer arrow animation](ui-d2-tutorial-arrow.md) |
| 10 Completion countdown | `10` | normal | The lesson goal is reached. A gauge counts down lesson +0x44 ticks and the completion banner and voice line play. | [Tutorial completion countdown gauge](ui-d2-tutorial-progress-gauge.md) |
| 11 Linger | `11` | normal | The lesson is done or needs no action. It stays on screen for lesson +0x30 ticks. |  |
| 12 Advance to next lesson | `12` | normal | The leave callback of the lesson runs and the next lesson in the list becomes current. |  |
| 1 with no lesson | `1` | normal | The last lesson was left. The lesson pointer is 0, so every later step returns -4 until the tutorial is shut down. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Tutorial inactive | start |  | 1 Show lesson page | The lesson list is built from the intro, the selected chapters and the outro, both helper forms are loaded hidden and the first lesson is queued. | `resume = 1`<br>`mode = 0`<br>`cue_index = 0`<br>`banner_shown = 0`<br>`ret = 0` | `d2_InitTutorialMainIntro` `d2_InitTutorialMainOutro` `d2_LoadForm` | `d2_StartTutorial:44` |
| 1 | Tutorial inactive | step |  | Tutorial inactive | No tutorial is running, so the step reports -4 to its caller. | `ret = -4` |  | `0x0057e0ae` |
| 2 | any state | shutdown |  | Tutorial inactive | The tutorial is closed and both run flags are cleared. |  | `d2_ShutdownTutorial` | `d2_ShutdownTutorial:25` |
| 3 | 1 with no lesson | step |  | 1 with no lesson | There is no current lesson, so the step reports -4. | `ret = -4` |  | `0x0057e0c1` |
| 4 | 2 Page open, wait for confirm | step | `!popup_focused` | Return to saved state | The page popup lost focus without a confirm, so the lesson continues from the saved state. |  |  | `0x0057e12e` |
| 5 | 2 Page open, wait for confirm | step | `can_run && page_confirmed` | Return to saved state | The player confirmed the page. The voice line stops, both lesson timers restart and the control highlight is removed. | `ret = 0` | `d2_PollTutorialVoiceDone` `d2_HighlightSelectedControl` | `0x0057e2a9` |
| 6 | 2 Page open, wait for confirm | step |  | 2 Page open, wait for confirm | The page is still open and unconfirmed, the lesson waits. |  |  | `0x0057e2a9` |
| 7 | 3 Page reopened | step | `!popup_focused` | Return to saved state | The reopened page lost focus, the lesson continues where it was. |  |  | `0x0057e12e` |
| 8 | 3 Page reopened | step | `can_run && page_confirmed` | Return to saved state | The player confirmed the reopened page, the lesson continues where it was. |  | `d2_PollTutorialVoiceDone` `d2_HighlightSelectedControl` | `0x0057e2f5` |
| 9 | 3 Page reopened | step |  | 3 Page reopened | The reopened page is still on screen, the lesson stays paused. |  |  | `0x0057e2f5` |
| 10 | Return to saved state | automatic | `resume == 1` | 1 Show lesson page | The saved state is 1: show the lesson page. |  |  | `0x0057e12e` |
| 11 | Return to saved state | automatic | `resume == 4` | 4 Wait for the player's action | The saved state is 4: wait for the player's action. |  |  | `0x0057e12e` |
| 12 | Return to saved state | automatic | `resume == 6` | 6 Cue boxes | The saved state is 6: continue the cue boxes. |  |  | `0x0057e12e` |
| 13 | Return to saved state | automatic | `resume == 7` | 7 Cue boxes finished | The saved state is 7: finish the cue chain. |  |  | `0x0057e12e` |
| 14 | Return to saved state | automatic | `resume == 9` | 9 Action in progress | The saved state is 9: the action is in progress. |  |  | `0x0057e12e` |
| 15 | Return to saved state | automatic | `resume == 10` | 10 Completion countdown | The saved state is 10: completion countdown. |  |  | `0x0057e12e` |
| 16 | Return to saved state | automatic | `resume == 11` | 11 Linger | The saved state is 11: linger. |  |  | `0x0057e12e` |
| 17 | Return to saved state | automatic | `resume == 12` | 12 Advance to next lesson | The saved state is 12: advance to the next lesson. |  |  | `0x0057e12e` |
| 18 | Return to saved state | automatic | `resume == 5` | 5 Start cue boxes | The saved state is 5: start the cue boxes. |  |  | `0x0057e12e` |
| 19 | Lesson defined next state | automatic | `next_state == 10` | 10 Completion countdown | The lesson names 10 as its follow up: start the completion countdown. | `resume = 10` |  | `d2_DispatchTutorialInput:34` |
| 20 | Lesson defined next state | automatic |  | 11 Linger | The lesson names 11 (or a value not modelled) as its follow up: linger, then advance. | `resume = 11` |  | `d2_DispatchTutorialInput:34` |
| 21 | any state | step | `popup_focused && can_run` | 3 Page reopened | The tutorial page popup has focus again outside state 2 and no camera flight is running: the mouse overlay is cleared and the lesson pauses in state 3. |  | `d2_SetOverlayAnimation` | `0x0057e119` |
| 22 | 1 Show lesson page | step | `can_run && !popup_focused` | 2 Page open, wait for confirm | The lesson page is shown. Interactive lessons (kind 1 or 2) will wait for the player in state 4, others go to the linger state 11 with the banner marked as shown. The lesson's enter callback runs with 0. | `resume = (node_kind == 1 \|\| node_kind == 2) ? 4 : 11`<br>`banner_shown = (node_kind == 1 \|\| node_kind == 2) ? 0 : 1`<br>`mode = node_kind == 2 ? 1 : 0`<br>`ret = 0` | `d2_ShowTutorialPage` `d2_DispatchTutorialInput` `d2_HighlightSelectedControl` `d2_SetOverlayAnimation` | `0x0057e19a` |
| 23 | 4 Wait for the player's action | step | `can_run && !popup_focused && node_kind != 2 && input_is_timer && timer_elapsed` | Lesson defined next state | A lesson whose input type is 3 completes by time alone: after lesson +0x44 ticks it moves to the state named by the lesson. The completion flag state[0xb] is set at the same time, so no completion banner or voice line follows. | `banner_shown = 1` | `d2_DispatchTutorialInput` | `d2_DispatchTutorialInput:23` |
| 24 | 4 Wait for the player's action | step | `can_run && !popup_focused && input_is_timer` | 4 Wait for the player's action | Timer type lesson whose wait has not run out: nothing is shown, the step only polls the timer. |  | `d2_DispatchTutorialInput` | `0x0057e31c` |
| 25 | 4 Wait for the player's action | step | `can_run && !popup_focused` | 4 Wait for the player's action | Still waiting for the player. The hint box is shown or hidden on its timers and kept in front. |  | `d2_ShowTutorialInlineForm` `d2_HideTutorialHint` `d2_BringFormToFront` | `0x0057e31c` |
| 26 | 4 Wait for the player's action | input-press | `node_kind == 2 && mode == 1` | 5 Start cue boxes | Kind 2 lesson before its cues: the expected input arrived, so the cue chain starts on the next step. | `resume = 5` |  | `d2_DispatchTutorialInput:53` |
| 27 | 4 Wait for the player's action | input-press | `node_kind == 2 && mode == 3` | 9 Action in progress | Kind 2 lesson after its cues: the player began the taught action, the prompt and arrow appear. | `resume = 9` |  | `d2_DispatchTutorialInput:106` |
| 28 | 4 Wait for the player's action | input-press | `node_kind != 2` | Lesson defined next state | Simple lesson: the expected input arrived, the lesson moves to the state it names. |  |  | `d2_DispatchTutorialInput:34` |
| 29 | 4 Wait for the player's action | input-release | `node_kind != 2` | 11 Linger | Simple lesson: the expected input arrived with the release flag, the lesson goes straight to linger. | `resume = 11` |  | `d2_DispatchTutorialInput:37` |
| 30 | 4 Wait for the player's action | lesson-event-done |  | 11 Linger | A lesson filter saw its completing event (a building of category 0xa selected, action 0x110 started, or room 0x74 entered) and ends the lesson. | `resume = 11` |  | `d2_UpdateTutCh1Cat0aStep:4` |
| 31 | 5 Start cue boxes | step | `can_run && !popup_focused && cue_count > 0` | 6 Cue boxes | The lesson has cue boxes: the first one is shown. | `mode = 2`<br>`cue_index = 0`<br>`resume = 6`<br>`ret = 0` | `d2_HideTutorialHint` `d2_ShowTutorialStep` | `0x0057e3c2` |
| 32 | 5 Start cue boxes | step | `can_run && !popup_focused` | 7 Cue boxes finished | The lesson has no cue boxes, so the chain is skipped. | `mode = 2`<br>`resume = 7` | `d2_HideTutorialHint` | `0x0057e3c2` |
| 33 | 6 Cue boxes | step | `can_run && !popup_focused && cue_clicked && cue_index + 1 < cue_count` | 6 Cue boxes | The player clicked the cue's button and more cues remain: the next cue box is shown and its timer restarts. | `cue_index++` | `d2_CheckTutorialCueClicked` `d2_ShowTutorialStep` | `0x0057e41c` |
| 34 | 6 Cue boxes | step | `can_run && !popup_focused && cue_clicked` | 7 Cue boxes finished | The player clicked the button of the last cue box. | `cue_index++`<br>`resume = 7` | `d2_CheckTutorialCueClicked` | `0x0057e41c` |
| 35 | 6 Cue boxes | step | `can_run && !popup_focused` | 6 Cue boxes | The cue waits. Its button is enabled and the game clock paused once the cue's own delay has passed. |  | `d2_SetElementEnabled` `d2_CheckTutorialCueClicked` | `0x0057e41c` |
| 36 | 7 Cue boxes finished | step | `can_run && !popup_focused && has_alt_input` | 9 Action in progress | The cue form is closed and the clock resumes. The lesson has a second input, so the player now performs the action with prompt and arrow. | `mode = 3`<br>`resume = 9`<br>`ret = 0` | `d2_ShowTutorialStep` | `0x0057e4b4` |
| 37 | 7 Cue boxes finished | step | `can_run && !popup_focused` | 10 Completion countdown | The cue form is closed and the clock resumes. With no second input the lesson counts as done and the countdown starts. | `mode = 3`<br>`resume = 10`<br>`banner_shown = !has_banner`<br>`ret = 0` | `d2_ShowTutorialStep` | `0x0057e4b4` |
| 38 | 9 Action in progress | step | `can_run && !popup_focused` | 9 Action in progress | The step message is shown once, kept in front, and the arrow animation advances. |  | `d2_ShowTutorialStepMessage` `d2_UpdateTutorialArrow` `d2_BringFormToFront` | `0x0057e52c` |
| 39 | 9 Action in progress | alt-input | `node_kind == 2 && mode == 3` | 10 Completion countdown | The player used the control the arrow pointed at. The lesson goal is reached. | `resume = 10` |  | `d2_DispatchTutorialInput:76` |
| 40 | 9 Action in progress | input-release | `node_kind == 2` | 4 Wait for the player's action | The player left the action without finishing it. Prompt and arrow are removed and the lesson waits again. | `resume = 4` | `d2_HideTutorialPrompt` `d2_UpdateTutorialArrow` | `d2_DispatchTutorialInput:85` |
| 41 | 10 Completion countdown | step | `can_run && !popup_focused && timer_elapsed` | 11 Linger | The countdown ran out. Camera and UI modes end, open dialogs are asked to close and the lesson lingers. | `resume = 11` | `d3_EndCameraAndUiMode` | `0x0057e597` |
| 42 | 10 Completion countdown | step | `can_run && !popup_focused && !banner_shown && has_banner` | 10 Completion countdown | First pass with a banner text: the status banner shows the completion text, its voice line plays and the page is rebuilt. | `banner_shown = 1`<br>`ret = 0` | `d2_ShowStatusBanner` `d3snd_PlaySoundEffect` `d2_ShowTutorialPage` | `0x0057e597` |
| 43 | 10 Completion countdown | step | `can_run && !popup_focused` | 10 Completion countdown | The countdown keeps running. |  |  | `0x0057e597` |
| 44 | 10 Completion countdown | input-release | `node_kind == 2 && mode == 3` | 11 Linger | The player closed the taught action during the countdown, which ends it early. | `resume = 11` |  | `d2_DispatchTutorialInput:98` |
| 45 | 10 Completion countdown | input-release | `node_kind != 2` | 11 Linger | Simple lesson in its countdown: the expected input arrives with the release flag, which sends the lesson straight to linger. | `resume = 11` |  | `d2_DispatchTutorialInput:37` |
| 46 | 10 Completion countdown | input-press | `node_kind != 2` | Lesson defined next state | Simple lesson in its countdown: the expected input arrives again and the lesson moves to the state it names. |  |  | `d2_DispatchTutorialInput:34` |
| 47 | 11 Linger | step | `can_run && !popup_focused && timer_elapsed` | 12 Advance to next lesson | The linger time ran out. Camera and UI modes end and open dialogs are asked to close. | `resume = 12` | `d3_EndCameraAndUiMode` | `0x0057e6a8` |
| 48 | 11 Linger | step | `can_run && !popup_focused && !banner_shown && has_banner` | 11 Linger | First pass with a banner text that was not shown yet: banner, voice line and page are shown. | `banner_shown = 1`<br>`ret = 0` | `d2_ShowStatusBanner` `d3snd_PlaySoundEffect` `d2_ShowTutorialPage` | `0x0057e6a8` |
| 49 | 11 Linger | step | `can_run && !popup_focused` | 11 Linger | The lesson lingers on screen. |  |  | `0x0057e6a8` |
| 50 | 12 Advance to next lesson | step | `can_run && !popup_focused && has_next` | 1 Show lesson page | The lesson's leave callback runs with 1, the next lesson becomes current and the status banner is cleared. | `resume = 1`<br>`ret = 0` | `d2_ShowStatusBanner` | `0x0057e7c0` |
| 51 | 12 Advance to next lesson | step | `can_run && !popup_focused` | 1 with no lesson | The last lesson is left. The lesson pointer becomes 0 and the banner is cleared. | `resume = 1`<br>`ret = 0` | `d2_ShowStatusBanner` | `0x0057e7c0` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | d2_StartTutorial() | The player starts the tutorial with at least one chapter selected. |
| `step` | d2_StepTutorialStateMachine() | One per frame call while the game HUD runs. |
| `input-press` | d2_DispatchTutorialInput(key, _, 0, _) | The game reports that the player began the action the lesson asks for. |
| `input-release` | d2_DispatchTutorialInput(key, _, 1, _) | The game reports that the player ended or closed the action the lesson asks for. |
| `alt-input` | d2_DispatchTutorialInput(alt_key, ...) | The game reports the lesson's second input (lesson +0x4c). |
| `lesson-event-done` | lesson event filter returns 1 | A per lesson filter installed at lesson +0x3c saw the event that completes the lesson. |
| `shutdown` | d2_ShutdownTutorial() | The tutorial is closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `can_run` | input | bool | 1 |  | 1 when the step may reach its switch: d2_TutorialPaused is nonzero (updates enabled), no camera flight is running and the player is not inside a building transition. |
| `popup_focused` | input | bool | 0 |  | 1 when the tutorial page popup is the active HUD popup (tp_d2_ActiveHudSlot equals the page's popup slot). The player reopened or still has the page open. |
| `page_confirmed` | input | bool | 0 |  | 1 when the player clicked the page's continue button or pressed Enter (scancode 0x1c) while the tutorial popup has focus. d2_PollTutorialVoiceDone then stops the voice line. |
| `node_kind` | input | int | 1 | 0..2 | Lesson field +8. 1 and 2 are interactive lessons that wait for the player, any other value is a lesson that is only read. |
| `cue_count` | input | int | 0 | 0..8 | Lesson field +0x50: number of cue boxes shown after the player's first action. |
| `has_alt_input` | input | bool | 0 |  | Lesson field +0x4c is nonzero: the lesson has a second input that completes it while the player holds the first. |
| `has_banner` | input | bool | 1 |  | Lesson field +0x24 is nonzero: a text id for the status banner shown when the lesson is done. |
| `timer_elapsed` | input | bool | 0 |  | 1 when gm_GameTicks passed the wait of the current state: lesson +0x44 after state[3] in states 4 (timer type lessons) and 10, lesson +0x30 after state[3] in state 11. |
| `input_is_timer` | input | bool | 0 |  | Lesson field +0x40 is 3: the lesson completes by time, not by a player input. |
| `cue_clicked` | input | bool | 0 |  | 1 when the player clicked the continue button of the current cue box. |
| `has_next` | input | bool | 1 |  | Lesson field +0x70 points to another lesson. |
| `next_state` | input | int | 11 | 10 = countdown, 11 = linger | Lesson field +0x48: state entered when the lesson's simple input arrives or its timer runs out. The records built by the tutorial init functions use 10 or 11 for every lesson that is not kind 2, so the next-choice states cover all built lessons. |
| `resume` | internal | int | 1 |  | d2_TutorialState[1]: the state to return to after the page popup closes. |
| `mode` | output | int | 0 |  | d2_TutorialState[0xf]: 0 plain lesson, 1 kind 2 lesson waiting for the first input, 2 cue boxes running, 3 cue boxes finished. |
| `cue_index` | internal | int | 0 |  | d2_TutorialState[0x10]: index of the cue box on screen. |
| `banner_shown` | internal | bool | 0 |  | d2_TutorialState[0xb]: 1 once the completion banner and its voice line were started. |
| `ret` | output | int | 0 |  | Return value of the step: 0 normally, -4 when no tutorial, lesson or page exists. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_StepTutorialStateMachine` | native disassembly | RELOC | GOLDTL `0x0057e0a0` | [`d2_StepTutorialStateMachine.c`](../../../../src/Develop/Units/d2.v1/d2_StepTutorialStateMachine.c) |
| `d2_StartTutorial` | C source | RELOC | GOLDTL `0x00580a30` | [`d2_StartTutorial.c`](../../../../src/Develop/Units/d2.v1/d2_StartTutorial.c) |
| `d2_DispatchTutorialInput` | C source | RELOC | GOLDTL `0x0057e880` | [`d2_DispatchTutorialInput.c`](../../../../src/Develop/Units/d2.v1/d2_DispatchTutorialInput.c) |
| `d2_DispatchTutorialEvent` | C source | RELOC | GOLDTL `0x0057eba0` | [`d2_DispatchTutorialEvent.c`](../../../../src/Develop/Units/d2.v1/d2_DispatchTutorialEvent.c) |
| `d2_PollTutorialVoiceDone` | C source | RELOC | GOLDTL `0x00580290` | [`d2_PollTutorialVoiceDone.c`](../../../../src/Develop/Units/d2.v1/d2_PollTutorialVoiceDone.c) |
| `d2_CheckTutorialCueClicked` | C source | RELOC | GOLDTL `0x00580960` | [`d2_CheckTutorialCueClicked.c`](../../../../src/Develop/Units/d2.v1/d2_CheckTutorialCueClicked.c) |
| `d2_UpdateTutCh1Cat0aStep` | C source | RELOC | GOLDTL `0x0057f030` | [`d2_UpdateTutCh1Cat0aStep.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateTutCh1Cat0aStep.c) |
| `d2_UpdateTutCh2Action110Step` | C source | RELOC | GOLDTL `0x0057f1d0` | [`d2_UpdateTutCh2Action110Step.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateTutCh2Action110Step.c) |
| `d2_UpdateTutCh2Node74Step` | C source | RELOC | GOLDTL `0x0057f3e0` | [`d2_UpdateTutCh2Node74Step.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateTutCh2Node74Step.c) |
| `d2_ShutdownTutorial` | C source | RELOC | GOLDTL `0x00580c20` | [`d2_ShutdownTutorial.c`](../../../../src/Develop/Units/d2.v1/d2_ShutdownTutorial.c) |

## Sub-machines

- [Tutorial chapter 1 focus lesson filter](ui-d2-tutorial-ch1-focus-filter.md): Event filter of one chapter 1 lesson. It follows the player opening the player ranking dialog (event 10 with flag 0), showing the tooltip of a person whose entity state byte is 5 (event 7) and closing the ranking dialog again (event 10 with flag 1), and writes the lesson state for each.
- [Tutorial chapter 2 visit lesson filter](ui-d2-tutorial-ch2-visit-filter.md): Event filter shared in form by two chapter 2 lessons that send the player into a place and out again. Entering the right place starts the countdown, leaving it finishes the lesson.
- [Tutorial chapter 4 building action lesson filter](ui-d2-tutorial-ch4-action-filter.md): Event filter used by three chapter 4 lessons. The player must open the panel of an own building of a given category, buy one of a few listed upgrades there (event 0x2b from the tech tree dialog) and close the panel. A flag remembers that the upgrade was bought.
- [Tutorial completion countdown gauge](ui-d2-tutorial-progress-gauge.md): Shows a shrinking gauge while a finished lesson counts down before the next one starts. It exists only in lesson state 10.
- [Tutorial cue box placement](ui-d2-tutorial-cue-form.md): Owns the cue box that explains one screen area at a time. Each cue names a side of the screen. The form is reused while consecutive cues use the same side and rebuilt when the side changes. Past the last cue the form is destroyed.
- [Tutorial hint box blink](ui-d2-tutorial-hint-blink.md): While a lesson waits for the player in state 4, a small hint box appears after the lesson's hint delay and disappears again after 0x238 ticks. Leaving state 4 hides it.
- [Tutorial lesson sub-step counter](ui-d2-tutorial-substep.md): d2_TutorialState[14] (+0x38) counts how far the player got inside one tutorial lesson that needs several clicks. d2_StepTutorialStateMachine sets it to 0 when a lesson page is shown; the chapter 3 lesson filters raise it as the player opens the right panel, presses the right button and finally places or buys the right building. d2_GetTutSubStepIndex and d2_GetTutCh5SubStep read it so the cue arrows point at the next control.
- [Tutorial pointer arrow animation](ui-d2-tutorial-arrow.md): Moves the arrow image that shows the player where to click during an interactive lesson. The arrow rests at a start point, glides along a cubic Bezier path to the target, rests there and jumps back. A lesson callback can pick which path is used.

## Notes

- d2_StepTutorialStateMachine: GOLDTL 0x0057e0a0, GOLDDETL 0x00563e90. The jump table at 0x0057e828, every state write and every call were compared with the C text and agree. Case addresses are used as src.
- Simplification: when the page popup loses focus the native code copies state[1] to state[0] at 0x0057e12e and runs the switch for that state in the same call. The model stops at the restored state.
- Simplification: can_run folds three native tests (d2_TutorialPaused at 0x0057e155, d3_CameraAnimating and d2_InsideBuildingActive at 0x0057e166). State 1 also waits for d3_ActiveCameraAnimation to be 0.
- d2_ShowTutorialPage returning nonzero in state 1 makes the step return -4 without a state change. Not modelled.
- Lesson records are not loaded from files: d2_InitTutorialMainIntro, the five chapter builders in d2_TutorialChapterInitFns (GOLDTL 0x006a81f0: 0x00580e20, 0x005816f0, 0x00581e20, 0x00583330, 0x00583760) and d2_InitTutorialMainOutro allocate and fill them (45 records). Every kind 0, 1, 3, 4 and 5 record sets +0x48 to 10 or 11; only kind 2 records use 9 (nine of them, all with a lesson filter at +0x3c or handled by the kind 2 branch). Field meanings still come from how the code uses them.
- The lesson filters at lesson +0x3c return 1 (handled), 3 (not for this lesson) or the value of the lesson logic. d2_DispatchTutorialEvent returns 0 while the game clock is paused, which makes callers discard the click.
- d2_ShutdownTutorial (GOLDTL 0x00580c20) has two callers: d2_StartTutorial when building the records fails (0x00580ac6), and main_RunGameLoop at 0x00544738 when the game loop ends and gm_ClientModeFlags bit 0x80 is set. Nothing calls it after the last lesson, so the tutorial data stays allocated until the game session ends.
- State 8 has no handler: jump table entry 0x0057e844 points at the common return 0x0057e822, and no code that was read assigns 8. It is left out of the state list.
- d2_StepTutorialStateMachine: GOLD 0x00575b20, GOLDDE 0x00575860, GOLDTL 0x0057e0a0 and GOLDDETL 0x00563e90.
- The lesson event filter at lesson +0x3c is called by d2_DispatchTutorialEvent without any state test (only the clock pause blocks it), and the three filters write state 11 to state[0] and state[1] directly. So the completing event ends the lesson from any state while a lesson exists, not only from state 4 as modelled.
- A lesson with an input callback at lesson +0x38 hands every d2_DispatchTutorialInput call to that callback instead of the key, timer and release tests (d2_DispatchTutorialInput:16,46); the input transitions here model lessons without it.
- The refocus test at 0x0057e0dd runs before the d2_TutorialPaused test, so with the page popup focused and no camera flight or building transition the state becomes 3 even while d2_TutorialPaused is 0; can_run in the guard of that transition is stricter than the code.

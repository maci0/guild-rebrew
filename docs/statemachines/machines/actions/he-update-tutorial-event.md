# Tutorial event action

Generated from [`data/actions/he-update-tutorial-event.json`](../../data/actions/he-update-tutorial-event.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Action kind 135. Opens the tutorial main dialog, runs the tutorial step machine of the UI until it reports the end, then cleans up and leaves the game loop. The handler only works while the world HUD is active.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-update-tutorial-event)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 10 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Tutorial event action](../../svg/actions/he-update-tutorial-event.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "0 Open tutorial dialog" as s1
    state "1 Run tutorial steps" as s2
    state "2 Clean up and exit" as s3
    state "Freed" as s4
    [*] --> s0
    s0 --> s4: start [bind_failed]
    s0 --> s1: start
    s1 --> s1: step [!in_hud]
    s1 --> s3: step [open_ret]
    s1 --> s2: step
    s2 --> s2: step [!in_hud]
    s2 --> s2: step [!tutorial_done]
    s2 --> s3: step
    s3 --> s3: step [!in_hud]
    s3 --> s4: step
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | The action record exists but its start handler has not run yet. |  |
| 0 Open tutorial dialog | `0` | normal | The tutorial is about to begin. The next call in the world view opens the tutorial main dialog. |  |
| 1 Run tutorial steps | `1` | normal | Each call runs d2_StepTutorialStateMachine once. |  |
| 2 Clean up and exit | `2` | normal | The tutorial is finished or its main dialog could not be opened. The game tears the tutorial down and leaves the running game. |  |
| Freed |  | final | The tutorial is over or could not be started. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | start | `bind_failed` | Freed | Tutorial mode is not active, so the tutorial UI cannot take the record and it is discarded. |  | `d2_BindTutorialAction` `he_FreeAction` | `he_StartTutorialEvent.c:12` |
| 1 | Created | start |  | 0 Open tutorial dialog | Tutorial mode is active: the tutorial UI stores this record and the tutorial can start. |  | `d2_BindTutorialAction` | `he_StartTutorialEvent.c:15` |
| 2 | 0 Open tutorial dialog | step | `!in_hud` | 0 Open tutorial dialog | The player is not in the world view, so the tutorial dialog is not opened yet. |  |  | `he_UpdateTutorialEvent.c:15` |
| 3 | 0 Open tutorial dialog | step | `open_ret` | 2 Clean up and exit | The tutorial main dialog could not be opened (no bound action, popup already open, or popup creation failed), so no lessons are run and the tutorial is closed. action_state = (ret != 0) + 1, here 2. |  | `d2_OpenTutorialMainDialog` | `he_UpdateTutorialEvent.c:30` |
| 4 | 0 Open tutorial dialog | step |  | 1 Run tutorial steps | The tutorial main dialog is open and centred, and the guided tutorial steps begin. |  | `d2_OpenTutorialMainDialog` | `he_UpdateTutorialEvent.c:30` |
| 5 | 1 Run tutorial steps | step | `!in_hud` | 1 Run tutorial steps | The player is not in the world view, so no tutorial step runs. |  |  | `he_UpdateTutorialEvent.c:15` |
| 6 | 1 Run tutorial steps | step | `!tutorial_done` | 1 Run tutorial steps | The tutorial lesson is still in progress. |  | `d2_StepTutorialStateMachine` | `he_UpdateTutorialEvent.c:25` |
| 7 | 1 Run tutorial steps | step |  | 2 Clean up and exit | The tutorial step machine reports that the last lesson is done. |  | `d2_StepTutorialStateMachine` | `he_UpdateTutorialEvent.c:26` |
| 8 | 2 Clean up and exit | step | `!in_hud` | 2 Clean up and exit | The player is not in the world view, so the exit waits. |  |  | `he_UpdateTutorialEvent.c:15` |
| 9 | 2 Clean up and exit | step |  | Freed | The tutorial is closed and the player leaves the running game. main_ExitGameLoopFlag is set and the frame handler switched to main_RunGameLoop. |  | `d2_CleanupTutorialAction` `d2_ResetTutorialStep` `he_FreeAction` `main_ExitToFrameHandler` | `he_UpdateTutorialEvent.c:20` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | start handler | The start handler runs once when the record is created. |
| `step` | handler call | One call of the run handler, made when the due time at +0x52 is reached. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `bind_failed` | input | bool | 0 |  | d2_BindTutorialAction returns nonzero (-4) in the start handler, which happens when tutorial mode is not active (d2_TutorialActive is 0). |
| `in_hud` | input | bool | 1 |  | gm_InWorldHud is nonzero. |
| `open_ret` | input | bool | 0 |  | d2_OpenTutorialMainDialog returns nonzero: -4 when no tutorial action is bound or its popup is already open, -1 when creating the tutorial_main popup failed. |
| `tutorial_done` | input | bool | 0 |  | d2_StepTutorialStateMachine returns nonzero. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_UpdateTutorialEvent` | C source | RELOC | GOLDTL `0x0055af40` | [`he_UpdateTutorialEvent.c`](../../../../src/Develop/DieGildeAddOn/game/he_UpdateTutorialEvent.c) |
| `he_StartTutorialEvent` | C source | RELOC | GOLDTL `0x0055af10` | [`he_StartTutorialEvent.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartTutorialEvent.c) |

## Notes

- The handler has no case for -1 or -2; a cancelled tutorial record is not freed here.
- d2_StepTutorialStateMachine is a UI state machine outside this slice.
- The source file carries an ADDRESS annotation for GOLDDETL only; functions.tsv lists GOLDTL 0x0055af40 as RELOC.
- Registered in he_RegisterEventHandlers.c:295.

# Tutorial step input dispatch

Generated from [`data/ui/ui-d2-tutorial-input-dispatch.json`](../../data/ui/ui-d2-tutorial-input-dispatch.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [New game, mission and network screens](map-ui-session.md)

The tutorial reports player actions (a key, an opened window, a closed window) to the current tutorial step. Depending on the step's kind and mode the report moves the step between waiting (4), action seen (5), window open (9, 10) and finished (0xb), or to the follow up state named by the step's configuration.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-tutorial-input-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 41 | `d2_TutorialState->want` |

Reviewed: a second reader compared every transition with the code.

![Tutorial step input dispatch](../../svg/ui/ui-d2-tutorial-input-dispatch.svg)

```mermaid
stateDiagram-v2
    state "4 Waiting for the player" as s0
    state "5 Expected action seen" as s1
    state "9 Requested window open" as s2
    state "10 Alternative input seen" as s3
    state "11 Step finished" as s4
    state "Follow up state from configuration" as s5
    [*] --> s0
    s0 --> s0: input [active && cfg_kind != 2 && has_callback]
    s0 --> s5: input [active && cfg_kind != 2 && key_is_timer && time…]
    s0 --> s0: input [active && cfg_kind != 2 && key_is_timer]
    s0 --> s5: input [active && cfg_kind != 2 && key_match && c == 0]
    s0 --> s4: input [active && cfg_kind != 2 && key_match]
    s0 --> s0: input [active && cfg_kind != 2]
    s3 --> s3: input [active && cfg_kind != 2 && has_callback]
    s3 --> s5: input [active && cfg_kind != 2 && key_is_timer && time…]
    s3 --> s3: input [active && cfg_kind != 2 && key_is_timer]
    s3 --> s5: input [active && cfg_kind != 2 && key_match && c == 0]
    s3 --> s4: input [active && cfg_kind != 2 && key_match]
    s3 --> s3: input [active && cfg_kind != 2]
    s0 --> s0: input [active && cfg_kind == 2 && has_callback]
    s0 --> s1: input [active && cfg_kind == 2 && mode == 1 && c == 0 …]
    s0 --> s0: input [active && cfg_kind == 2 && mode == 1 && c == 1 …]
    s0 --> s0: input [active && cfg_kind == 2 && mode == 1]
    s2 --> s2: input [active && cfg_kind == 2 && has_callback]
    s2 --> s1: input [active && cfg_kind == 2 && mode == 1 && c == 0 …]
    s2 --> s0: input [active && cfg_kind == 2 && mode == 1 && c == 1 …]
    s2 --> s2: input [active && cfg_kind == 2 && mode == 1]
    s3 --> s3: input [active && cfg_kind == 2 && has_callback]
    s3 --> s1: input [active && cfg_kind == 2 && mode == 1 && c == 0 …]
    s3 --> s0: input [active && cfg_kind == 2 && mode == 1 && c == 1 …]
    s3 --> s3: input [active && cfg_kind == 2 && mode == 1]
    s2 --> s3: input [active && cfg_kind == 2 && mode == 3 && alt_mat…]
    s2 --> s0: input [active && cfg_kind == 2 && mode == 3 && key_mat…]
    s3 --> s4: input [active && cfg_kind == 2 && mode == 3 && key_mat…]
    s0 --> s2: input [active && cfg_kind == 2 && mode == 3 && key_mat…]
    s0 --> s0: input [active && cfg_kind == 2]
    s2 --> s2: input [active && cfg_kind == 2]
    s3 --> s3: input [active && cfg_kind == 2]
    s1 --> s1: input
    s4 --> s4: input
    s5 --> s5: input
    s2 --> s2: input [active && cfg_kind != 2]
    s0 --> s0: query
    s1 --> s1: query
    s2 --> s2: query
    s3 --> s3: query
    s4 --> s4: query
    s5 --> s5: query
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 4 Waiting for the player | `4` | initial | The step has shown its instruction and waits for the expected action. |  |
| 5 Expected action seen | `5` | normal | A mode 1 step saw its action begin. The step machine continues from here. |  |
| 9 Requested window open | `9` | normal | A mode 3 step saw the player open the requested window and waits for the close. |  |
| 10 Alternative input seen | `0xa` | normal | The alternative input arrived while the window was open. A close now finishes the step. |  |
| 11 Step finished | `0xb` | normal | The input part of the step is complete. The step machine handles what follows. |  |
| Follow up state from configuration |  | normal | The state number stored in cfg->next (+0x48). It differs per tutorial step. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 4 Waiting for the player | input | `active && cfg_kind != 2 && has_callback` | 4 Waiting for the player | The step has its own input handler, which receives the four arguments and decides by itself. | `ticks++` |  | `d2_DispatchTutorialInput.c:65` |
| 1 | 4 Waiting for the player | input | `active && cfg_kind != 2 && key_is_timer && timer_elapsed` | Follow up state from configuration | A timed step (expected key 3) has waited long enough. The tutorial advances to the step's follow up state by itself. | `done = 1` |  | `d2_DispatchTutorialInput.c:71` |
| 2 | 4 Waiting for the player | input | `active && cfg_kind != 2 && key_is_timer` | 4 Waiting for the player | A timed step that has not waited long enough ignores all input. |  |  | `d2_DispatchTutorialInput.c:77` |
| 3 | 4 Waiting for the player | input | `active && cfg_kind != 2 && key_match && c == 0` | Follow up state from configuration | The player did what the step asked for. The tutorial moves to the step's follow up state. | `ticks++` |  | `d2_DispatchTutorialInput.c:83` |
| 4 | 4 Waiting for the player | input | `active && cfg_kind != 2 && key_match` | 11 Step finished | The expected input arrived with a nonzero third argument, which sends the step to state 0xb instead. The meaning of that argument is unknown. | `ticks++` |  | `d2_DispatchTutorialInput.c:86` |
| 5 | 4 Waiting for the player | input | `active && cfg_kind != 2` | 4 Waiting for the player | Some other input. It is only counted. | `ticks++` |  | `d2_DispatchTutorialInput.c:79` |
| 6 | 10 Alternative input seen | input | `active && cfg_kind != 2 && has_callback` | 10 Alternative input seen | The step has its own input handler, which receives the four arguments and decides by itself. | `ticks++` |  | `d2_DispatchTutorialInput.c:65` |
| 7 | 10 Alternative input seen | input | `active && cfg_kind != 2 && key_is_timer && timer_elapsed` | Follow up state from configuration | A timed step (expected key 3) has waited long enough. The tutorial advances to the step's follow up state by itself. | `done = 1` |  | `d2_DispatchTutorialInput.c:71` |
| 8 | 10 Alternative input seen | input | `active && cfg_kind != 2 && key_is_timer` | 10 Alternative input seen | A timed step that has not waited long enough ignores all input. |  |  | `d2_DispatchTutorialInput.c:77` |
| 9 | 10 Alternative input seen | input | `active && cfg_kind != 2 && key_match && c == 0` | Follow up state from configuration | The player did what the step asked for. The tutorial moves to the step's follow up state. | `ticks++` |  | `d2_DispatchTutorialInput.c:83` |
| 10 | 10 Alternative input seen | input | `active && cfg_kind != 2 && key_match` | 11 Step finished | The expected input arrived with a nonzero third argument, which sends the step to state 0xb instead. The meaning of that argument is unknown. | `ticks++` |  | `d2_DispatchTutorialInput.c:86` |
| 11 | 10 Alternative input seen | input | `active && cfg_kind != 2` | 10 Alternative input seen | Some other input. It is only counted. | `ticks++` |  | `d2_DispatchTutorialInput.c:79` |
| 12 | 4 Waiting for the player | input | `active && cfg_kind == 2 && has_callback` | 4 Waiting for the player | The step has its own input handler, which receives the arguments. |  |  | `d2_DispatchTutorialInput.c:96` |
| 13 | 4 Waiting for the player | input | `active && cfg_kind == 2 && mode == 1 && c == 0 && key_match` | 5 Expected action seen | The player started the action the tutorial step asks for, so the step goes on. This is a mode 1 step; a nonzero second argument is remembered for it. | `arg = b ? b : arg`<br>`ticks++` |  | `d2_DispatchTutorialInput.c:102` |
| 14 | 4 Waiting for the player | input | `active && cfg_kind == 2 && mode == 1 && c == 1 && key_match` | 4 Waiting for the player | The player undid or closed the expected action, so the step waits for it again. This is a mode 1 step; the prompt is hidden and the arrow is updated. | `ticks++` | `d2_HideTutorialPrompt` `d2_UpdateTutorialArrow` | `d2_DispatchTutorialInput.c:110` |
| 15 | 4 Waiting for the player | input | `active && cfg_kind == 2 && mode == 1` | 4 Waiting for the player | The player did something the tutorial step did not ask for, so the step keeps waiting. This is a mode 1 step; the input is only counted. | `ticks++` |  | `d2_DispatchTutorialInput.c:116` |
| 16 | 9 Requested window open | input | `active && cfg_kind == 2 && has_callback` | 9 Requested window open | The step has its own input handler, which receives the arguments. |  |  | `d2_DispatchTutorialInput.c:96` |
| 17 | 9 Requested window open | input | `active && cfg_kind == 2 && mode == 1 && c == 0 && key_match` | 5 Expected action seen | The player started the action the tutorial step asks for while the step was in state 9, so the step goes on. This is a mode 1 step; a nonzero second argument is remembered for it. | `arg = b ? b : arg`<br>`ticks++` |  | `d2_DispatchTutorialInput.c:102` |
| 18 | 9 Requested window open | input | `active && cfg_kind == 2 && mode == 1 && c == 1 && key_match` | 4 Waiting for the player | The player undid or closed the expected action while the step was in state 9, so the step waits for it again. This is a mode 1 step; the prompt is hidden and the arrow is updated. | `ticks++` | `d2_HideTutorialPrompt` `d2_UpdateTutorialArrow` | `d2_DispatchTutorialInput.c:110` |
| 19 | 9 Requested window open | input | `active && cfg_kind == 2 && mode == 1` | 9 Requested window open | The player did something the tutorial step did not ask for, so the step stays in state 9. This is a mode 1 step; the input is only counted. | `ticks++` |  | `d2_DispatchTutorialInput.c:116` |
| 20 | 10 Alternative input seen | input | `active && cfg_kind == 2 && has_callback` | 10 Alternative input seen | The step has its own input handler, which receives the arguments. |  |  | `d2_DispatchTutorialInput.c:96` |
| 21 | 10 Alternative input seen | input | `active && cfg_kind == 2 && mode == 1 && c == 0 && key_match` | 5 Expected action seen | The player started the action the tutorial step asks for while the step was in state 10, so the step goes on. This is a mode 1 step; a nonzero second argument is remembered for it. | `arg = b ? b : arg`<br>`ticks++` |  | `d2_DispatchTutorialInput.c:102` |
| 22 | 10 Alternative input seen | input | `active && cfg_kind == 2 && mode == 1 && c == 1 && key_match` | 4 Waiting for the player | The player undid or closed the expected action while the step was in state 10, so the step waits for it again. This is a mode 1 step; the prompt is hidden and the arrow is updated. | `ticks++` | `d2_HideTutorialPrompt` `d2_UpdateTutorialArrow` | `d2_DispatchTutorialInput.c:110` |
| 23 | 10 Alternative input seen | input | `active && cfg_kind == 2 && mode == 1` | 10 Alternative input seen | The player did something the tutorial step did not ask for, so the step stays in state 10. This is a mode 1 step; the input is only counted. | `ticks++` |  | `d2_DispatchTutorialInput.c:116` |
| 24 | 9 Requested window open | input | `active && cfg_kind == 2 && mode == 3 && alt_match` | 10 Alternative input seen | The player used the alternative input of the tutorial step while the requested window was open. This is a mode 3 step; a close now finishes it. | `ticks++` |  | `d2_DispatchTutorialInput.c:125` |
| 25 | 9 Requested window open | input | `active && cfg_kind == 2 && mode == 3 && key_match && c == 1` | 4 Waiting for the player | The player closed the window the tutorial had asked for before using the alternative input, so the step waits for it again. This is a mode 3 step; the prompt is hidden and the arrow is updated. | `ticks++` | `d2_HideTutorialPrompt` `d2_UpdateTutorialArrow` | `d2_DispatchTutorialInput.c:134` |
| 26 | 10 Alternative input seen | input | `active && cfg_kind == 2 && mode == 3 && key_match && c == 1` | 11 Step finished | The player used the alternative input and then closed the window, so the tutorial step is done. This is a mode 3 step; it reaches state 0xb. | `ticks++` |  | `d2_DispatchTutorialInput.c:147` |
| 27 | 4 Waiting for the player | input | `active && cfg_kind == 2 && mode == 3 && key_match && c == 0` | 9 Requested window open | The player opened the window the tutorial step asked for. This is a mode 3 step; it now waits for the close. | `ticks++` |  | `d2_DispatchTutorialInput.c:155` |
| 28 | 4 Waiting for the player | input | `active && cfg_kind == 2` | 4 Waiting for the player | Input that fits no rule of the step is only counted. | `ticks++` |  | `d2_DispatchTutorialInput.c:160` |
| 29 | 9 Requested window open | input | `active && cfg_kind == 2` | 9 Requested window open | Input that fits no rule of the step is only counted. | `ticks++` |  | `d2_DispatchTutorialInput.c:160` |
| 30 | 10 Alternative input seen | input | `active && cfg_kind == 2` | 10 Alternative input seen | Input that fits no rule of the step is only counted. | `ticks++` |  | `d2_DispatchTutorialInput.c:160` |
| 31 | 5 Expected action seen | input |  | 5 Expected action seen | In this state the dispatcher ignores input. d2_StepTutorialStateMachine moves the step on. |  |  | `d2_DispatchTutorialInput.c:62` |
| 32 | 11 Step finished | input |  | 11 Step finished | In this state the dispatcher ignores input. d2_StepTutorialStateMachine moves the step on. |  |  | `d2_DispatchTutorialInput.c:62` |
| 33 | Follow up state from configuration | input |  | Follow up state from configuration | In this state the dispatcher ignores input. d2_StepTutorialStateMachine moves the step on. |  |  | `d2_DispatchTutorialInput.c:62` |
| 34 | 9 Requested window open | input | `active && cfg_kind != 2` | 9 Requested window open | The step in state 9 is of another kind, so the player's input is ignored. State 9 accepts input only for steps of kind 2. |  |  | `d2_DispatchTutorialInput.c:62` |
| 35 | 4 Waiting for the player | query |  | 4 Waiting for the player | Game code asks whether an action is allowed during the tutorial. Without a tutorial or a filter it is allowed, while the timer is paused it is refused, otherwise the step's filter decides. | `allow = (!active) ? 1 : (paused ? 0 : (has_filter ? filter_result : 1))` |  | `d2_DispatchTutorialEvent.c:27` |
| 36 | 5 Expected action seen | query |  | 5 Expected action seen | Game code asks whether an action is allowed during the tutorial. Without a tutorial or a filter it is allowed, while the timer is paused it is refused, otherwise the step's filter decides. | `allow = (!active) ? 1 : (paused ? 0 : (has_filter ? filter_result : 1))` |  | `d2_DispatchTutorialEvent.c:27` |
| 37 | 9 Requested window open | query |  | 9 Requested window open | Game code asks whether an action is allowed during the tutorial. Without a tutorial or a filter it is allowed, while the timer is paused it is refused, otherwise the step's filter decides. | `allow = (!active) ? 1 : (paused ? 0 : (has_filter ? filter_result : 1))` |  | `d2_DispatchTutorialEvent.c:27` |
| 38 | 10 Alternative input seen | query |  | 10 Alternative input seen | Game code asks whether an action is allowed during the tutorial. Without a tutorial or a filter it is allowed, while the timer is paused it is refused, otherwise the step's filter decides. | `allow = (!active) ? 1 : (paused ? 0 : (has_filter ? filter_result : 1))` |  | `d2_DispatchTutorialEvent.c:27` |
| 39 | 11 Step finished | query |  | 11 Step finished | Game code asks whether an action is allowed during the tutorial. Without a tutorial or a filter it is allowed, while the timer is paused it is refused, otherwise the step's filter decides. | `allow = (!active) ? 1 : (paused ? 0 : (has_filter ? filter_result : 1))` |  | `d2_DispatchTutorialEvent.c:27` |
| 40 | Follow up state from configuration | query |  | Follow up state from configuration | Game code asks whether an action is allowed during the tutorial. Without a tutorial or a filter it is allowed, while the timer is paused it is refused, otherwise the step's filter decides. | `allow = (!active) ? 1 : (paused ? 0 : (has_filter ? filter_result : 1))` |  | `d2_DispatchTutorialEvent.c:27` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `input` | d2_DispatchTutorialInput(a, b, c, d) | Game code reports something the player did (a key, an opened or closed window) to the running tutorial step. |
| `query` | d2_DispatchTutorialEvent(a, b, c, d) | Game code asks whether the tutorial allows an action right now. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `active` | input | bool | 1 |  | d2_TutorialActive is set and the tutorial state has a step configuration. |
| `cfg_kind` | input | int | 2 |  | cfg->kind (+8). 2 selects the mode based rules. |
| `has_callback` | input | bool | 0 |  | cfg->cb (+0x38) is set. |
| `mode` | input | int | 1 | 1 = 1, 3 = 3 | d2_TutorialState->mode (+0x3c). |
| `key_match` | input | bool | 1 |  | First argument equals cfg->key (+0x40). |
| `key_is_timer` | input | bool | 0 |  | cfg->key is 3. |
| `timer_elapsed` | input | bool | 0 |  | gm_GameTicks > cfg->wait + since. |
| `alt_match` | input | bool | 0 |  | cfg->alt_key (+0x4c) is nonzero and equals the first argument. |
| `b` | input | int | 0 |  | Second argument. |
| `c` | input | int | 0 | 0 = 0 begin, 1 = 1 end | Third argument. |
| `paused` | input | bool | 0 |  | tb_TimerPaused. |
| `has_filter` | input | bool | 0 |  | cfg callback at +0x3c is set. |
| `filter_result` | input | bool | 1 |  | Return value of that callback. |
| `ticks` | output | int | 0 |  | d2_TutorialState->ticks (+0x10), inputs counted. |
| `arg` | output | int | 0 |  | d2_TutorialState->arg (+0x50). |
| `done` | output | bool | 0 |  | d2_TutorialState->done (+0x2c). |
| `allow` | output | bool | 1 |  | Result of d2_DispatchTutorialEvent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_DispatchTutorialInput` | C source | RELOC | GOLDTL `0x0057e880` | [`d2_DispatchTutorialInput.c`](../../../../src/Develop/Units/d2.v1/d2_DispatchTutorialInput.c) |
| `d2_DispatchTutorialEvent` | C source | RELOC | GOLDTL `0x0057eba0` | [`d2_DispatchTutorialEvent.c`](../../../../src/Develop/Units/d2.v1/d2_DispatchTutorialEvent.c) |

## Notes

- Both functions are RELOC in GOLD, GOLDDETL and GOLDTL.
- The function writes want (+4) and, in most paths, state (+0). States other than 4, 5, 9, 10 and 0xb are handled by d2_StepTutorialStateMachine, which belongs to another part of this slice.
- The names for states 4, 5, 9, 10 and 0xb are derived from the transitions in this function. The game meaning of the third argument (0 and 1) is inferred from the paired open and close reports.
- d2_AdvanceTutCh3BookCue and d2_CheckTutorialStep0x1a read the same record but do not change it.

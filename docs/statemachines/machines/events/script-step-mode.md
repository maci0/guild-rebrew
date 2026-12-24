# Script step mode

Generated from [`data/events/script-step-mode.json`](../../data/events/script-step-mode.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md) / [Event script slot lifecycle](script-slot-lifecycle.md)

Each script has a step mode at +0xc84 that sets its pace. Normal (0) runs one statement per engine step. Single step (1) also makes action commands wait until the action has finished. Multi step (2) runs statements back to back inside one engine step. Scripts switch mode with the directives #singlestep, #normalstep and #multistep.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/script-step-mode)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 5 | `script +0xc84` |

Reviewed: a second reader compared every transition with the code.

![Script step mode](../../svg/events/script-step-mode.svg)

```mermaid
stateDiagram-v2
    state "Normal step" as s0
    state "Single step" as s1
    state "Multi step" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: run
    any_state --> s1: singlestep
    any_state --> s0: normalstep
    any_state --> s2: multistep
    any_state --> s2: exit-request [has_exit_def]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Normal step | `0` | initial | One statement per step. Commands start an animation or a walk and the script goes on without waiting. |  |
| Single step | `1` | normal | Scene commands such as PlayAnimation, the WalkTo family, SitDown and TakeObject store themselves as waiting command, so the script continues only when the actor has finished. |  |
| Multi step | `2` | normal | A whole stretch of script runs in one frame, so nothing is seen of the steps in between. evt_RunGfxScript calls the statement loop again and again while the mode stays 2 and the script is running. The wait field is tested only once before the loop, so a command that sets it during multi step (Sleep, for example) does not stop the following statements of the same step (evt_RunGfxScript:30-33). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run |  | Normal step | A fresh start resets the pace to normal. | `mode = 0`<br>`commands_wait = 0`<br>`loops_in_step = 0` |  | `evt_RunScript:20` |
| 1 | any state | singlestep |  | Single step | The script wants each action to finish before the next statement, the usual mode for acted scenes. | `mode = 1`<br>`commands_wait = 1`<br>`loops_in_step = 0` | `evt_SetScriptFlowState1` | `evt_SetScriptFlowState1:3` |
| 2 | any state | normalstep |  | Normal step | The script returns to the default pace. | `mode = 0`<br>`commands_wait = 0`<br>`loops_in_step = 0` | `evt_ClearScriptFlowState` | `evt_ClearScriptFlowState:3` |
| 3 | any state | multistep |  | Multi step | The script wants to run a batch of statements at once, for example set-up code. | `mode = 2`<br>`commands_wait = 0`<br>`loops_in_step = 1` | `evt_SetScriptFlowState2` | `evt_SetScriptFlowState2:3` |
| 4 | any state | exit-request | `has_exit_def` | Multi step | The exit function always runs in multi step mode so the clean-up finishes quickly. | `mode = 2`<br>`commands_wait = 0`<br>`loops_in_step = 1` |  | `evt_RequestScriptExit:18` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | evt_RunScript | The script is started without arguments. |
| `singlestep` | #singlestep | The script executes the #singlestep directive. |
| `normalstep` | #normalstep | The script executes the #normalstep directive. |
| `multistep` | #multistep | The script executes the #multistep directive. |
| `exit-request` | evt_RequestScriptExit | The script is asked to end and may still clean up. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_exit_def` | input | bool | 0 |  | The script defines an exit function that has not run yet. |
| `mode` | output | int | 0 | 0 = normal, 1 = single step, 2 = multi step | Pace of the script, stored at script +0xc84. |
| `commands_wait` | output | bool | 0 |  | Action commands park the script until the action is done. |
| `loops_in_step` | output | bool | 0 |  | evt_RunGfxScript repeats the statement loop within one step, without testing the wait field between passes. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `evt_SetScriptFlowState1` | C source | RELOC |  | [`evt_SetScriptFlowState1.c`](../../../../src/Develop/DieGildeAddOn/game/evt_SetScriptFlowState1.c) |
| `evt_SetScriptFlowState2` | C source | RELOC |  | [`evt_SetScriptFlowState2.c`](../../../../src/Develop/DieGildeAddOn/game/evt_SetScriptFlowState2.c) |
| `evt_ClearScriptFlowState` | C source | RELOC |  | [`evt_ClearScriptFlowState.c`](../../../../src/Develop/DieGildeAddOn/game/evt_ClearScriptFlowState.c) |
| `evt_RunGfxScript` | C source | RELOC | GOLDTL `0x00429670` | [`evt_RunGfxScript.c`](../../../../src/Develop/DieGildeAddOn/game/evt_RunGfxScript.c) |
| `evt_RunScript` | C source | RELOC | GOLDTL `0x00428230` | [`evt_RunScript.c`](../../../../src/Develop/DieGildeAddOn/game/evt_RunScript.c) |
| `evt_RequestScriptExit` | C source | RELOC | GOLDTL `0x00428720` | [`evt_RequestScriptExit.c`](../../../../src/Develop/DieGildeAddOn/game/evt_RequestScriptExit.c) |
| `PlayAnimation` | C source | RELOC |  | [`PlayAnimation.c`](../../../../src/Develop/DieGildeAddOn/game/PlayAnimation.c) |

## Notes

- Without an exit function an exit request frees the script and the mode no longer matters; that case has no transition here.
- The single step test (+0xc84 == 1) appears in PlayAnimation, AttachAnim, AttachAnimLooped, DropObject, DropObjectLeft, GetUp, ObjectFlight, SitDown, SitDownAtOnce, TakeObject, TakeObjectLeft, the WalkToDummy family, WaitForSample, ecmd_ZoomOnObject, PlayCharacterAniSound, PlayCharacterAniScript, PlayCharacterAniScriptInt and TakeObjectScript. Only PlayAnimation and WaitForSample were read.
- evt_ExecuteCommand saves the command arguments for the later repeat call only when the mode is 1 and a wait was set, or when the waiting command is ecmd_Sleep.
- evt_CallScriptFunction (start with arguments) does not reset the mode.

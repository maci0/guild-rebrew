# Event 0x83: profession help text queue

Generated from [`data/actions/action-event-0x83-text-queue.json`](../../data/actions/action-event-0x83-text-queue.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Plays the help event script loaded into he_HelpEvents (16-byte steps: when, dur, arg, msg). Each call posts the text of the current step to the local player when the help option is on, advances the step index at +0xac and schedules itself for the next step's time. When the next step has msg 0 the action parks in state 1.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-event-0x83-text-queue)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 5 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Event 0x83: profession help text queue](../../svg/actions/action-event-0x83-text-queue.svg)

```mermaid
stateDiagram-v2
    state "0 Playing" as s0
    state "1 Script finished" as s1
    state "-1 / -2 Cancelled" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s1: tick [next_is_end]
    s0 --> s0: tick [!next_is_end]
    s2 --> s3: tick
    s0 --> s2: cancel
    s1 --> s2: cancel
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Playing | `0` | initial | The help script is running: each call shows the local player the next help text. |  |
| 1 Script finished | `1` | normal | No case handles 1. The record stays allocated until -1 or -2 is written from outside. |  |
| -1 / -2 Cancelled | `-1` | normal | The next call frees the record. |  |
| Freed |  | final | The player gets no more profession help texts from this queue. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Playing | tick | `next_is_end` | 1 Script finished | The last help text of the script was shown (when help is on), so the queue stops and the record idles. | `posted += (help_on && msg_valid)`<br>`step++` | `he_PostEntityMessage` | `he_RunEvent0x83TextQueue.c:49` |
| 1 | 0 Playing | tick | `!next_is_end` | 0 Playing | The player gets the current help text, if help is on, and the next one is planned. Copies gm_GameTime to +0x52, then overwrites +0x52, +0x56 and +0x58 with when, dur and arg of the next step. | `posted += (help_on && msg_valid)`<br>`step++` | `he_PostEntityMessage` | `he_RunEvent0x83TextQueue.c:48` |
| 2 | -1 / -2 Cancelled | tick |  | Freed | The cancelled action is released on its next call; nothing else happens. |  | `he_FreeAction` | `he_RunEvent0x83TextQueue.c:33` |
| 3 | 0 Playing | cancel |  | -1 / -2 Cancelled | Code outside this handler cancels the action by writing -1 or -2 to action_state. |  |  | `he_RunEvent0x83TextQueue.c:31` |
| 4 | 1 Script finished | cancel |  | -1 / -2 Cancelled | Code outside this handler cancels the action by writing -1 or -2 to action_state. |  |  | `he_RunEvent0x83TextQueue.c:31` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunEvent0x83TextQueue(action) | One call from he_RunQueuedActions through the handler table. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `help_on` | input | bool | 1 |  | io_OptHelpEvents != 0. |
| `msg_valid` | input | bool | 1 |  | msg of the current step is neither 0 nor -1. |
| `next_is_end` | input | bool | 0 |  | msg of the following step is 0 (end of script). |
| `step` | internal | int | 0 | 0.. | f_ac (+0xac): index into he_HelpEvents. |
| `posted` | output | int | 0 |  | Number of help texts posted with kind 0x5f9. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunEvent0x83TextQueue` | C source | RELOC | GOLDTL `0x005700d0` | [`he_RunEvent0x83TextQueue.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunEvent0x83TextQueue.c) |
| `he_OpenProfessionHelpEvents` | C source | RELOC | GOLDTL `0x00570000` | [`he_OpenProfessionHelpEvents.c`](../../../../src/Develop/DieGildeAddOn/game/he_OpenProfessionHelpEvents.c) |

## Notes

- GOLD 0x00567d20, GOLDTL 0x005700d0 and GOLDDETL 0x00556090 are RELOC with the same size.
- he_OpenProfessionHelpEvents picks the script by the local player's profession class (help_events_hw, help_events_alpa, help_events_kirche, help_events_wirt, help_events_dieb) and seeds +0x52, +0x56 and +0x58 from the first step (he_OpenProfessionHelpEvents.c:43).
- The writer of -1 / -2 is outside this function.

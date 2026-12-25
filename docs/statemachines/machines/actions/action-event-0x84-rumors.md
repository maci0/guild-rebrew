# Event 0x84: rumor hint messages

Generated from [`data/actions/action-event-0x84-rumors.json`](../../data/actions/action-event-0x84-rumors.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Posts the 27 hint texts (indices 0 to 0x1a of the shuffled order in he_RumorMessageOrder) to the local player, one every 8 to 11 hours (gm_RandomMod(4) + 8), while the hints option is on. With hints off it only checks once per hour. After the last text the action parks in state 1.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-event-0x84-rumors)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 6 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Event 0x84: rumor hint messages](../../svg/actions/action-event-0x84-rumors.svg)

```mermaid
stateDiagram-v2
    state "0 Posting" as s0
    state "1 All posted" as s1
    state "-1 / -2 Cancelled" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s0: tick [!hints_on]
    s0 --> s0: tick [hints_on && index ＜ 0x1a]
    s0 --> s1: tick [hints_on && index ≥ 0x1a]
    s2 --> s3: tick
    s0 --> s2: cancel
    s1 --> s2: cancel
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Posting | `0` | initial | Hint texts are still left: each call shows the local player the next one when hints are enabled. |  |
| 1 All posted | `1` | normal | No case handles 1. The record stays allocated until -1 or -2 is written from outside. |  |
| -1 / -2 Cancelled | `-1` | normal | The next call frees the record. |  |
| Freed |  | final | The player gets no more hints from this action. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Posting | tick | `!hints_on` | 0 Posting | The player has switched hints off, so no hint is shown and the option is checked again in an hour. +0x52 = now, gm_AddTime(+0x52, 1, 0, 0). |  | `gm_AddTime` | `he_RunEvent0x84Rumors.c:43` |
| 1 | 0 Posting | tick | `hints_on && index < 0x1a` | 0 Posting | The player gets the next hint, and another follows in 8 to 11 hours. +0x52 = now, gm_AddTime(+0x52, gm_RandomMod(4) + 8, 0, 0). | `index++`<br>`posted++` | `he_PostEntityMessage` `gm_RandomMod` `gm_AddTime` | `he_RunEvent0x84Rumors.c:35` |
| 2 | 0 Posting | tick | `hints_on && index >= 0x1a` | 1 All posted | Index passes 0x1a. The time at +0x52 is still rearmed. | `index++`<br>`posted++` | `he_PostEntityMessage` `gm_RandomMod` `gm_AddTime` | `he_RunEvent0x84Rumors.c:37` |
| 3 | -1 / -2 Cancelled | tick |  | Freed | The cancelled action is released on its next call; nothing else happens. |  | `he_FreeAction` | `he_RunEvent0x84Rumors.c:23` |
| 4 | 0 Posting | cancel |  | -1 / -2 Cancelled | Code outside this handler cancels the action by writing -1 or -2 to action_state. |  |  | `he_RunEvent0x84Rumors.c:21` |
| 5 | 1 All posted | cancel |  | -1 / -2 Cancelled | Code outside this handler cancels the action by writing -1 or -2 to action_state. |  |  | `he_RunEvent0x84Rumors.c:21` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunEvent0x84Rumors(action) | One call from he_RunQueuedActions through the handler table. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hints_on` | input | bool | 1 |  | io_OptHints != 0. |
| `index` | internal | int | 0 | 0..27 | f_ac (+0xac): next entry of he_RumorMessageOrder. |
| `posted` | output | int | 0 |  | Number of texts posted with kind 0x5f9. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunEvent0x84Rumors` | C source | RELOC | GOLDTL `0x00570250` | [`he_RunEvent0x84Rumors.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunEvent0x84Rumors.c) |
| `he_InitEvent0x84Rumors` | C source | RELOC | GOLDTL `0x005701d0` | [`he_InitEvent0x84Rumors.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitEvent0x84Rumors.c) |

## Notes

- GOLD 0x00567ea0, GOLDTL 0x00570250 and GOLDDETL 0x00556210 are RELOC with the same size.
- he_InitEvent0x84Rumors shuffles the order with gm_GenerateShuffledIndices(0x1a, he_RumorMessageOrder) and sets the first call to 8:00 today, or 8:00 four days later when a kind 0x83 action exists (he_InitEvent0x84Rumors.c:20). The shuffle fills entries 0 to 0x19 only (gm_GenerateShuffledIndices.c, RELOC), while the run handler posts entries 0 through 0x1a. he_RumorMessageOrder is int[26] at GOLDTL 0x0077e020 in zero-filled data; entry 0x1a (0x0077e088) has no reference in the binary, so it reads 0 and the last post repeats rumor text txt_TextEntries[0x209c]. A player sees 27 rumors, one of them twice.
- The writer of -1 / -2 is outside this function.

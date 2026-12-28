# Anschwaerzen (denigration) verdict, kind 47

Generated from [`data/actions/he-run-skill-duel-event.json`](../../data/actions/he-run-skill-duel-event.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_State.he_ActionSlots)](action-record-lifecycle.md)

One character speaks ill of another in front of a third, and the third decides whether to believe it. Runs action kind 47 (0x2f), HE_ANSCHWAERZEN_MSG (message about denigrating someone) in he_ActionNames. f_b0 is the denigrator (called attacker here), f_ac the denigrated (defender), f_b4 the decider. A human decider gets a popup with a 24 hour deadline; otherwise or after a timeout the result is rolled from gm_CalcSkillDuelScore. The result is posted to the denigrator and applied as favor changes with cm_RequestCopyEntityData.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-skill-duel-event)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 19 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Anschwaerzen (denigration) verdict, kind 47](../../svg/actions/he-run-skill-duel-event.svg)

```mermaid
stateDiagram-v2
    state "0 Open popup" as s0
    state "1 Wait for decision" as s1
    state "2 Resolve by roll" as s2
    state "-2 Abort requested" as s3
    state "Freed" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s3: abort
    s3 --> s4: step
    any_state --> s2: cancel
    s0 --> s4: step [!parties_ok]
    s1 --> s4: step [!parties_ok]
    s2 --> s4: step [!parties_ok]
    s0 --> s4: step [!decider_human && roll_wins]
    s0 --> s4: step [!decider_human]
    s0 --> s4: step [!popup_ok]
    s0 --> s1: step
    s1 --> s4: step [!decider_human && roll_wins]
    s1 --> s4: step [!decider_human]
    s1 --> s2: step [deadline_passed]
    s1 --> s1: step [!prompt_active || button == -1]
    s1 --> s4: step [button == 2]
    s1 --> s4: step [button == 1]
    s1 --> s4: step
    s2 --> s4: step [roll_wins]
    s2 --> s4: step
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Open popup | `0` | initial | Someone has spoken ill of a character; the decider has not been asked yet. he_StartSkillDuelEvent sets the due time to the current game time. |  |
| 1 Wait for decision | `1` | normal | The deciding player sees the popup and has 24 hours to say whether he believes it. |  |
| 2 Resolve by roll | `2` | normal | Nobody decides by hand, so the dice and the skills of denigrator and denigrated decide. Entered on timeout, on cancel (-1) or when the decider is not a human player. |  |
| -2 Abort requested | `-2` | normal | The event was aborted from outside; nobody gets a result. |  |
| Freed |  | final | The action is over: he_FreeHandlungsEinheit released the record and its slot can be reused. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | abort |  | -2 Abort requested | The game aborts the event, for example because a participant's actions were cleared. |  |  | `he_RunSkillDuelEvent:15` |
| 1 | -2 Abort requested | step |  | Freed | Aborted: the record is released and an open popup is closed. No relation changes. |  | `he_FreeHandlungsEinheit` `he_CloseForm` | `he_RunSkillDuelEvent:17` |
| 2 | any state | cancel |  | 2 Resolve by roll | The next call rewrites -1 to 2 before the switch. |  |  | `he_RunSkillDuelEvent:25` |
| 3 | 0 Open popup | step | `!parties_ok` | Freed | One of the three characters no longer exists, so the matter is dropped before a popup opens. |  | `he_FreeHandlungsEinheit` | `he_RunSkillDuelEvent:17` |
| 4 | 1 Wait for decision | step | `!parties_ok` | Freed | One of the three characters vanished while the popup was open: popup closed, no result. |  | `he_FreeHandlungsEinheit` `he_CloseForm` | `he_RunSkillDuelEvent:17` |
| 5 | 2 Resolve by roll | step | `!parties_ok` | Freed | One of the three characters vanished before the roll: no result. |  | `he_FreeHandlungsEinheit` | `he_RunSkillDuelEvent:17` |
| 6 | 0 Open popup | step | `!decider_human && roll_wins` | Freed | A computer decider gets no popup and the dice favor the denigrator, so the denigrated loses 20 favor points with the decider. State is forced to 2 and resolved in the same call. | `result = 1` | `gm_CalcSkillDuelScore` `gm_RandomFloat01` `he_PostEntityMessage` `cm_RequestCopyEntityData` `he_FreeHandlungsEinheit` | `he_RunSkillDuelEvent:94` |
| 7 | 0 Open popup | step | `!decider_human` | Freed | A computer decider gets no popup. The dice went against the denigrator: denigrator and decider lose 15 favor points toward each other. | `result = 2` | `gm_CalcSkillDuelScore` `gm_RandomFloat01` `he_PostEntityMessage` `cm_RequestCopyEntityData` `he_FreeHandlungsEinheit` | `he_RunSkillDuelEvent:94` |
| 8 | 0 Open popup | step | `!popup_ok` | Freed | The popup could not be opened, so the event ends without a decision. |  | `d2_CreateActionPopupSlot` `he_FreeHandlungsEinheit` | `he_RunSkillDuelEvent:31` |
| 9 | 0 Open popup | step |  | 1 Wait for decision | The deciding player is asked. Popup with text 0x1763, deadline 24 hours, sound _NACHRICHTEN_HS_20. |  | `d2_CreateActionPopupSlot` `d2_SetForm` `io_Text` `gm_AddTime` `d3snd_PlaySoundEffect` | `he_RunSkillDuelEvent:40` |
| 10 | 1 Wait for decision | step | `!decider_human && roll_wins` | Freed | The decider stopped being a human player while the popup was open; the dice decide for the denigrator. | `result = 1` | `gm_CalcSkillDuelScore` `gm_RandomFloat01` `he_PostEntityMessage` `cm_RequestCopyEntityData` `he_FreeHandlungsEinheit` | `he_RunSkillDuelEvent:94` |
| 11 | 1 Wait for decision | step | `!decider_human` | Freed | The decider stopped being a human player while the popup was open; the dice decide against the denigrator. | `result = 2` | `gm_CalcSkillDuelScore` `gm_RandomFloat01` `he_PostEntityMessage` `cm_RequestCopyEntityData` `he_FreeHandlungsEinheit` | `he_RunSkillDuelEvent:94` |
| 12 | 1 Wait for decision | step | `deadline_passed` | 2 Resolve by roll | The player did not answer in time. The popup closes and the next call lets the dice decide. |  | `he_CloseForm` | `he_RunSkillDuelEvent:45` |
| 13 | 1 Wait for decision | step | `!prompt_active \|\| button == -1` | 1 Wait for decision | The popup is open but the player has not pressed a button yet. |  |  | `he_RunSkillDuelEvent:48` |
| 14 | 1 Wait for decision | step | `button == 2` | Freed | The player believes the denigrator: the denigrator is told (text 0x1764) and the decider's favor toward the denigrated drops by 20. | `result = 1` | `he_PostEntityMessage` `cm_RequestCopyEntityData` `he_CloseForm` `he_FreeHandlungsEinheit` | `he_RunSkillDuelEvent:50` |
| 15 | 1 Wait for decision | step | `button == 1` | Freed | The player does not believe the denigrator: the denigrator is told (text 0x1765) and denigrator and decider lose 15 favor points toward each other. | `result = 2` | `he_PostEntityMessage` `cm_RequestCopyEntityData` `he_CloseForm` `he_FreeHandlungsEinheit` | `he_RunSkillDuelEvent:62` |
| 16 | 1 Wait for decision | step |  | Freed | Other button values close without a result. |  | `he_CloseForm` `he_FreeHandlungsEinheit` | `he_RunSkillDuelEvent:75` |
| 17 | 2 Resolve by roll | step | `roll_wins` | Freed | The roll plus the skill score reaches 1.0: decided for the denigrator, same effects as the player's button 2. | `result = 1` | `gm_CalcSkillDuelScore` `gm_RandomFloat01` `he_PostEntityMessage` `cm_RequestCopyEntityData` `he_FreeHandlungsEinheit` | `he_RunSkillDuelEvent:82` |
| 18 | 2 Resolve by roll | step |  | Freed | The roll falls short: decided against the denigrator, same effects as the player's button 1. | `result = 2` | `gm_CalcSkillDuelScore` `gm_RandomFloat01` `he_PostEntityMessage` `cm_RequestCopyEntityData` `he_FreeHandlungsEinheit` | `he_RunSkillDuelEvent:88` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | he_RunSkillDuelEvent() | One call of the run handler for this action record. |
| `cancel` | action_state = -1 | Cancel request. It forces the automatic resolution in state 2. |
| `abort` | action_state = -2 | Abort request. Frees without a result. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `parties_ok` | input | bool | 1 |  | The records of the denigrated, the denigrator and the decider all resolve. |
| `decider_human` | input | bool | 1 |  | entity_state of the decider is 6 or 7. |
| `popup_ok` | input | bool | 1 |  | d2_CreateActionPopupSlot filled the slot pointer at +0x74. |
| `deadline_passed` | input | bool | 0 |  | gm_CompareGameTime(now, due at +0x52) > 0. |
| `prompt_active` | input | bool | 0 |  | he_ActivePromptActorId equals the id of this popup. |
| `button` | input | int | -1 | 1 = does not believe the denigrator, 2 = believes the denigrator, -1 = none yet | d2_DialogButtonAction. |
| `roll_wins` | input | bool | 0 |  | gm_RandomFloat01() + gm_CalcSkillDuelScore(attacker, defender, 4) >= 1.0. |
| `result` | output | int | 0 | 0 = none, 1 = text 0x1764, favor of decider toward the denigrated -20, 2 = text 0x1765, favor between denigrator and decider -15 both ways | Whom the decider believed. 1: the denigrator, and the denigrated loses favor with the decider. 2: not the denigrator, and denigrator and decider lose favor with each other. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunSkillDuelEvent` | C source | EXACT | GOLDTL `0x0054b450` | [`he_events.c`](../../../../src/Develop/DieGildeAddOn/messages/he_events.c) |

## Notes

- When the decider stops being a human player while the state 1 popup is open, the forced jump to state 2 at he_RunSkillDuelEvent:25 does not close it; he_FreeHandlungsEinheit runs with the slot still set.
- The abort path frees the record first and reads the slot pointer at +0x74 afterwards (he_RunSkillDuelEvent:17-19).

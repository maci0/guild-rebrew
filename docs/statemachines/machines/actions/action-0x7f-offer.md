# Action 0x7f: offer of money at the cost of health

Generated from [`data/actions/action-0x7f-offer.json`](../../data/actions/action-0x7f-offer.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

A character receives an offer and has 8 hours to take it: whoever accepts earns money and loses health. Runs kind 0x7f, which has no name in he_ActionNames and no known original name. Between 9:00 and 11:45 it creates a kind 0x7e action, the question box for a waiting 0x7f record (he_StartMeisterpruefungNotice, he_RunMeisterpruefungNoticePrompt), for the entity at +0xac that carries this record's serial. If the player answers yes, the box sets the accept flag at +0xb0, the owner of the record loses health and the entity at +0xac receives 6 percent of the owner's wealth scaled by skill 3. Otherwise a refusal message is posted.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x7f-offer)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 5 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Action 0x7f: offer of money at the cost of health](../../svg/actions/action-0x7f-offer.svg)

```mermaid
stateDiagram-v2
    state "0 Scheduled" as s0
    state "1 Prompt open" as s1
    state "-2 Owner invalid" as s2
    state "Freed" as s3
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: tick
    s1 --> s3: tick [accepted]
    s1 --> s3: tick
    any_state --> s2: cancel
    s2 --> s3: tick
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Scheduled | `0` | initial | due hour = 9 + gm_RandomMod(3), minute = 15 * gm_RandomMod(4), +0xb0 = 0. |  |
| 1 Prompt open | `1` | normal | The character has been asked and has 8 hours to accept. due_time = now + 8 hours. |  |
| -2 Owner invalid | `-2` | normal | The character who got the offer no longer exists. Set by he_CancelInvalidBuildingAction. |  |
| Freed |  | final | The offer is settled, accepted or not. he_FreeAction cleared the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Scheduled | tick |  | 1 Prompt open | Request for a kind 0x7e action: owner +0xac, code 9, due in 2 hours, this serial as link. |  | `cm_SendCopyEntityData` `gm_AddTime` | `he_RunAction0x7f:23` |
| 1 | 1 Prompt open | tick | `accepted` | Freed | The offer was accepted and earns money at the cost of health; more of skill 3 means more money and less damage. f = max(skill 3, 0.1). Health delta of the owner = -(health * (1 - f) * 0.5). Amount = wealth * f * 0.06, credited to the entity at +0xac and named in message 0x10ba. | `paid = 1` | `gm_GetEntitySkill` `gm_CalcPersonWealth` `gm_ApplyEntityHealthDelta` `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` `he_FreeAction` | `he_RunAction0x7f:43` |
| 2 | 1 Prompt open | tick |  | Freed | The player did not accept within 8 hours (or refused). The entity gets the refusal text 0x10bb and nothing is paid. | `declined_msg = 1` | `io_FormatTextBuffer` `he_PostEntityMessage` `he_FreeAction` | `he_RunAction0x7f:49` |
| 3 | any state | cancel |  | -2 Owner invalid | The owner of this action no longer exists or its entity slot was reused. The framework marks the action as cancelled so the handler can clean up. Kind 0x7f is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 4 | -2 Owner invalid | tick |  | Freed | Any state outside 0..1 frees the record. |  | `he_FreeAction` | `he_RunAction0x7f:49` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunDueActions dispatch | One call of the dispatch handler, made when gm_GameTime has passed due_time (+0x52). |
| `cancel` | he_CancelInvalidBuildingAction | The owner entity slot no longer matches the record or is empty: the framework writes action_state = -2 and due_time = now before the next dispatch. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `accepted` | input | bool | 0 |  | f_b0 (+0xb0): set to 1 by he_RunMeisterpruefungNoticePrompt:36 on the record found by house and serial. |
| `paid` | output | bool | 0 |  | 1 after the reward was credited to the entity at +0xac with cm_RequestTransferCurrencyNoKill(+0xac, -1, town, amount) and named in message 0x10ba. |
| `declined_msg` | output | bool | 0 |  | 1 after message 0x10bb. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAction0x7f` | C source | RELOC | GOLDTL `0x0055a5b0` | [`he_RunAction0x7f.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAction0x7f.c) |
| `he_AllocAction0x7f` | C source | RELOC | GOLDTL `0x0055a540` | [`he_AllocAction0x7f.c`](../../../../src/Develop/DieGildeAddOn/game/he_AllocAction0x7f.c) |
| `he_RunMeisterpruefungNoticePrompt` | C source | RELOC | GOLDTL `0x0055a3d0` | [`he_RunMeisterpruefungNoticePrompt.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunMeisterpruefungNoticePrompt.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- Only he_RunMeisterpruefungNoticePrompt:35-36 of he_RunMeisterpruefungNoticePrompt (the write of +0xb0) were read for this machine.
- Kind 0x7e is the question box for a waiting 0x7f record; its "yes" sets +0xb0 of that record. The 0x7e handlers carry Meisterpruefung (master craftsman exam) names, but kinds 0x24 to 0x26 run that exam. No original name of the offer was found; the texts here are 0x10ba and 0x10bb.

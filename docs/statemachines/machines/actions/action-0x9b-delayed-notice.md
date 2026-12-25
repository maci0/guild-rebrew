# Action 0x9b: skills halved for 48 hours

Generated from [`data/actions/action-0x9b-delayed-notice.json`](../../data/actions/action-0x9b-delayed-notice.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

A character stabbed with a paralysing poison by a hired assassin (texts _MN_SCHLEICHENDE_LAEHMUNG, creeping paralysis) has weaker skills for two days. Kind 0x9b, registered by he_RegisterAssassinHandlers, no name in he_ActionNames. he_TryTriggerAction0x9b creates it for the victim (+0xac) after two skill checks, with the owner of the assassin's building at +0xb0. While the record exists gm_GetEntitySkill multiplies the victim's skills by 0.5, or by 0.75 with special object 0x2c4 (Antidote), and he_HasNoActiveAction0x9b blocks a second one. After 48 hours the dispatch posts text 0x4035 to the victim and text 0x4036 to the entity at +0xb0, then frees the record.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x9b-delayed-notice)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 3 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Action 0x9b: skills halved for 48 hours](../../svg/actions/action-0x9b-delayed-notice.svg)

```mermaid
stateDiagram-v2
    state "0 Skills halved" as s0
    state "-2 Owner invalid" as s1
    state "Freed" as s2
    [*] --> s0
    s0 --> s2: tick
    s0 --> s1: cancel
    s1 --> s2: tick
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Skills halved | `0` | initial | The victim's skills count only half (three quarters with special object 0x2c4, Antidote), because gm_GetEntitySkill looks for this action. The effect lasts until due_time = creation + 48 hours, sent with cm_SendSetHE(0). |  |
| -2 Owner invalid | `-2` | normal | The character who owns the record no longer exists, so no messages are sent. Set by he_CancelInvalidBuildingAction. |  |
| Freed |  | final | The victim has the full skills back. he_FreeAction cleared the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Skills halved | tick |  | Freed | Two days have passed and the victim's skills return to normal. The victim gets text 0x4035 'Your poisoning ends!' and the other party text 0x4036 'Your attempt at poisoning!', both saying the paralysing poison has lost its effect, then the record is removed. | `notices = first_found + second_found` | `io_FormatTextBuffer` `he_PostEntityMessage` `he_FreeAction` | `he_RunAction0x9b:10` |
| 1 | 0 Skills halved | cancel |  | -2 Owner invalid | The owner of this action no longer exists or its entity slot was reused. The framework marks the action as cancelled so the handler can clean up. Kind 0x9b is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 2 | -2 Owner invalid | tick |  | Freed | Any nonzero state frees without messages. |  | `he_FreeAction` | `he_RunAction0x9b:21` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunDueActions dispatch | One call of the dispatch handler, made when gm_GameTime has passed due_time (+0x52). |
| `cancel` | he_CancelInvalidBuildingAction | The owner entity slot no longer matches the record or is empty: the framework writes action_state = -2 and due_time = now before the next dispatch. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `first_found` | input | bool | 1 |  | The victim still exists: gm_LookupEntityRecordById(+0xac) != 0. |
| `second_found` | input | bool | 1 |  | The owner of the assassin's building still exists: gm_LookupEntityRecordById(+0xb0) != 0. |
| `notices` | output | int | 0 |  | Messages posted. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAction0x9b` | C source | RELOC | GOLDTL `0x00577790` | [`he_RunAction0x9b.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAction0x9b.c) |
| `he_StartAction0x9b` | C source | RELOC | GOLDTL `0x00577730` | [`he_StartAction0x9b.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAction0x9b.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- he_RunAction0x9b:17 dereferences p1 when only p2 was found. The handler has no replica check, so every peer posts the messages.
- he_TryTriggerAction0x9b compares skill 2 and skill 3 of the building owner with half of those of the victim plus a random part. On failure nothing is created and texts 0x4032 (to the client: the assassin failed) and 0x4034 (to the victim: the attack was fended off) are posted; on success texts 0x4031 (the victim keeps half the talent values for the next 2 rounds) and 0x4033 (the victim was stabbed with a poisoned dagger). Text 0x4030, used by d2_RunSchleichendeLaehmungDialog, says the target is already paralysed. All read from the game's text data.

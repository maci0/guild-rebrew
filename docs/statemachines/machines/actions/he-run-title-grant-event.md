# Title grant announcement (Titel = title)

Generated from [`data/actions/he-run-title-grant-event.json`](../../data/actions/he-run-title-grant-event.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 105 on the client of the receiving house only. Announces a new title or citizenship of character f_b0 in a popup with speech (and a fanfare when the character is the player's own), applies the title byte once if the character is the player's own, and frees the record when the player confirms. Read from native code because the C body is SIZE_MISMATCH. Kind 0x69 is HE_TITEL_VERGABE (granting of a title) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-title-grant-event)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 15 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Title grant announcement (Titel = title)](../../svg/actions/he-run-title-grant-event.svg)

```mermaid
stateDiagram-v2
    state "0 Show announcement" as s0
    state "1 Wait for confirmation" as s1
    state "-1/-2 Cancel requested" as s2
    state "Freed" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s2: cancel
    s0 --> s0: step [!is_local || !in_world || !due]
    s1 --> s1: step [!is_local || !in_world || !due]
    s2 --> s2: step [!is_local || !in_world || !due]
    s2 --> s3: step
    s0 --> s3: step [!valid]
    s1 --> s3: step [!valid]
    s0 --> s3: step [!popup_ok]
    s0 --> s1: step [own_character]
    s0 --> s1: step
    s1 --> s0: step [popup_lost]
    s1 --> s1: step [!prompt_active && !modal]
    s1 --> s3: step [button == 2]
    s1 --> s3: step [modal && hud_is_popup]
    s1 --> s1: step
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Show announcement | `0` | initial | A title or citizenship was granted and the receiving player's client still has to show the announcement. | [Title applied flag](he-run-title-grant-event-applied.md) |
| 1 Wait for confirmation | `1` | normal | The announcement popup is on screen and the speech plays, with a fanfare before it only for the player's own character. The player has to confirm. |  |
| -1/-2 Cancel requested | `-1, -2` | normal | A cancel or abort request is stored in action_state and is handled on the next call. Closes an open popup and frees. |  |
| Freed |  | final | The action is over: he_FreeAction released the record and its slot can be reused. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | cancel |  | -1/-2 Cancel requested | Someone outside the handler asks the action to stop: the game cancels it (-1) or the entity's actions are cleared (-2). |  |  | `0x00554f6b` |
| 1 | 0 Show announcement | step | `!is_local \|\| !in_world \|\| !due` | 0 Show announcement | Not this client's house, not in the world view, or not due: return. |  |  | `0x00554f2a` |
| 2 | 1 Wait for confirmation | step | `!is_local \|\| !in_world \|\| !due` | 1 Wait for confirmation | The popup stays as it is while the client is not in the world view or the due time has not come. |  |  | `0x00554f2a` |
| 3 | -1/-2 Cancel requested | step | `!is_local \|\| !in_world \|\| !due` | -1/-2 Cancel requested | The three gates come before the cancel test. |  |  | `0x00554f2a` |
| 4 | -1/-2 Cancel requested | step |  | Freed | Cancelled: an open announcement is closed and the record released. |  | `d2_CloseActionPopup` `he_FreeAction` | `0x00555419` |
| 5 | 0 Show announcement | step | `!valid` | Freed | The house or the honoured character no longer exists, so there is nothing to announce. |  | `he_FreeAction` | `0x00554f7d` |
| 6 | 1 Wait for confirmation | step | `!valid` | Freed | The house or the honoured character vanished while the popup was open: it is closed. |  | `d2_CloseActionPopup` `he_FreeAction` | `0x00554f7d` |
| 7 | 0 Show announcement | step | `!popup_ok` | Freed | The popup could not be created; the announcement is dropped. |  | `d2_CreateActionPopupSlot` `he_FreeAction` | `0x00555046` |
| 8 | 0 Show announcement | step | `own_character` | 1 Wait for confirmation | The player learns that his own character has a new title or citizenship, and the title takes effect. Popup SPECIAL\TITEL (0x5fd). If f_b4 is 0 the title byte f_ac is written to character field 0xd and f_b4 becomes 1. Text by title: 9 = 0x42a3, 8 = 0x42a1, 7 = 0x429f, 2 = 0x1618 (citizenship), else 0x1617. Fanfare short for titles up to 3, medium for 4 and 5, long from 6. | `applied = 1` | `d2_CreateActionPopupSlot` `d2_CenterDialogWindows` `d2_SetForm` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `io_AppendText` `d3snd_QueueSound` | `0x0055540d` |
| 9 | 0 Show announcement | step |  | 1 Wait for confirmation | The player learns that another character has a new title or citizenship. Popup SPECIAL\TITEL_ANDERE (0x5fe). Text by title: 9 = 0x42a4, 8 = 0x42a2, 7 = 0x42a0, 2 = 0x161b, else 0x161a. |  | `d2_CreateActionPopupSlot` `d2_CenterDialogWindows` `d2_SetForm` `io_AppendText` `d3snd_QueueSound` | `0x0055540d` |
| 10 | 1 Wait for confirmation | step | `popup_lost` | 0 Show announcement | The announcement disappeared before the player confirmed it, so it is shown again. The slot pointer is 0: action_state = 0. |  |  | `0x00554fa4` |
| 11 | 1 Wait for confirmation | step | `!prompt_active && !modal` | 1 Wait for confirmation | The popup is not the active prompt and no modal action is running: keep waiting. |  |  | `0x00554fbf` |
| 12 | 1 Wait for confirmation | step | `button == 2` | Freed | The player pressed the confirm button: the popup closes and the event is over. |  | `d2_CloseActionPopup` `he_FreeAction` | `0x00554fd1` |
| 13 | 1 Wait for confirmation | step | `modal && hud_is_popup` | Freed | The player did something else in the interface, which closes the announcement. d2_UiActionModalActive is cleared first. |  | `d2_CloseActionPopup` `he_FreeAction` | `0x00554ff9` |
| 14 | 1 Wait for confirmation | step |  | 1 Wait for confirmation | A button other than confirm, or a modal action on another HUD slot: keep waiting. |  |  | `0x00554fe6` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | he_RunTitleGrantEvent() | One call of the run handler for this action record. |
| `cancel` | action_state = -1 or -2 | A cancel (-1) or abort (-2) request is written to action_state from outside, for example by cm_SendSetHE(-1) or by the code that clears an entity's actions. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_local` | input | bool | 1 |  | gm_LocalPlayerSlot equals the record's house. |
| `in_world` | input | bool | 1 |  | gm_InWorldHud is nonzero. |
| `due` | input | bool | 1 |  | gm_CompareGameTime(due at +0x52, now) is not 1. |
| `valid` | input | bool | 1 |  | The house slot has a valid index and character f_b0 resolves. |
| `popup_ok` | input | bool | 1 |  | The slot pointer at +0x74 is set after d2_CreateActionPopupSlot. |
| `popup_lost` | input | bool | 0 |  | In state 1 the slot pointer at +0x74 is zero. |
| `prompt_active` | input | bool | 0 |  | he_ActivePromptActorId equals the popup id. |
| `modal` | input | bool | 0 |  | d2_UiActionModalActive. |
| `hud_is_popup` | input | bool | 0 |  | tp_d2_ActiveHudSlot equals the slot pointer. |
| `button` | input | int | -1 | 2 = confirm, -1 = none | d2_DialogButtonAction. |
| `own_character` | input | bool | 1 |  | Character f_b0 is the house's own record. |
| `applied` | output | bool | 0 |  | f_b4: the title byte was written to the character. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunTitleGrantEvent` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00554f00` | [`he_RunTitleGrantEvent.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunTitleGrantEvent.c) |

## Sub-machines

- [Title applied flag](he-run-title-grant-event-applied.md): f_b4 of the title grant action guards the write of the new title byte to the player's own character, so that rebuilding the popup (state 1 back to state 0) does not send the change twice. Kind 0x69 is HE_TITEL_VERGABE (granting of a title) in he_ActionNames.

## Notes

- GOLDTL 0x00554f00 and GOLDDETL 0x0053b2b0 are SIZE_MISMATCH (1335 bytes). The control flow of the GoldTL bytes was read in full for the gates, the cancel path, state 1 and the state 0 popup and state write; it agrees with he_RunTitleGrantEvent.c. The sound selection inside state 0 (0x005550a6 to 0x005553f2) was compared against the C body by string references only.
- In state 0 an existing popup (slot pointer set) is reused instead of created.
- The create handler he_InitAction0x69 is not covered by this machine.

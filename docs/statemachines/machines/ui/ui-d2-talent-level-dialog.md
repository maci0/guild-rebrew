# Talent level popup

Generated from [`data/ui/ui-d2-talent-level-dialog.json`](../../data/ui/ui-d2-talent-level-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md) / [Action popup focus](ui-d2-action-popup-focus.md)

Action handler that tells the local player about a new talent level (form SPECIAL\TALENT_STUFE). It creates an action popup with a fanfare and spoken lines, waits until the player opens and dismisses it, then frees the action.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-talent-level-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 11 | `action->state (+0x70)` |

Reviewed: a second reader compared every transition with the code.

![Talent level popup](../../svg/ui/ui-d2-talent-level-dialog.svg)

```mermaid
stateDiagram-v2
    state "0 Not announced yet" as s0
    state "1 Popup waiting for the player" as s1
    state "Action freed" as s2
    [*] --> s0
    s0 --> s0: tick [!(is_local && in_world && due)]
    s1 --> s1: tick [!(is_local && in_world && due)]
    s0 --> s2: tick [cancelled]
    s1 --> s2: tick [cancelled]
    s0 --> s2: tick [!popup_ok]
    s0 --> s1: tick
    s1 --> s0: tick [!popup_ok]
    s1 --> s1: tick [!touched]
    s1 --> s2: tick [ok_pressed]
    s1 --> s2: tick [modal_dismiss]
    s1 --> s1: tick
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Not announced yet | `0` | initial | The talent level was gained but the player has not been told. |  |
| 1 Popup waiting for the player | `1` | normal | A popup button sits in the bar. Opening it shows the talent name and the new level. |  |
| Action freed |  | final | The popup is gone and the action record was released. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Not announced yet | tick | `!(is_local && in_world && due)` | 0 Not announced yet | Only the local player in the world view gets the popup, and only once the action is due. |  |  | `d2_HandleTalentLevelDialog.c:53` |
| 1 | 1 Popup waiting for the player | tick | `!(is_local && in_world && due)` | 1 Popup waiting for the player | Not the right moment to handle the popup. |  |  | `d2_HandleTalentLevelDialog.c:53` |
| 2 | 0 Not announced yet | tick | `cancelled` | Action freed | The action was cancelled or its character is gone before the popup appeared. | `freed = 1` | `he_FreeAction` | `d2_HandleTalentLevelDialog.c:127` |
| 3 | 1 Popup waiting for the player | tick | `cancelled` | Action freed | The action was cancelled or its character is gone. The popup is removed. | `freed = 1` | `d2_CloseActionPopup` `he_FreeAction` | `d2_HandleTalentLevelDialog.c:128` |
| 4 | 0 Not announced yet | tick | `!popup_ok` | Action freed | No popup slot could be created (all 16 in use), so the notice is dropped. | `freed = 1` | `d2_CreateActionPopupSlot` `he_FreeAction` | `d2_HandleTalentLevelDialog.c:103` |
| 5 | 0 Not announced yet | tick |  | 1 Popup waiting for the player | The popup is created. A fanfare plays, the talent is named by voice (_TALENT_MAIN) and the level line follows (_TALENT_STUFE below level 6, _TALENT_MAX at the top level). |  | `d2_CreateActionPopupSlot` `d2_CenterDialogWindows` `d2_SetForm` `io_AppendText` `d3snd_QueueSound` | `d2_HandleTalentLevelDialog.c:100` |
| 6 | 1 Popup waiting for the player | tick | `!popup_ok` | 0 Not announced yet | The popup slot was lost. The notice starts over. |  |  | `d2_HandleTalentLevelDialog.c:76` |
| 7 | 1 Popup waiting for the player | tick | `!touched` | 1 Popup waiting for the player | The player has not interacted with the popup. |  |  | `d2_HandleTalentLevelDialog.c:80` |
| 8 | 1 Popup waiting for the player | tick | `ok_pressed` | Action freed | The player pressed the accept button of the popup. | `freed = 1` | `d2_CloseActionPopup` `he_FreeAction` | `d2_HandleTalentLevelDialog.c:84` |
| 9 | 1 Popup waiting for the player | tick | `modal_dismiss` | Action freed | The popup was shown as a modal notice and the player dismissed it. The modal marker is cleared. | `freed = 1` | `d2_CloseActionPopup` `he_FreeAction` | `d2_HandleTalentLevelDialog.c:95` |
| 10 | 1 Popup waiting for the player | tick |  | 1 Popup waiting for the player | Some other button or popup was involved. This one keeps waiting. |  |  | `d2_HandleTalentLevelDialog.c:89` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | Action handler call | The action system calls the handler of the talent level notice on each of its update passes. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_local` | input | bool | 1 |  | The action's entity slot is the local player. |
| `in_world` | input | bool | 1 |  | gm_InWorldHud is set. |
| `due` | input | bool | 1 |  | The action's start time has been reached. |
| `cancelled` | input | bool | 0 |  | The action state is -1 or -2, or the entity no longer exists. |
| `popup_ok` | input | bool | 1 |  | A popup slot exists for the action. |
| `touched` | input | bool | 0 |  | The popup's form is the active prompt, or d2_UiActionModalActive is set, or a button was pressed. |
| `ok_pressed` | input | bool | 0 |  | d2_DialogButtonAction is the accept code (2, GOLD 0). |
| `modal_dismiss` | input | bool | 0 |  | d2_UiActionModalActive is set and this popup is the focused one. |
| `freed` | output | bool | 0 |  | he_FreeAction was called. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_HandleTalentLevelDialog` | C source | RELOC | GOLDTL `0x00555a80` | [`d2_HandleTalentLevelDialog.c`](../../../../src/Develop/Units/d2.v1/d2_HandleTalentLevelDialog.c) |

## Notes

- RELOC in GOLD (0x0054da20), GOLDDETL (0x0053be30) and GOLDTL.
- Text ids: 0x16c8 headline, 0x16c9 + base + kind * 6 talent name, 0x16e6 + level for levels below 6, 0x16ec + kind at the top level, 0x16f1 button line.
- State -2 is a cancel marker: he_CancelInvalidBuildingAction (0x00546be0, RELOC, called from he_RunQueuedActions and he_DispatchFlaggedEvents) writes -2 and stamps +0x52 with the game time when the action's entity (+8) no longer has the owner id (+0xc), has entity type 0xf, or, for kind 0x6a among others, has health 0 or less. The generic -1 writers read here do not cover kind 0x6a (he_AssignActionSlot only kinds 21 and 140, gm_ResetDynastySlot only its own kind lists); other -1 writers were not searched by kind. The handler frees the action on either value.

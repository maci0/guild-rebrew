# Kidnapping action start

Generated from [`data/ui/ui-d2-entfuehrung-start.json`](../../data/ui/ui-d2-entfuehrung-start.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Orders and intrigue dialogs](map-ui-intrigue.md)

Entry point of the Entfuehrung (kidnapping) action of a building. It refuses while the building already runs a kidnapping or still holds a prisoner, cancels stale holding actions, then opens the person picker and the kidnapping dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-entfuehrung-start)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Kidnapping action start](../../svg/ui/ui-d2-entfuehrung-start.svg)

```mermaid
stateDiagram-v2
    state "Not started" as s0
    state "Preconditions" as s1
    state "Refusal message" as s2
    state "Person picker" as s3
    [*] --> s0
    s0 --> s1: start
    s1 --> s0: [blocked]
    s1 --> s2: [kidnap_running]
    s1 --> s2: [holds_prisoner]
    s2 --> s0
    s1 --> s3
    s3 --> s0: picker-closed
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not started |  | initial | The building panel is in control. |  |
| Preconditions |  | choice | Owner, running kidnapping and held prisoner are checked. |  |
| Refusal message |  | choice | A message box with the text at txt_TextEntries[0x19bb] tells the player the action is not possible now. |  |
| Person picker |  | normal | The player chooses a victim among persons matching gm_TargetPersonTypeMask and gm_TargetPersonFilter; the pick opens d2_RunEntfuehrungDialog. | [Office overview target picker](ui-d2-target-picker.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not started | start |  | Preconditions | The action button was pressed. |  |  | `d2_StartEntfuehrungDialog.c:41` |
| 1 | Preconditions | automatic | `blocked` | Not started | The owner of the building is blocked at the moment, so no kidnapping can be started. d2_CheckOwnerBlocked shows a message that says so. |  |  | `d2_StartEntfuehrungDialog.c:41` |
| 2 | Preconditions | automatic | `kidnap_running` | Refusal message | This building is already carrying out a kidnapping. |  | `he_StartHandlungSearch` `d2_ShowModalMessageBox` | `d2_StartEntfuehrungDialog.c:45` |
| 3 | Preconditions | automatic | `holds_prisoner` | Refusal message | This building still holds a captive. Holding actions of this building met earlier in the search whose victim is gone or no longer captive have already been cancelled with cm_SendSetHE; the cancellation is not undone. |  | `he_StartHandlungSearch` `gm_LookupEntityRecordById` `cm_SendSetHE` `d2_ShowModalMessageBox` | `d2_StartEntfuehrungDialog.c:53` |
| 4 | Refusal message | automatic |  | Not started | After the message the action ends. |  |  | `d2_StartEntfuehrungDialog.c:47` |
| 5 | Preconditions | automatic |  | Person picker | Holding actions whose victim is no longer captive are cancelled on the server, the player bar is set up and the picker opens with title text 0x19b8. |  | `he_StartHandlungSearch` `gm_LookupEntityRecordById` `cm_SendSetHE` `io_FormatTextBuffer` `d2_InitPlayerBar` `d2_OpenTargetPicker` `d2_RunEntfuehrungDialog` | `d2_StartEntfuehrungDialog.c:69` |
| 6 | Person picker | picker-closed |  | Not started | The HUD is restored and camera and UI mode end. |  | `d2_RestoreHudAfterDialog` `d3_EndCameraAndUiMode` | `d2_StartEntfuehrungDialog.c:70` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | d2_StartEntfuehrungDialog(building) | The player presses the kidnapping button in the building panel. |
| `picker-closed` | target picker returns | The person picker and the kidnapping dialog have closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `blocked` | input | bool | 0 |  | d2_CheckOwnerBlocked(building) is nonzero: the building's master runs the business and the player is told 'X is taking care of that!' (see character-script-flag). |
| `kidnap_running` | input | bool | 0 |  | An action of type 0x3c exists whose field +0xb4 is this building's id. |
| `holds_prisoner` | input | bool | 0 |  | An action of type 0x3d for this building has a victim record whose byte +0x1b1 is above 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_StartEntfuehrungDialog` | C source | RELOC | GOLDTL `0x005ae960` | [`d2_StartEntfuehrungDialog.c`](../../../../src/Develop/Units/d2.v1/d2_StartEntfuehrungDialog.c) |

## Notes

- Action kind 0x3c is the Entfuehrung (kidnapping) and kind 0x3d is the held victim, see the actions slice.
- The prisoner test reads byte +0x1b1 of the victim record, the block counter that cm_SendBlockCharacter raises while a character is jailed or held captive.

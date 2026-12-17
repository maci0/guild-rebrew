# Action popup focus

Generated from [`data/ui/ui-d2-action-popup-focus.json`](../../data/ui/ui-d2-action-popup-focus.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

Up to 16 action popups (event notices, tutorial pages and similar) sit as buttons on the HUD. At most one is open at a time. Selecting a popup button opens its form and closes the previous one. Popups of a pausing kind stop the game clock while open in single player.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-action-popup-focus)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 5 | `tp_d2_ActiveHudSlot` |

Reviewed: a second reader compared every transition with the code.

![Action popup focus](../../svg/ui/ui-d2-action-popup-focus.svg)

```mermaid
stateDiagram-v2
    state "No popup open" as s0
    state "A popup is open" as s1
    [*] --> s0
    s1 --> s1: update [enabled && other_selected]
    s1 --> s0: update [enabled && active_deselected]
    s0 --> s1: update [enabled && other_selected]
    s0 --> s0: update
    s1 --> s1: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No popup open |  | initial | None of the popups on the HUD is open; the player sees only their buttons. tp_d2_ActiveHudSlot is 0 and all popup forms are hidden. |  |
| A popup is open |  | normal | The player has one popup open, for example an event notice or a tutorial page. tp_d2_ActiveHudSlot points at one of the 16 slots, whose form is visible and in front. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | A popup is open | update | `enabled && other_selected` | A popup is open | The player selected another popup button. The old form is hidden and its button deselected, the new form is shown in front, and the clock is paused if the new popup is of a pausing kind. | `timer_paused = pausing_kind` | `d2_SetFormVisibility` `d2_BringFormToFront` | `d2_UpdateActionPopupFocus.c:51` |
| 1 | A popup is open | update | `enabled && active_deselected` | No popup open | The player deselected the open popup's button. Its form is hidden and a paused clock runs again. | `timer_paused = 0` | `d2_SetFormVisibility` | `d2_UpdateActionPopupFocus.c:40` |
| 2 | No popup open | update | `enabled && other_selected` | A popup is open | The player selected a popup button. Its form is shown in front and the clock is paused for pausing kinds. | `timer_paused = pausing_kind` | `d2_SetFormVisibility` `d2_BringFormToFront` | `d2_UpdateActionPopupFocus.c:51` |
| 3 | No popup open | update |  | No popup open | The player has selected no popup button, so all popups stay closed. |  |  | `d2_UpdateActionPopupFocus.c:37` |
| 4 | A popup is open | update |  | A popup is open | The open popup stays as it is. |  |  | `d2_UpdateActionPopupFocus.c:37` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d2_UpdateActionPopupFocus() | Per frame HUD update. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `enabled` | input | bool | 1 |  | d2_ActionPopupSelectedIndex is not -1. |
| `active_deselected` | input | bool | 0 |  | The open popup's button is no longer selected (control field +0x38 is 0). |
| `other_selected` | input | bool | 0 |  | Another popup slot's button is selected. |
| `pausing_kind` | input | bool | 0 |  | The popup's record is of type 0x11 with mask 0x40 of byte +0xf0 set, or of type 0x87 (tutorial page), and mask 4 of gm_ClientModeFlags is clear. |
| `timer_paused` | output | bool | 0 |  | tb_TimerPaused as written by this function. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateActionPopupFocus` | C source | RELOC | GOLDTL `0x00545aa0` | [`d2_UpdateActionPopupFocus.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateActionPopupFocus.c) |
| `d2_UpdateHoverSlotDialogs` | C source | RELOC | GOLD `0x0053dd50` | [`d2_UpdateHoverSlotDialogs.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateHoverSlotDialogs.c) |

## Sub-machines

- [Talent level popup](ui-d2-talent-level-dialog.md): Action handler that tells the local player about a new talent level (form SPECIAL\TALENT_STUFE). It creates an action popup with a fanfare and spoken lines, waits until the player opens and dismisses it, then frees the action.

## Notes

- d2_UpdateHoverSlotDialogs is the GOLD build of the same function (control size 0x2ec, selected flag at +0x28, active slot at 0x6f262c).
- Record type 0x11 with mask 0x40, and type 0x87, are the kinds that pause. 0x87 is the tutorial page (see d2_PollTutorialVoiceDone). The meaning of 0x11 is not named here.
- The unpause on closing only happens for pausing kinds; timer_paused = 0 in the model is exact only then.
- The 16 slots are scanned in one pass. If several other buttons are selected in the same frame, each one in turn becomes the open popup, deselecting the one before, so the highest selected slot ends up open and the clock follows its kind.

# Dunkle Ecke evidence offers

Generated from [`data/ui/ui-d2-dunkle-ecke-owner-dialog.json`](../../data/ui/ui-d2-dunkle-ecke-owner-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Dialog of the Dunkle Ecke (dark corner) in the Wirtshaus (tavern). Shows up to three offers of evidence against persons and one button that orders new offers when none is being gathered and the waiting time has passed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-dunkle-ecke-owner-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 3 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Dunkle Ecke evidence offers](../../svg/ui/ui-d2-dunkle-ecke-owner-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Offers shown" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: open
    s1 --> s1: offers-changed
    s1 --> s2: click-order [!searching && cooled_down]
    s1 --> s2: right-click
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Offers shown |  | normal | Three person cards with the crime name and price (text 0x18a5) or an empty slot text (0x18a6). Below it either the order button or text 0x18a8 while a search runs. |  |
| Closed |  | final | The form is destroyed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Offers shown | The tavern owner looks at the offers. | `ordered = 0` | `d2_LoadForm` `gm_GetStraftatEvidenceOffer` `d2_BuildPersonStatusDesc` `d2_DrawPersonCard` `he_StartHandlungSearch` | `d2_RunDunkleEckeOwnerDialog:30` |
| 1 | Offers shown | offers-changed |  | Offers shown | The cards and the button line are redrawn. |  | `d2_ClearWindowChildren` `d2_DrawPersonCard` `d2_ShowWrappedText` | `d2_RunDunkleEckeOwnerDialog:63` |
| 2 | Offers shown | click-order | `!searching && cooled_down` | Closed | The owner orders a new search for evidence. | `ordered = 1` | `cm_SendCopyEntityData` | `d2_RunDunkleEckeOwnerDialog:141` |
| 3 | Offers shown | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  |  | `d2_RunDunkleEckeOwnerDialog:154` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunDunkleEckeOwnerDialog(building, context, entry) | The game calls this function. |
| `offers-changed` | An offer slot changed | gm_GetStraftatEvidenceOffer reports another offer for one of the three slots, or an offer vanished. |
| `click-order` | List item with text 0x18a7 | The player clicks this control of the dialog. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `searching` | input | bool | 0 |  | A Handlung of type 0x74 exists for this building. |
| `cooled_down` | input | bool | 1 |  | The time stored at entry + 0x28 lies before the game time. |
| `ordered` | output | bool | 0 |  | Message 0x74 was sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunDunkleEckeOwnerDialog` | C source | RELOC | GOLDTL `0x005a2580` | [`d2_RunDunkleEckeOwnerDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunDunkleEckeOwnerDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The order button exists only when the guard holds (d2_RunDunkleEckeOwnerDialog:94-100); otherwise its id stays -1.
- The slots are polled every frame, so the list follows changes made elsewhere. GoldTL and GoldDETL only. Loop flags 0x677c7.

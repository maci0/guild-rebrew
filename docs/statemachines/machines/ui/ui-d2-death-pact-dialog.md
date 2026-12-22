# Friedhof death pact dialog

Generated from [`data/ui/ui-d2-death-pact-dialog.json`](../../data/ui/ui-d2-death-pact-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Graveyard offer with an accept and a decline item. Accept looks for a flagged entity slot; without one a message box is shown and the dialog stays open, otherwise message type 0x8a is sent.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-death-pact-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 3 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Friedhof death pact dialog](../../svg/ui/ui-d2-death-pact-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Offer shown" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-accept [candidate]
    s1 --> s1: click-accept
    s1 --> s2: click-decline
    s1 --> s2: right-click
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Offer shown |  | normal | Form Locations\Friedhof\Friedhof with text 0x40f6. |  |
| Closed |  | final | d2_DestroyForm, d2_RestoreHudAfterDialog, sv_ClearObjectSelection, d3_EndCameraAndUiMode. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Offer shown | The game calls the function, which starts this dialog. | `sent = 0` | `d2_InitPlayerBar` `d2_LoadForm` `d2_InitWindowBounds` | `d2_RunDeathPactDialog.c:60` |
| 1 | Offer shown | click-accept | `candidate` | Closed | The player accepts the pact and a victim exists. | `sent = 1` | `cm_SendCopyEntityData` | `d2_RunDeathPactDialog.c:99` |
| 2 | Offer shown | click-accept |  | Offer shown | No person is selected, so the message box txt_TextEntries[0x4093] (pointer 0x14b556c, named txt_NoWorkerSelectedMsg) is shown and the offer stays open. |  | `d2_ShowModalMessageBox` | `d2_RunDeathPactDialog.c:96` |
| 3 | Offer shown | click-decline |  | Closed | The player declines the pact. |  |  | `d2_RunDeathPactDialog.c:111` |
| 4 | Offer shown | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  |  | `d2_RunDeathPactDialog.c:75` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunDeathPactDialog(gebaeude) | The game calls this function. |
| `click-accept` | First item of text 0x40f7 | The player clicks the first item of list 2 (text 0x40f7): d2_DialogButtonAction is not -1 and d2_CurrentElementId is that item. |
| `click-decline` | Second item | The player clicks the second item of list 2, the one after the accept item. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `candidate` | input | bool | 1 |  | The scan over all 768 entity slots found one whose byte +0x188, the selected-person mark, is set (0x7f4e28 to 0x85a228 in steps of 0x21c, GoldTL). A selected person exists. |
| `sent` | output | bool | 0 |  | Message 0x8a was sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunDeathPactDialog` | C source | RELOC | GOLDTL `0x0058fbd0` | [`d2_RunDeathPactDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunDeathPactDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The scan bound g_entity_base + 0x188 is 0x85a228 (native compare at 0x0058fcb5). g_entity_base (0x85a0a0) is the end of the entity slot table that starts at 0x7f4ca0, so the scan reads byte +0x188 of every slot, 768 in all.
- GoldTL and GoldDETL only. Loop flags 0x677c7.

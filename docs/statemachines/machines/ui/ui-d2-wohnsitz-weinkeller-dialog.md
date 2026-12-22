# Wine cellar dialog in the residence

Generated from [`data/ui/ui-d2-wohnsitz-weinkeller-dialog.json`](../../data/ui/ui-d2-wohnsitz-weinkeller-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Dialog locations\wohnsitz\weinkeller (wine cellar of the Wohnsitz, the player's residence). Confirming ends the life of the player character: gm_ApplyEntityHealthDelta takes 2000 health, more than anyone has, and the death action 0x72 follows. It is only offered when gm_CountChildren allows it, otherwise a message explains why not. The texts (_SELBSTMORD_*) present it as jumping out of the window to play on with a child.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-wohnsitz-weinkeller-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 2 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Wine cellar dialog in the residence](../../svg/ui/ui-d2-wohnsitz-weinkeller-dialog.svg)

```mermaid
stateDiagram-v2
    state "Dialog closed" as s0
    state "Offer shown" as s1
    [*] --> s0
    s0 --> s1: open
    s1 --> s1: confirm [allowed]
    s1 --> s0: confirm
    s1 --> s0: cancel
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Dialog closed |  | initial | The wine cellar dialog is not shown. |  |
| Offer shown |  | normal | Texts 0x42cf (_SELBSTMORD_HEAD, "Jump out of the window") and 0x42d1 (_SELBSTMORD_MENUE: "Do you want to jump out of the window and play on with one of your children?" with the choices "Kingdom of heaven, I'm comiiiiiing..." and "No, I love life!") describe the offer. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Dialog closed | open |  | Offer shown | The form is loaded and filled. |  | `d2_LoadForm` `d2_CenterDialogWindows` `io_AppendText` | `d2_ShowWeinkellerDialog.c:32` |
| 1 | Offer shown | confirm | `allowed` | Offer shown | The player character loses 2000 health and dies: the result is not above zero, so the death action 0x72 (HE_KILL_PLAYER) is created. The dialog itself stays open. |  | `gm_CountChildren` `gm_ApplyEntityHealthDelta` | `d2_ShowWeinkellerDialog.c:48` |
| 2 | Offer shown | confirm |  | Dialog closed | Not allowed: a message box shows text 0x42d3 when the count is nonzero or 0x42d2 when it is zero, then the dialog closes. |  | `gm_CountChildren` `d2_ShowModalMessageBox` `d2_DestroyForm` | `d2_ShowWeinkellerDialog.c:51` |
| 3 | Offer shown | cancel |  | Dialog closed | The player leaves the wine cellar dialog. |  | `d2_DestroyForm` | `d2_ShowWeinkellerDialog.c:39` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_ShowWeinkellerDialog() | The player uses the wine cellar. |
| `confirm` | button action 2 (0 in GOLD) | The player clicks the confirm entry. |
| `cancel` | button action 1, right click or key | The player clicks the second entry, releases the right mouse button or the key flag at io_RightButtonReleased + 0xe21 is set. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `allowed` | input | bool | 1 |  | gm_CountChildren returned nonzero for the player's house. |
| `child_count` | input | int | 0 |  | The count gm_CountChildren wrote; it picks the refusal text. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowWeinkellerDialog` | C source | RELOC | GOLDTL `0x005a06a0` | [`d2_ShowWeinkellerDialog.c`](../../../../src/Develop/Units/d2.v1/d2_ShowWeinkellerDialog.c) |

## Notes

- gm_ApplyEntityHealthDelta changes the real health, not the action points. The texts (Text_Neu.res, _SELBSTMORD_*) show that the dialog offers suicide to continue with a child: 0x42cf is the title, 0x42d1 the question and choices, and the refusals are 0x42d2 (no offspring) and 0x42d3 (no child of the right age to succeed).
- GOLD uses button action 0 for confirm (272 bytes against 277).
- ui-d2-weinkeller-dialog documents a different function, d2_RunWeinkellerDialog.

# Character creation mode dialog

Generated from [`data/ui/ui-d2-choose-character-intro-dialog.json`](../../data/ui/ui-d2-choose-character-intro-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [New game: choose city](ui-d2-choose-city-dialog.md) / [New game: history wizard](ui-d2-choose-history-dialog.md)

New game step that shows two radio options for how the character is created. The radio choice is never read: the result depends only on the button, 1 on accept or Enter, 0 on the cancel button and -1 on Esc or right click.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-choose-character-intro-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 5 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Character creation mode dialog](../../svg/ui/ui-d2-choose-character-intro-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Options shown" as s1
    state "Returned 1" as s2
    state "Returned 0" as s3
    state "Returned -1" as s4
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-accept
    s1 --> s2: key-enter
    s1 --> s3: click-cancel
    s1 --> s4: key-esc
    s1 --> s4: right-click
    s2 --> [*]
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Options shown |  | normal | Texts 0x1adf, 0x1ae0 when a mission is selected, and 0x1ae1 with a two item radio group. |  |
| Returned 1 |  | final | The player pressed accept or Enter, whatever radio item is selected. The wizard then opens the parent profession selection. |  |
| Returned 0 |  | final | The player pressed the cancel button, whatever radio item is selected. The wizard reads it as the direct profession choice. |  |
| Returned -1 |  | final | The player wants to go one step back in the wizard. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Options shown | The game calls the function, which starts this dialog. | `ret = 0` | `d2_LoadForm` `d2_CreateRadioGroup` | `d2_RunChooseCharacterIntroDialog:12` |
| 1 | Options shown | click-accept |  | Returned 1 | The player confirms with the accept button. | `ret = 1` |  | `d2_RunChooseCharacterIntroDialog:29` |
| 2 | Options shown | key-enter |  | Returned 1 | The player confirms with Enter. | `ret = 1` |  | `d2_RunChooseCharacterIntroDialog:29` |
| 3 | Options shown | click-cancel |  | Returned 0 | The player presses the cancel button. |  |  | `d2_RunChooseCharacterIntroDialog:33` |
| 4 | Options shown | key-esc |  | Returned -1 | The player presses Esc to leave the dialog. | `ret = -1` |  | `d2_RunChooseCharacterIntroDialog:24` |
| 5 | Options shown | right-click |  | Returned -1 | The player right clicks, which dismisses the dialog. | `ret = -1` |  | `d2_RunChooseCharacterIntroDialog:24` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunChooseCharacterIntroDialog() | The game calls this function. |
| `click-accept` | Accept (action 2) | d2_DialogButtonAction is -1 when idle, 2 for the accept button (0 in the GOLD build) and 1 for the cancel button. |
| `key-enter` | Enter (scancode 0x1c) | The player presses Enter. |
| `click-cancel` | Cancel (action 1) | The player presses the cancel button. d2_DialogButtonAction is 1. |
| `key-esc` | Esc (scancode 1) | The player presses Esc. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ret` | output | int | 0 | 0 = cancel button, 1 = accepted, -1 = Esc or right click | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunChooseCharacterIntroDialog` | C source | RELOC | GOLDTL `0x0053e8a0` | [`d2_RunChooseCharacterIntroDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunChooseCharacterIntroDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- GOLD tests the accept action against 0 (d2_RunChooseCharacterIntroDialog:29).
- Loop flags 0xc6.
- d2_UpdateRadioGroup runs every frame, but the selected radio item is not read before d2_ClearRadioGroup (d2_RunChooseCharacterIntroDialog:21-39).
- Accept or Enter is tested after Esc and right click in the same frame, so it overrides their -1 with 1.
- The caller, choose-history-dialog, maps 1 to the parent profession selection, 0 to the profession dialog and -1 to going back.

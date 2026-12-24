# New game: difficulty menu

Generated from [`data/ui/ui-d2-choose-intro-menu.json`](../../data/ui/ui-d2-choose-intro-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [New game: choose city](ui-d2-choose-city-dialog.md)

Radio list with five difficulty levels. Accept stores the selected level in gm_DifficultyLevel and returns 1; cancel, Esc and right click return 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-choose-intro-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![New game: difficulty menu](../../svg/ui/ui-d2-choose-intro-menu.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Levels shown" as s1
    state "Returned 1" as s2
    state "Returned 0" as s3
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-accept
    s1 --> s2: key-enter
    s1 --> s3: click-cancel
    s1 --> s3: key-esc
    s1 --> s3: right-click
    s2 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Levels shown |  | normal | Text 0x1abf, six list items. The radio group starts on io_OptDifficultyLevel. |  |
| Returned 1 |  | final | A difficulty was chosen. |  |
| Returned 0 |  | final | The player went back to the city map. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Levels shown | The game calls the function, which starts this dialog. | `ret = 0` | `d2_LoadForm` `d2_CreateRadioGroup` `d2_SelectRadioGroup` | `d2_RunChooseIntroMenu:14` |
| 1 | Levels shown | click-accept |  | Returned 1 | The player confirms the highlighted difficulty. | `difficulty = option < 5 ? option : difficulty`<br>`ret = 1` |  | `d2_RunChooseIntroMenu:31` |
| 2 | Levels shown | key-enter |  | Returned 1 | The player confirms the highlighted difficulty with Enter. | `difficulty = option < 5 ? option : difficulty`<br>`ret = 1` |  | `d2_RunChooseIntroMenu:31` |
| 3 | Levels shown | click-cancel |  | Returned 0 | The player presses the cancel button. |  |  | `d2_RunChooseIntroMenu:50` |
| 4 | Levels shown | key-esc |  | Returned 0 | The player presses Esc to leave the dialog. |  |  | `d2_RunChooseIntroMenu:27` |
| 5 | Levels shown | right-click |  | Returned 0 | The player right clicks, which dismisses the dialog. |  |  | `d2_RunChooseIntroMenu:27` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunChooseIntroMenu() | The game calls this function. |
| `click-accept` | Accept (action 2) | d2_DialogButtonAction is -1 when idle, 2 for the accept button (0 in the GOLD build) and 1 for the cancel button. |
| `key-enter` | Enter (scancode 0x1c) | The player presses Enter. |
| `click-cancel` | Cancel (action 1) | The player presses the cancel button. d2_DialogButtonAction is 1. |
| `key-esc` | Esc (scancode 1) | The player presses Esc. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `option` | input | int | 0 | 0..5 | Radio item under d2_CurrentElementId. Item 5 is the sixth list entry and sets no level. |
| `difficulty` | output | int | 0 | 0..4 | gm_DifficultyLevel, copied to io_OptDifficultyLevel on exit. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunChooseIntroMenu` | C source | RELOC | GOLDTL `0x0053e9a0` | [`d2_RunChooseIntroMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunChooseIntroMenu.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The form is the same resource as the character intro dialog (str_menu_choosecharacter_intro).
- Accept in the same frame as Esc wins: result is set to 0 first and to 1 afterwards (d2_RunChooseIntroMenu:27-48).
- GOLD uses accept action 0.

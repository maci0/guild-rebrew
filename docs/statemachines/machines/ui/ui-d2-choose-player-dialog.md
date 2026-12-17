# New game: player data wizard

Generated from [`data/ui/ui-d2-choose-player-dialog.json`](../../data/ui/ui-d2-choose-player-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [New game: choose city](ui-d2-choose-city-dialog.md) / [New game: history wizard](ui-d2-choose-history-dialog.md)

Six step wizard for first name, family name, gender, faith and coat of arms. A local step counter reveals one more form section per step; back input steps down or closes at step 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-choose-player-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 10 | 17 | `local wizard_step` |

Reviewed: a second reader compared every transition with the code.

![New game: player data wizard](../../svg/ui/ui-d2-choose-player-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "0 First name" as s1
    state "1 Family name" as s2
    state "2 Gender" as s3
    state "3 Faith" as s4
    state "4 Coat of arms" as s5
    state "5 Commit" as s6
    state "-1 Below first step" as s7
    state "Returned 1" as s8
    state "Returned 0" as s9
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: key-enter
    s2 --> s3: key-enter
    s3 --> s4: click-first
    s3 --> s4: click-second
    s4 --> s5: click-first
    s4 --> s5: click-second
    s5 --> s6: key-enter
    s5 --> s6: click-coat
    s6 --> s8: frame
    s1 --> s9: back [!a1]
    s1 --> s7: back
    s7 --> s7: back
    s2 --> s1: back
    s3 --> s2: back
    s4 --> s3: back
    s5 --> s4: back
    s8 --> [*]
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| 0 First name | `0` | normal | Edit field selected. Defaults come from the Network section of the game ini. |  |
| 1 Family name | `1` | normal | The player types the family name. |  |
| 2 Gender | `2` | normal | The player picks male or female. |  |
| 3 Faith | `3` | normal | The player picks one of the two faiths. |  |
| 4 Coat of arms | `4` | normal | Radio group of eight icons, resources 0x59a to 0x5a1. |  |
| 5 Commit | `5` | normal | Clears setup bytes 0 and 1, sets byte 2 to 0x12 and stores the selected coat of arms resource. |  |
| -1 Below first step | `-1` | normal | Only reachable with a1 nonzero. No step handler runs and every section is hidden. |  |
| Returned 1 |  | final | The player data is stored. |  |
| Returned 0 |  | final | The player left the wizard at the first field. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | 0 First name | The game calls the function, which starts this dialog. | `ret = 0` | `GetPrivateProfileStringA` `GetPrivateProfileIntA` `d2_LoadForm` `d2_CreateButtonRow` `d2_CreateRadioGroup` `d2_ResetSelectionAndInput` | `0x0053d490` |
| 1 | 0 First name | key-enter |  | 1 Family name | The player confirms the first name and goes on to the family name. The edit text is copied to d2_PlayerFirstName and the scancode is cleared. |  | `d2_GetControlValue` `d2_SelectControl` | `0x0053d8d0` |
| 2 | 1 Family name | key-enter |  | 2 Gender | The player confirms the family name and goes on to the gender. The edit text is copied to d2_PlayerFamilyName and the scancode is cleared. |  | `d2_GetControlValue` | `0x0053d90c` |
| 3 | 2 Gender | click-first |  | 3 Faith | The player picks the first gender button. | `gender = 0` |  | `0x0053d979` |
| 4 | 2 Gender | click-second |  | 3 Faith | The player picks the second gender button. | `gender = 1` |  | `0x0053d992` |
| 5 | 3 Faith | click-first |  | 4 Coat of arms | The player picks the first faith button. | `faith = 0` |  | `0x0053d9fc` |
| 6 | 3 Faith | click-second |  | 4 Coat of arms | The player picks the second faith button. | `faith = 1` |  | `0x0053d9d5` |
| 7 | 4 Coat of arms | key-enter |  | 5 Commit | The player keeps the highlighted coat of arms with Enter. |  |  | `0x0053da26` |
| 8 | 4 Coat of arms | click-coat |  | 5 Commit | The other seven icons are reset first. |  |  | `0x0053da35` |
| 9 | 5 Commit | frame |  | Returned 1 | The chosen values are written to the player setup. | `ret = 1` |  | `0x0053db08` |
| 10 | 0 First name | back | `!a1` | Returned 0 | Going back from the first field leaves the wizard. |  |  | `0x0053d85a` |
| 11 | 0 First name | back |  | -1 Below first step | The caller forbids leaving, yet the step counter still drops. |  |  | `0x0053d867` |
| 12 | -1 Below first step | back |  | -1 Below first step | The player keeps pressing back on a wizard that shows no section any more. The step counter keeps falling. |  |  | `0x0053d867` |
| 13 | 1 Family name | back |  | 0 First name | The player goes back to the first name. |  |  | `0x0053d867` |
| 14 | 2 Gender | back |  | 1 Family name | The player goes back to the family name. |  |  | `0x0053d867` |
| 15 | 3 Faith | back |  | 2 Gender | The player goes back to the gender choice. |  |  | `0x0053d867` |
| 16 | 4 Coat of arms | back |  | 3 Faith | The player goes back to the faith choice. |  |  | `0x0053d867` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunChoosePlayerDialog(flags, a1) | The game calls this function. |
| `key-enter` | Enter (scancode 0x1c) | The player presses Enter. |
| `click-first` | First button of the current row | The player clicks this control of the dialog. |
| `click-second` | Second button of the current row | The player clicks this control of the dialog. |
| `click-coat` | Coat of arms icon (action 0x59a to 0x5a1) | The player clicks this control of the dialog. |
| `frame` | Next frame | One more pass of the frame loop without player input. |
| `back` | Right click, Esc or the close list item (text 0x7e) | The player asks to go one step back. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `a1` | input | bool | 0 |  | Second argument. When nonzero, back at step 0 does not close. |
| `gender` | output | int | 0 |  | d2_PlayerGender. |
| `faith` | output | int | 0 |  | d2_PlayerFaith. |
| `ret` | output | int | 0 |  | Return value: 1 after step 5. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunChoosePlayerDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0053d490` | [`d2_RunChoosePlayerDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunChoosePlayerDialog.c) |

## Notes

- The C body has status SIZE_MISMATCH in all three editions. Read from GoldTL 0x0053d490.
- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- On exit the five values are written back to the Network section of the game ini (keys Name, Familienname, Wappen, Geschlecht, Glauben).
- A redraw flag is set on every step change; the redraw shows list items 0 to step and hides the rest.
- Callers: d2_RunChooseHistoryDialog and d2_RunChooseHistoryMenu, both with a1 = 0.
- In step 4, Enter sets the step to 5 and a coat of arms click then increments it (0x0053da26, 0x0053da92). Both in one frame give step 6, which has no handler and no redraw; only a back input (to step 5) leaves it. The machine does not model step 6.
- Step 5 commits in the frame after step 4 was left, so a back input in that frame returns to step 4 first (0x0053d84d runs before the step handlers).

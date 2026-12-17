# Fest (feast at the residence) invitation

Generated from [`data/ui/ui-d2-fest-invitation.json`](../../data/ui/ui-d2-fest-invitation.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Plans a feast at the player's residence in three steps: pick the menu, pick a musician if the residence has object 0x18 (Music Room), then choose up to four guests and send the invitations. If a feast (action 0x37) is already planned for the residence, only its summary is shown.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-fest-invitation)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![Fest (feast at the residence) invitation](../../svg/ui/ui-d2-fest-invitation.svg)

```mermaid
stateDiagram-v2
    state "Look for a planned feast" as s0
    state "Choose first feast option" as s1
    state "Choose second feast option" as s2
    state "Guest list" as s3
    state "In d2_OpenTargetPicker" as s4
    state "Feast summary" as s5
    state "Dialog closed" as s6
    [*] --> s0
    s0 --> s5: call [planned]
    s0 --> s1: call
    s1 --> s6: rmb
    s1 --> s2: pick-option [hasExtra]
    s1 --> s3: pick-option
    s2 --> s6: rmb
    s2 --> s3: pick-option
    s3 --> s4: add-guest [guests ＜ 4]
    s4 --> s3: returned [pickOk]
    s4 --> s3: returned [!pickOk]
    s3 --> s3: remove-guest [guests ＞ 0]
    s3 --> s5: btn-invite [guests ＞ 0]
    s3 --> s6: btn-cancel
    s3 --> s6: rmb
    s5 --> s6: rmb
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Look for a planned feast |  | initial | The player opens the feast table in the residence; the game checks whether a feast is already scheduled. |  |
| Choose first feast option |  | normal | Form locations\wohnsitz\fest2 with header 0x1772 'Choose the menu' and six choices (texts 0x1773 to 0x1778): Game and the most exquisite wines, Rack of veal and good wine, Roast and beer, Cabbage soup, bread and weak beer, Bread and water, Nothing (read from the game's text data). |  |
| Choose second feast option |  | normal | Header 0x1779 'Choose a musician' and six choices (texts 0x177a to 0x177f): A congenial composer, A brilliant harpist, A good flutist, A distracted abbot, A down-and-out street musician, No-one. Only offered when the residence has object 0x18 (Music Room). |  |
| Guest list |  | normal | Form locations\wohnsitz\fest. Shows the date (the next day at hour 0x14), the chosen guests and a party summary computed by gm_ResolveDinnerParty. |  |
| In d2_OpenTargetPicker |  | normal | The player picks a person to invite; already chosen guests are excluded. |  |
| Feast summary |  | normal | Form fest2 with text 0x1780: date, guests, the chosen options and the expected result of the party. Only a right click closes it. |  |
| Dialog closed |  | final | The form is destroyed and the camera returns to normal play. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Look for a planned feast | call | `planned` | Feast summary | A feast is already planned, so the player only sees who is invited and what was ordered. |  | `he_StartHandlungSearch` `gm_LookupEntityRecordById` `gm_ResolveDinnerParty` | `0x005c2264` |
| 1 | Look for a planned feast | call |  | Choose first feast option | No feast is planned yet, so planning starts with the first choice. |  | `he_StartHandlungSearch` `gm_QueryEntities` `d2_LoadForm` | `0x005c19eb` |
| 2 | Choose first feast option | rmb |  | Dialog closed | The player right clicks and gives up planning the feast. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `0x005c1adc` |
| 3 | Choose first feast option | pick-option | `hasExtra` | Choose second feast option | The first choice is stored on the invitation record and the second list is offered. | `opt1 = choice` | `cm_RequestChangeAttribute` | `0x005c1b31` |
| 4 | Choose first feast option | pick-option |  | Guest list | The first choice is stored. The residence lacks the object for the second list, so the second option is fixed to its last value (5) and the guest list opens. | `opt1 = choice`<br>`opt2 = 5` | `cm_RequestChangeAttribute` `d2_DestroyForm` `d2_LoadForm` | `0x005c1cff` |
| 5 | Choose second feast option | rmb |  | Dialog closed | The player right clicks and gives up planning the feast. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `0x005c1c48` |
| 6 | Choose second feast option | pick-option |  | Guest list | The second choice is stored and the guest list opens. | `opt2 = choice` | `cm_RequestChangeAttribute` `d2_DestroyForm` `d2_LoadForm` | `0x005c1c9d` |
| 7 | Guest list | add-guest | `guests < 4` | In d2_OpenTargetPicker | The player wants to add a guest and picks a person. |  | `d2_OpenTargetPicker` | `0x005c1fac` |
| 8 | In d2_OpenTargetPicker | returned | `pickOk` | Guest list | The person is put on the guest list and the party forecast is recalculated. | `guests++` | `gm_ResolveDinnerParty` | `0x005c1e53` |
| 9 | In d2_OpenTargetPicker | returned | `!pickOk` | Guest list | Nobody was picked; the guest list is unchanged. |  |  | `0x005c1fac` |
| 10 | Guest list | remove-guest | `guests > 0` | Guest list | The clicked guest is taken off the list and the forecast is recalculated. | `guests--` | `gm_ResolveDinnerParty` | `0x005c1e53` |
| 11 | Guest list | btn-invite | `guests > 0` | Feast summary | The feast is scheduled (action 0x37 on the residence) and every guest gets an invitation (action 0x36 with the feast time). Guests that are player families (type 6 or 7) get the invitation as a decision (flag 9), others accept by rule (flag 1). Unused guest slots are cleared, then the summary is shown. | `invited = 1` | `cm_SendCopyEntityData` `cm_RequestChangeAttribute` `d2_DestroyForm` `d2_LoadForm` | `0x005c2041` |
| 12 | Guest list | btn-cancel |  | Dialog closed | The player drops the guest list; no feast is scheduled, although the option choices were already stored. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `0x005c2174` |
| 13 | Guest list | rmb |  | Dialog closed | A right click closes the guest list without scheduling a feast, but only in a frame where a dialog button action is also pending: the right button test sits inside that branch (0x005c1f2e). |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `0x005c1f49` |
| 14 | Feast summary | rmb |  | Dialog closed | The player right clicks to put the feast summary away. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `0x005c2369` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | Game code opens this dialog. |
| `pick-option` | Option line clicked | The player clicks one of the six lines of the current option list. |
| `rmb` | Right mouse button released | The player releases the right mouse button, the usual way to back out of a dialog. |
| `add-guest` | Guest summary line clicked | The player clicks the party summary line to add a guest; it is disabled once four guests are chosen. |
| `remove-guest` | Guest name clicked | The player clicks the name of a chosen guest to remove that guest. |
| `returned` | Person picker returns | The person picker (title "Zum Fest einladen") has closed. |
| `btn-invite` | First button (text 0x176c) | The player sends the invitations; disabled while no guest is chosen. |
| `btn-cancel` | Second button (text 0x176d) | The player abandons the guest list. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `planned` | input | bool | 0 |  | An action 0x37 already exists for this residence. |
| `hasExtra` | input | bool | 1 |  | gm_QueryEntities(residence, 1, 0, 0x18) found the Music Room, which unlocks the musician list. |
| `guests` | internal | int | 0 | 0..4 | Number of chosen guests. |
| `pickOk` | input | bool | 1 |  | d2_OpenTargetPicker returned a person. |
| `opt1` | output | int | 6 |  | Menu, stored in invitation field 0x2c. Option names are texts 0x1773 to 0x1778, from 'Game and the most exquisite wines' (0) down to 'Nothing' (5). |
| `opt2` | output | int | 5 |  | Musician, stored in field 0x2d. Option names are texts 0x177a to 0x177f, from 'A congenial composer' (0) down to 'No-one' (5). |
| `choice` | input | int | 0 | 0..5 | Index of the clicked option line. |
| `invited` | output | bool | 0 |  | The feast action and the invitations were sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowFestInvitation` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005c18e0` | [`d2_ShowFestInvitation.c`](../../../../src/Develop/Units/d2.v1/d2_ShowFestInvitation.c) |

## Findings

Native code differs from the recovered C source here.

- d2_ShowFestInvitation.c:303-305 disables element action_record_or_list_value (the loop counter, 0x10 at that point) when four guests are chosen; native GoldTL 0x005c1e8a-0x005c1e96 disables the party summary line (esi, the d2_GetWindowListItem result), so no fifth guest can be added.

## Notes

- Transitions were read from the GOLDTL native code (function status SIZE_MISMATCH); the C body in the repository agrees with the native control flow where it was compared.
- In the guest list loop the right button test sits inside the branch that runs only when a dialog button action is pending (0x005c1f2c to 0x005c1f49), so a right click alone may not close that form; this reading follows the C body and the jump at 0x005c1f2e and was not confirmed by running the game.
- All frame loops use flags 0x677c7.
- GOLD (0x005b5fd0), GOLDDETL (0x005a3d20) and GOLDTL have the same size, 2753 bytes. Their listings were compared instruction by instruction with absolute addresses (0x400000 and above) masked: all 739 instructions are equal, so the machine holds for all three editions.

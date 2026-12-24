# Alchemist bonus payment dialog

Generated from [`data/ui/ui-d2-domizil-skill-dialog.json`](../../data/ui/ui-d2-domizil-skill-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Slider dialog "Pay bonus" of the alchemist's contract: the player pays the alchemist hired for the country seat (Domizil) between a tenth and the full score as a bonus. The paid share raises a float value on the alchemist in proportion, which the game text calls his disposition towards the player.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-domizil-skill-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 5 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Alchemist bonus payment dialog](../../svg/ui/ui-d2-domizil-skill-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Alchemist hired?" as s1
    state "Amount slider shown" as s2
    state "Returned 1" as s3
    state "Returned 0" as s4
    [*] --> s0
    s0 --> s1: open
    s1 --> s4: [!owner]
    s1 --> s2
    s2 --> s3: click-ok [can_pay]
    s2 --> s2: click-ok
    s2 --> s4: click-cancel
    s2 --> s4: right-click
    s2 --> s4: owner-lost
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Alchemist hired? |  | choice | Without a hired alchemist there is nobody to pay. |  |
| Amount slider shown |  | normal | Text 0x403a "Pay bonus" asks how much money to pay the alchemist as a bonus, with a slider from a tenth of the score up to the full score in town currency units, and the answers of 0x403b ("Yes, it's about time again!" / "No!"). |  |
| Returned 1 |  | final | The bonus went to the alchemist and his disposition value was raised. |  |
| Returned 0 |  | final | Nothing was paid. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Alchemist hired? | The player chooses to pay the alchemist a bonus. | `ret = 0` | `ahm_CalcWorkshopOutputScore` `ahm_GetWorkshopOwner` | `d2_RunDomizilSkillDialog.c:49` |
| 1 | Alchemist hired? | automatic | `!owner` | Returned 0 | No alchemist is under contract, so there is nobody to pay and no dialog opens. |  |  | `d2_RunDomizilSkillDialog.c:52` |
| 2 | Alchemist hired? | automatic |  | Amount slider shown | An alchemist is under contract, so the player is asked how much bonus to pay. The slider dialog opens. |  | `ahm_GetEssenceValue` `d2_LoadForm` `d2_SetElementValue` | `d2_RunDomizilSkillDialog.c:55` |
| 3 | Amount slider shown | click-ok | `can_pay` | Returned 1 | The player pays the chosen bonus. The value sent is amount / score * essence value 3 * 0.75. | `ret = 1` | `gm_ConvertUnitsToAmount` `gm_CheckEntityStock` `ahm_SendSetFloatValue` `cm_RequestMoveCredits` | `d2_RunDomizilSkillDialog.c:87` |
| 4 | Amount slider shown | click-ok |  | Amount slider shown | The player cannot afford the chosen amount; the dialog stays. |  |  | `d2_RunDomizilSkillDialog.c:88` |
| 5 | Amount slider shown | click-cancel |  | Returned 0 | The player presses the cancel button. |  |  | `d2_RunDomizilSkillDialog.c:104` |
| 6 | Amount slider shown | right-click |  | Returned 0 | The player right clicks, which dismisses the dialog. |  |  | `d2_RunDomizilSkillDialog.c:82` |
| 7 | Amount slider shown | owner-lost |  | Returned 0 | The dialog closes itself at once. |  | `main_RunFrameLoop` `d2_DestroyForm` | `d2_RunDomizilSkillDialog.c:76` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunDomizilSkillDialog(e, unused) | The game calls this function. |
| `click-ok` | First item of text 0x403b | The player presses the OK entry. |
| `click-cancel` | Second item of text 0x403b | The player presses the cancel entry; the code compares d2_CurrentElementId with the second list item, not the action code. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |
| `owner-lost` | ahm_GetWorkshopOwner returns null | The workshop loses its owner while the dialog is open. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owner` | input | bool | 1 |  | ahm_GetWorkshopOwner(e) is not null: the country seat has an alchemist under contract. Read again every frame. |
| `can_pay` | input | bool | 1 |  | gm_CheckEntityStock(local player, slider amount, town). |
| `ret` | output | int | 0 |  | Return value: 1 when the bonus was paid. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunDomizilSkillDialog` | C source | RELOC | GOLDTL `0x00586800` | [`d2_RunDomizilSkillDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunDomizilSkillDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The ahm_ functions belong to the alchemist hired in a Domizil workshop: ahm_GetWorkshopOwner returns that alchemist, ahm_GetEssenceValue(p, 3) is his byte [0xb] of the info block at building +0x65 divided by 252, and the dialog is opened from d2_RunAlchemistryWorkshopDialog.c:347. ahm_SendSetFloatValue sends command ahm_ACCUMULATE_CLAMPED_VALUE; on receipt ahm_AccumulateClampedValue (RELOC) adds the value to the float at +4 of that info block and clamps the sum to 0..1. That float starts at (byte / 252 + 1) / 2 when the alchemist is set up (alchemistry_logic.c:1440). The game's text data names the dialog: 0x403a "Pay bonus" (key _MN_ALCHIMISTENVERTRAG_PRAEMIE) and the feedback 0x403c says the alchemist "is happy about the bonus and will henceforth be better disposed towards you", so the float is his disposition towards the player. 0x403c is not formatted by this dialog. No reader of the float was found in the client sources, so which game rule uses the disposition stays open.
- Loop flags 0x677c7.

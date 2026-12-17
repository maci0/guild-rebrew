# Seance result dialog: item

Generated from [`data/ui/ui-d2-seance-items-dialog.json`](../../data/ui/ui-d2-seance-items-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Seance action flow](ui-d2-seance-action.md)

Result of seance kind 2. After the formula playback it grants one of 15 objects (ids 0x2b8 to 0x2c6) the player does not own yet, or a money gift when the player carries 6 objects and none of them is a seance object usable now, or when all 15 seance objects count as blocked, or reports that the spirit did not come.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-seance-items-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 5 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Seance result dialog: item](../../svg/ui/ui-d2-seance-items-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Formula playback" as s1
    state "Outcome roll" as s2
    state "Result shown" as s3
    state "Closed" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: ritual-done
    s2 --> s3: [roll_fail]
    s2 --> s3: [!no_item_possible]
    s2 --> s3
    s3 --> s3: right-click
    s3 --> s4: frame [close_requested && script_running]
    s3 --> s4: frame [close_requested]
    s3 --> s3: frame
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of this dialog is on screen. |  |
| Formula playback |  | normal | The incantation is shown before the result. | [Seance formula playback](ui-d2-seance.md) |
| Outcome roll |  | choice | The game decides whether the spirit appears and what it gives. |  |
| Result shown |  | normal | The player reads what the spirit did and hears the matching voice line. Form Locations\Friedhof\Friedhof, frame mask 0x777c7. |  |
| Closed |  | final | The result screen is removed and the crypt scene script is stopped. d2_DestroyForm, then evt_RequestScriptExit when the script is running. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Formula playback | The spirit's voice is selected and the incantation starts. | `outcome = -1`<br>`close_requested = 0` | `d3snd_SelectVoiceCode` `d2_RunSeance` | `d2_RunSeanceItemsDialog.c:65` |
| 1 | Formula playback | ritual-done |  | Outcome roll | The game checks which of the 15 special objects the player already owns and rolls for the spirit's appearance. |  | `gm_CheckEntityObjectSlots` `gm_RandomMod` `gv_CalcSeanceBonus` `gm_RandomFloat01` `d2_LoadForm` | `d2_RunSeanceItemsDialog.c:83` |
| 2 | Outcome roll | automatic | `roll_fail` | Result shown | The spirit does not come. The player gets nothing. | `outcome = 2` | `io_AppendText` `d3snd_PlaySoundEffect` | `d2_RunSeanceItemsDialog.c:136` |
| 3 | Outcome roll | automatic | `!no_item_possible` | Result shown | The spirit hands over one special object the player does not own yet. The object is the first not yet taken entry from a random start index. gm_IncreaseEntityStat(local slot, 2). | `outcome = 0` | `cm_SendSellObjekt` `gm_IncreaseEntityStat` `io_AppendText` `d3snd_PlaySoundEffect` | `d2_RunSeanceItemsDialog.c:112` |
| 4 | Outcome roll | automatic |  | Result shown | The spirit comes but cannot give an object, so it leaves a money gift instead. Amount (gm_RandomMod(0x400) + 1000) << 5. | `outcome = 1` | `cm_RequestMoveCredits` `io_AppendText` `d3snd_PlaySoundEffect` | `d2_RunSeanceItemsDialog.c:125` |
| 5 | Result shown | right-click |  | Result shown | The player dismisses the result with the right mouse button. | `close_requested = 1` |  | `d2_RunSeanceItemsDialog.c:140` |
| 6 | Result shown | frame | `close_requested && script_running` | Closed | The close request takes effect: the form is removed and the crypt scene script started by the incantation is told to exit. |  | `d2_DestroyForm` `evt_RequestScriptExit` | `d2_RunSeanceItemsDialog.c:144` |
| 7 | Result shown | frame | `close_requested` | Closed | The close request takes effect and the form is removed. No crypt script was started, so there is nothing to stop. |  | `d2_DestroyForm` | `d2_RunSeanceItemsDialog.c:144` |
| 8 | Result shown | frame |  | Result shown | Nothing was decided in this frame, so the dialog stays open. |  |  | `d2_RunSeanceItemsDialog.c:143` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSeanceItemsDialog(building, result) | The seance flow runs ritual 2, the request for an object. |
| `ritual-done` | d2_RunSeance returns | The incantation has finished. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the standard way to dismiss a dialog. |
| `frame` | main_RunFrameLoop returns | One pass of the shared frame loop ends. It returns 0 once a close was requested, which ends the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `roll_fail` | input | bool | 0 |  | gm_RandomFloat01() + gv_CalcSeanceBonus(building) - 0.2 < 1.0. The spirit does not come. |
| `script_running` | input | bool | 1 |  | d2_RunSeance returned a script handle. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `no_item_possible` | input | bool | 0 |  | gm_CheckEntityObjectSlots fills the counts {total, blocked, free}, which the C names n, total and x. True when the player carries 6 objects (kind 9 not counted) and none of them is a seance object usable now (free == 0), or when all 15 seance objects count as blocked: owned but active or masked by entity+0x1ec, or not owned but masked. |
| `outcome` | output | int | -1 | 0 = object granted, text 0x40f2, 1 = money gift, text 0x40f3, 2 = spirit absent, text 0x40d3, -1 = pending | What the spirit did, shown to the player as text and voice. Held in local mode. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSeanceItemsDialog` | C source | RELOC | GOLDTL `0x0058ea60` | [`d2_RunSeanceItemsDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunSeanceItemsDialog.c) |

## Notes

- The C file records only the GOLDDETL address. functions.tsv lists RELOC entries for GOLD, GOLDDETL and GOLDTL (0x0058ea60).

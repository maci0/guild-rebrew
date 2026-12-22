# Seance result dialog: treasure

Generated from [`data/ui/ui-d2-seance-treasure-dialog.json`](../../data/ui/ui-d2-seance-treasure-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Seance action flow](ui-d2-seance-action.md)

Result of seance kind 3. After the formula playback the player either receives a quarter of the own wealth, clamped to 0x27100..0xc3500, together with a type 0x8e event message, or the spirit does not come.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-seance-treasure-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 5 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Seance result dialog: treasure](../../svg/ui/ui-d2-seance-treasure-dialog.svg)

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
    s2 --> s3
    s3 --> s3: right-click
    s3 --> s4: frame [close_requested]
    s3 --> s3: frame
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of this dialog is on screen. |  |
| Formula playback |  | normal | The incantation is shown before the result. | [Seance formula playback](ui-d2-seance.md) |
| Outcome roll |  | choice | The game decides whether the spirit appears. |  |
| Result shown |  | normal | The player reads what the spirit did and hears the matching voice line. Form Locations\Friedhof\Friedhof, frame mask 0x777c7. |  |
| Closed |  | final | The result screen is removed and the crypt scene script is stopped. d2_DestroyForm, then evt_RequestScriptExit when the script is running. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Formula playback | The spirit's voice is selected and the incantation starts. | `outcome = -1`<br>`close_requested = 0` | `d3snd_SelectVoiceCode` `d2_RunSeance` | `d2_RunSeanceTreasureDialog.c:62` |
| 1 | Formula playback | ritual-done |  | Outcome roll | The game rolls for the spirit's appearance. This ritual has the hardest roll of the three. |  | `gv_CalcSeanceBonus` `gm_RandomFloat01` | `d2_RunSeanceTreasureDialog.c:64` |
| 2 | Outcome roll | automatic | `roll_fail` | Result shown | The spirit does not come. The player gets nothing. | `outcome = 2` | `d2_LoadForm` `d3snd_QueueSound` `io_AppendText` | `d2_RunSeanceTreasureDialog.c:66` |
| 3 | Outcome roll | automatic |  | Result shown | The spirit reveals a treasure worth a quarter of the player's wealth within fixed limits. The purpose of the 0x8e event message is not established here. gm_IncreaseEntityStat(local slot, 3). The money and the message are sent before the form is loaded. | `outcome = 0` | `gm_CalcPersonWealth` `cm_RequestMoveCredits` `cm_SendCopyEntityData` `gm_IncreaseEntityStat` `d2_LoadForm` `d3snd_QueueSound` `io_AppendText` | `d2_RunSeanceTreasureDialog.c:71` |
| 4 | Result shown | right-click |  | Result shown | The player dismisses the result with the right mouse button. | `close_requested = 1` |  | `d2_RunSeanceTreasureDialog.c:107` |
| 5 | Result shown | frame | `close_requested` | Closed | The close request takes effect: the form is removed and the caller continues. |  | `d2_DestroyForm` `evt_RequestScriptExit` | `d2_RunSeanceTreasureDialog.c:111` |
| 6 | Result shown | frame |  | Result shown | Nothing was decided in this frame, so the dialog stays open. |  |  | `d2_RunSeanceTreasureDialog.c:110` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSeanceTreasureDialog(building, result) | The seance flow runs ritual 3, the request for treasure. |
| `ritual-done` | d2_RunSeance returns | The incantation has finished. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the standard way to dismiss a dialog. |
| `frame` | main_RunFrameLoop returns | One pass of the shared frame loop ends. It returns 0 once a close was requested, which ends the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `roll_fail` | input | bool | 0 |  | gm_RandomFloat01() + gv_CalcSeanceBonus(building) - 0.4 < 1.0. The spirit does not come. |
| `script_running` | input | bool | 1 |  | d2_RunSeance returned a script handle. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `outcome` | output | int | -1 | 0 = treasure paid, text 0x40f1, 2 = spirit absent, text 0x40d3, -1 = pending | What the spirit did, shown to the player as text and voice. Held in local mode. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSeanceTreasureDialog` | C source | RELOC | GOLDTL `0x0058e790` | [`d2_RunSeanceTreasureDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunSeanceTreasureDialog.c) |

## Notes

- The C file records only the GOLDDETL address. functions.tsv lists RELOC entries for GOLD, GOLDDETL and GOLDTL (0x0058e790).

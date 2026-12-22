# Seance result dialog: evidence

Generated from [`data/ui/ui-d2-seance-dialog.json`](../../data/ui/ui-d2-seance-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Seance action flow](ui-d2-seance-action.md)

Result of seance kind 1. After the formula playback it either links up to 4 pieces of evidence against the most wanted crime target, pays a random money gift when no target exists, or reports that the spirit did not come. A right click closes the Friedhof form.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-seance-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 5 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Seance result dialog: evidence](../../svg/ui/ui-d2-seance-dialog.svg)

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
    s2 --> s3: [target_found]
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
| Result shown |  | normal | The player reads what the spirit did and hears the matching voice line. Form Locations\Friedhof\Friedhof, frame mask 0x777c7. Voice GEIST_KOMMT or GEIST_KOMMT_NICHT with a random variant 0 to 7. |  |
| Closed |  | final | The result screen is removed and the crypt scene script is stopped. d2_DestroyForm, then evt_RequestScriptExit when the script is running. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Formula playback | The spirit's voice is selected and the incantation starts. | `outcome = -1`<br>`close_requested = 0` | `d3snd_SelectVoiceCode` `d2_RunSeance` | `d2_RunSeanceDialog.c:41` |
| 1 | Formula playback | ritual-done |  | Outcome roll | The game looks for the player's most wanted crime target and rolls for the spirit's appearance; a higher seance bonus makes success more likely. |  | `gm_FindMostWantedCrimeTarget` `gv_CalcSeanceBonus` `gm_RandomFloat01` `d2_LoadForm` | `d2_RunSeanceDialog.c:43` |
| 2 | Outcome roll | automatic | `roll_fail` | Result shown | The spirit does not come. The player gets nothing. | `outcome = 2` | `io_AppendText` `d3snd_QueueSound` | `d2_RunSeanceDialog.c:82` |
| 3 | Outcome roll | automatic | `target_found` | Result shown | The spirit reveals evidence: up to 4 pieces of evidence against the target are linked to the player. gm_IncreaseEntityStat(local slot, 1). | `outcome = 0` | `cm_RequestLinkEvidence` `gm_IncreaseEntityStat` `io_AppendText` `d3snd_QueueSound` | `d2_RunSeanceDialog.c:63` |
| 4 | Outcome roll | automatic |  | Result shown | The spirit comes but there is nobody to accuse, so it leaves a money gift instead. Amount (gm_RandomMod(0x200) + 0x200) << 5. | `outcome = 1` | `cm_RequestMoveCredits` `io_AppendText` `d3snd_QueueSound` | `d2_RunSeanceDialog.c:71` |
| 5 | Result shown | right-click |  | Result shown | The player dismisses the result with the right mouse button. | `close_requested = 1` |  | `d2_RunSeanceDialog.c:86` |
| 6 | Result shown | frame | `close_requested && script_running` | Closed | The close request takes effect: the form is removed and the crypt scene script started by the incantation is told to exit. |  | `d2_DestroyForm` `evt_RequestScriptExit` | `d2_RunSeanceDialog.c:90` |
| 7 | Result shown | frame | `close_requested` | Closed | The close request takes effect and the form is removed. No crypt script was started, so there is nothing to stop. |  | `d2_DestroyForm` | `d2_RunSeanceDialog.c:90` |
| 8 | Result shown | frame |  | Result shown | Nothing was decided in this frame, so the dialog stays open. |  |  | `d2_RunSeanceDialog.c:89` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSeanceDialog(building, result) | The seance flow runs ritual 1, the request for evidence. |
| `ritual-done` | d2_RunSeance returns | The incantation has finished. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the standard way to dismiss a dialog. |
| `frame` | main_RunFrameLoop returns | One pass of the shared frame loop ends. It returns 0 once a close was requested, which ends the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `roll_fail` | input | bool | 0 |  | gm_RandomFloat01() + gv_CalcSeanceBonus(building) - 0.1 < 1.0. The spirit does not come. |
| `script_running` | input | bool | 1 |  | d2_RunSeance returned a script handle. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `target_found` | input | bool | 1 |  | gm_FindMostWantedCrimeTarget(local slot, 4, list, cnt) returned a target. |
| `outcome` | output | int | -1 | 0 = evidence linked, text 0x40ef, 1 = money gift, text 0x40f0, 2 = spirit absent, text 0x40d3, -1 = pending | What the spirit did, shown to the player as text and voice. Held in local b. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSeanceDialog` | C source | RELOC | GOLDTL `0x0058e510` | [`d2_RunSeanceDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunSeanceDialog.c) |

## Notes

- The C file records only the GOLDDETL address. functions.tsv lists RELOC entries for GOLD, GOLDDETL and GOLDTL (0x0058e510).

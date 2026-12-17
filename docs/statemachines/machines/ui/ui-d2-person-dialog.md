# Person tooltip dialog

Generated from [`data/ui/ui-d2-person-dialog.json`](../../data/ui/ui-d2-person-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal read only person sheet (form ToolTip\ToolTip_Personen). It is skipped for entity_state 10 or above. All text, the status tile and five skill bars are built once, then the loop only waits for a right click.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-person-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Person tooltip dialog](../../svg/ui/ui-d2-person-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "State check" as s1
    state "Dialog loop" as s2
    state "Closed" as s3
    state "Rejected" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [entity_state ≥ 10]
    s1 --> s2
    s2 --> s2: right-click
    s2 --> s3: frame [close_requested]
    s2 --> s2: frame
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | No person sheet is on screen. |  |
| State check |  | choice | Decides whether this person may be inspected at all, based on the person's state code. |  |
| Dialog loop |  | normal | The sheet is on screen: name, status tile, age, profession, titles, wealth, partner, faction, up to five related persons and five skill bars. Nothing can be edited. Frame mask 0x677c7. |  |
| Closed |  | final | The sheet was dismissed and its form destroyed. |  |
| Rejected |  | final | No sheet was shown because the person's state code is 10 or above. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | State check | The request for a person sheet arrives. | `close_requested = 0`<br>`partner_text = 0`<br>`age_shown = 0` |  | `d2_RunPersonDialog.c:41` |
| 1 | State check | automatic | `entity_state >= 10` | Rejected | Persons in state 10 or above get no sheet. Which conditions those states stand for (for example dead or removed) is not established here. |  |  | `d2_RunPersonDialog.c:41` |
| 2 | State check | automatic |  | Dialog loop | The sheet is built once from the person's record, always with the age line (the 0x14 test at line 55 cannot be true here). The partner line names a living spouse, else the partner from a running type 0x41 action, else says there is none. | `age_shown = 1`<br>`partner_text = spouse_alive ? 0x30 : (engaged ? 0x31 : 0x32)` | `d2_LoadForm` `d2_CenterDialogWindows` `d2_BuildPersonStatusDesc` `d2_DrawPersonTile` `gm_GetEntityAge` `gm_CalcPersonWealth` `gm_LookupEntityRecordById` `he_StartHandlungSearch` `d2_ShowTxt` `d2_DrawSkillBar` | `d2_RunPersonDialog.c:44` |
| 3 | Dialog loop | right-click |  | Dialog loop | The player dismisses the sheet with the right mouse button. | `close_requested = 1` |  | `d2_RunPersonDialog.c:115` |
| 4 | Dialog loop | frame | `close_requested` | Closed | The sheet disappears and input bounds are reset for the screen underneath. |  | `d2_ResetUiInputAndBounds` `d2_DestroyForm` | `d2_RunPersonDialog.c:119` |
| 5 | Dialog loop | frame |  | Dialog loop | An idle frame: the sheet stays on screen unchanged. |  |  | `d2_RunPersonDialog.c:118` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunPersonDialog(w) | The player asks for the info sheet of a person. |
| `right-click` | Right mouse button released | The player dismisses the sheet. |
| `frame` | main_RunFrameLoop returns | One rendered frame has passed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `entity_state` | input | int | 0 | 0..20 | State code of the inspected person. 10 or above means no sheet is shown. The age line is skipped for 0x14, but that value never gets past the >= 10 test, so the age is always shown. The meaning of the individual codes is not established in this file. |
| `spouse_alive` | input | bool | 0 |  | The person has a spouse record whose health is above 0, so the sheet names the spouse (text 0x30). |
| `engaged` | input | bool | 0 |  | A running action of type 0x41 names this person and its partner record exists, so the sheet names that partner (text 0x31). Type 0x41 is presumably courtship or engagement; not verified. |
| `close_requested` | internal | bool | 0 |  | The sheet was asked to close (d2_DialogCloseRequested). |
| `partner_text` | output | int | 0 | 0 = none, 48 = 0x30 spouse, 49 = 0x31 partner from action 0x41, 50 = 0x32 none | Which partner line the sheet shows. |
| `age_shown` | output | bool | 0 |  | The age line (text 0x2b) is part of the sheet. Always 1: the code skips it for state 0x14, which the entry check already rejected. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunPersonDialog` | C source | RELOC | GOLDTL `0x005918f0` | [`d2_RunPersonDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunPersonDialog.c) |

## Notes

- The C file records only the GOLDDETL address. functions.tsv lists RELOC for GOLDDETL and GOLDTL.

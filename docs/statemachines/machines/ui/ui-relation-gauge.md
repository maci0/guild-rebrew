# Person relation gauge widget

Generated from [`data/ui/ui-relation-gauge.json`](../../data/ui/ui-relation-gauge.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

A small widget record (0x5c bytes) that shows one person: portrait frame, name label, a status text and a relation bar. d2_CreateGauge builds the empty frame and labels. d2_UpdateGauge binds a person to it, picks the status text from the person's role in the Gebaeude (building) prototype, and sets the bar from the relation value toward the local player.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-relation-gauge)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 4 | 9 | `g->state (gauge +0x20)` |

Not yet reviewed by a second reader.

![Person relation gauge widget](../../svg/ui/ui-relation-gauge.svg)

```mermaid
stateDiagram-v2
    state "Record not built" as s0
    state "0 Frame without person" as s1
    state "Pick status text" as s2
    state "1 Person bound" as s3
    [*] --> s0
    s0 --> s1: create
    s1 --> s2: update
    s3 --> s2: update
    s2 --> s3: [amount != 0 && !blocked && role == 1]
    s2 --> s3: [amount != 0 && !blocked && role == 2]
    s2 --> s3: [amount == 0 && !blocked && role == 1]
    s2 --> s3: [amount == 0 && !blocked && role == 2]
    s2 --> s3: [!blocked]
    s2 --> s3
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record not built |  | initial | d2_CreateGauge has not run on this record. |  |
| 0 Frame without person | `0` | normal | Icon element 0x5db, name label with the 'no entity' text, empty status label. Bar id (+0x10) and portrait id (+0x1c) are -1, both 6 entry id arrays are -1. |  |
| Pick status text |  | choice | Choose the status line from the amount, the block byte and the role. |  |
| 1 Person bound | `1` | normal | Portrait, name, relation bar and status text are set. The icon element's associated object points to the person. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record not built | create |  | 0 Frame without person | An empty portrait frame appears with the text for nobody. |  | `d2_AddElementToWindow` `d2_ShowTxt` | `d2_gauge_controls.c:116` |
| 1 | 0 Frame without person | update |  | Pick status text | A person is put into the frame: portrait, title and name appear, and the relation bar is added. | `textId = 0`<br>`segBars = 0` | `d2_SetForm` `d2_AddElementToWindow` `gm_FormatEntityTitleAndName` `d2_SetLabelText` `d2_AddWindowValueGauge` | `d2_gauge_controls.c:155` |
| 2 | 1 Person bound | update |  | Pick status text | The place gets a person again. The old portrait and bar are not removed first, so they stay below the new ones. | `textId = 0`<br>`segBars = 0` | `d2_SetForm` `d2_AddElementToWindow` `gm_FormatEntityTitleAndName` `d2_SetLabelText` `d2_AddWindowValueGauge` | `d2_gauge_controls.c:155` |
| 3 | Pick status text | automatic | `amount != 0 && !blocked && role == 1` | 1 Person bound | The person has an amount (field +0x174) and the owner object holds the building's apprentice job: the line reads the number and text 0x1a39, 'Years as apprentice'. | `textId = 0x1a39`<br>`segBars = full ? 2 : 0`<br>`barValue = (relation + 128) * 100 / 255` | `io_FormatTextBuffer` `d2_SetLabelText` `d2_DrawSegmentedBar` `d2_SetElementValue` | `d2_gauge_controls.c:167` |
| 4 | Pick status text | automatic | `amount != 0 && !blocked && role == 2` | 1 Person bound | The person has an amount and the owner object holds the building's journeyman job: the line reads the number and text 0x1a3a, 'Years as journeyman'. | `textId = 0x1a3a`<br>`segBars = full ? 2 : 0`<br>`barValue = (relation + 128) * 100 / 255` | `io_FormatTextBuffer` `d2_SetLabelText` `d2_DrawSegmentedBar` `d2_SetElementValue` | `d2_gauge_controls.c:170` |
| 5 | Pick status text | automatic | `amount == 0 && !blocked && role == 1` | 1 Person bound | The person has no amount and holds the apprentice job: text 0x1a3b, 'Apprentice', stands alone. | `textId = 0x1a3b`<br>`segBars = full ? 2 : 0`<br>`barValue = (relation + 128) * 100 / 255` | `io_FormatTextBuffer` `d2_SetLabelText` `d2_DrawSegmentedBar` `d2_SetElementValue` | `d2_gauge_controls.c:178` |
| 6 | Pick status text | automatic | `amount == 0 && !blocked && role == 2` | 1 Person bound | The person has no amount and holds the journeyman job: text 0x1a3c, 'Journeyman', stands alone. | `textId = 0x1a3c`<br>`segBars = full ? 2 : 0`<br>`barValue = (relation + 128) * 100 / 255` | `io_FormatTextBuffer` `d2_SetLabelText` `d2_DrawSegmentedBar` `d2_SetElementValue` | `d2_gauge_controls.c:181` |
| 7 | Pick status text | automatic | `!blocked` | 1 Person bound | The role is neither of the two, so the status line repeats the person's title and name. | `segBars = full ? 2 : 0`<br>`barValue = (relation + 128) * 100 / 255` | `d2_SetLabelText` `d2_DrawSegmentedBar` `d2_SetElementValue` | `d2_gauge_controls.c:172` |
| 8 | Pick status text | automatic |  | 1 Person bound | The person is marked (byte +0x164), so no status line is written. | `segBars = full ? 2 : 0`<br>`barValue = (relation + 128) * 100 / 255` | `d2_DrawSegmentedBar` `d2_SetElementValue` | `d2_gauge_controls.c:187` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | d2_CreateGauge(x, y, gauge) | A screen that lists staff or persons reserves a place for one of them. |
| `update` | d2_UpdateGauge(person, gauge, full) | The screen assigns a person to the place. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `amount` | input | int | 0 |  | Person field +0x174, the number of years shown with 'Years as apprentice' or 'Years as journeyman'. Nonzero selects the texts that include a number. |
| `blocked` | input | bool | 0 |  | Person byte +0x164 is nonzero. Then no status text is written. |
| `role` | input | int | 1 | 0 = neither, 1 = apprentice job (prototype role_230), 2 = journeyman job (prototype role_22f) | Comparison of byte +0x165 of the gauge's owner object with the two role bytes of the building prototype. |
| `full` | input | bool | 0 |  | Third argument of d2_UpdateGauge. Adds two segmented bars. |
| `relation` | input | int | 0 | -128..127 | gm_GetEntityRelation(local player slot, owner id). |
| `textId` | output | int | 0 | 0 = none, 6713 = 0x1a39, 6714 = 0x1a3a, 6715 = 0x1a3b, 6716 = 0x1a3c | Text id used for the status line. |
| `barValue` | output | int | 0 | 0..100 | Relation bar value, (relation + 128) * 100 / 255. |
| `segBars` | output | int | 0 |  | Number of segmented bars drawn (0 or 2). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_CreateGauge` | C source | RELOC | GOLDTL `0x005b58a0` | [`d2_gauge_controls.c`](../../../../src/Develop/Units/d2.v1/d2_gauge_controls.c) |
| `d2_UpdateGauge` | C source | RELOC | GOLDTL `0x005b59c0` | [`d2_gauge_controls.c`](../../../../src/Develop/Units/d2.v1/d2_gauge_controls.c) |

## Notes

- Texts 0x1a39 to 0x1a3c are 'Years as apprentice', 'Years as journeyman', 'Apprentice' and 'Journeyman' in the game's text data (key _MN_PERSONALBUCH_QUARTALE). In the building prototype data (A_Geb.dat) role_22f holds the journeyman job and role_230 the apprentice job of each building type, for example Journeyman Blacksmith 0x11 and Apprentice Blacksmith 0x12, Journeyman Thief 1 and Apprentice Thief 2. Person byte +0x164 is still unnamed.
- With full set, the two segmented bars show person bytes +0x83 and +0x82 with resource 0x4df at y + 0x64 and y + 0x74.
- d2_UpdateGauge has addresses for GOLDTL and GOLDDETL only (GOLD 0x005aa340 is listed in functions.tsv as RELOC but has no ADDRESS comment in the file). d2_CreateGauge exists in all three client editions. GOLD writes x and y in the opposite order and uses control field offsets 0x4c and 0x5c instead of 0x5c and 0x6c.

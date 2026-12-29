# Chronicle date label

Generated from [`data/events/history-date-parse.json`](../../data/events/history-date-parse.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md) / [Town chronicle reader](history-text-reader.md)

hst_ParseDate reads a ten character date label DD.MM.YYYY from the history file. The year is returned relative to 1400. A day or month of 00 means it is not known, and the displayed date becomes shorter.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/history-date-parse)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 5 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Chronicle date label](../../svg/events/history-date-parse.svg)

```mermaid
stateDiagram-v2
    state "Check the label" as s0
    state "Choose the date line" as s1
    state "Remember the date" as s2
    state "Not a date" as s3
    state "Date read" as s4
    [*] --> s0
    s0 --> s3: [!enabled || !label_ok]
    s0 --> s3: [length != 10]
    s0 --> s1
    s1 --> s2: [(flags & 4) != 0]
    s1 --> s2: [(flags & 2) == 0]
    s1 --> s2: [month == 0]
    s1 --> s2: [day == 0]
    s1 --> s2
    s2 --> s4: [(flags & 1) != 0]
    s2 --> s4
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Check the label |  | initial, choice | The label is fetched from the text bank and tested for the shape of a date. |  |
| Choose the date line |  | choice | The date was read and the caller's flags choose how it is written out. |  |
| Remember the date |  | choice | The date may be kept so that later commentary can refer to the same event. |  |
| Not a date |  | final | Return value 0. The reader switches the chronicle off. |  |
| Date read |  | final | Return value 1 with the year counted from 1400. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Check the label | automatic | `!enabled \|\| !label_ok` | Not a date | No history text is loaded, or the label is missing or too long. | returns `0` |  | `hst_ParseDate:18` |
| 1 | Check the label | automatic | `length != 10` | Not a date | The label is ordinary text. The message 'Label is not a <<DATE>>' is formatted but not shown anywhere. | returns `0` |  | `hst_ParseDate:211` |
| 2 | Check the label | automatic |  | Choose the date line | Day, month and year are cut out of the label at positions 0, 3 and 6; 0x578 is the year 1400. |  |  | `hst_ParseDate:55` |
| 3 | Choose the date line | automatic | `(flags & 4) != 0` | Remember the date | The caller wants the label unchanged, to compare it with another date. | `style = 3` |  | `hst_ParseDate:56` |
| 4 | Choose the date line | automatic | `(flags & 2) == 0` | Remember the date | The caller only needs the year. | `style = 4` |  | `hst_ParseDate:99` |
| 5 | Choose the date line | automatic | `month == 0` | Remember the date | Only the year is known: the line reads town name and year. | `style = 2` | `io_sprintf` | `hst_ParseDate:102` |
| 6 | Choose the date line | automatic | `day == 0` | Remember the date | The day is unknown: the line reads town name, month name and year. | `style = 1` | `io_sprintf` | `hst_ParseDate:112` |
| 7 | Choose the date line | automatic |  | Remember the date | The full date is known and is written with the town name in front. | `style = 0` | `io_sprintf` | `hst_ParseDate:121` |
| 8 | Remember the date | automatic | `(flags & 1) != 0` | Date read | The date becomes the key of the current event for the KOMMENTARE (commentary) command. | `remembered = 1`<br>returns `1` |  | `hst_ParseDate:130` |
| 9 | Remember the date | automatic |  | Date read | The date is only used by the caller. | returns `1` |  | `hst_ParseDate:209` |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `enabled` | input | bool | 1 |  | hst_CommandlineErrorFlag is not 0 and a history text is loaded (hst_HistoryTextBase != -1). |
| `label_ok` | input | bool | 1 |  | The text label exists and is not longer than 0x17c0 characters. |
| `length` | input | int | 10 | 0..64 | Length of the label text. A date has exactly 10 characters. |
| `day` | input | int | 1 | 0..31 | Day in the label; 0 means no exact day is given. |
| `month` | input | int | 1 | 0..12 | Month in the label; 0 means only the year is given. |
| `flags` | input | int | 3 | 1 = remember the raw date as the last shown entry, 2 = write a readable date line, 4 = copy the raw date text | What the caller wants to have done with the date. |
| `style` | output | int | 0 | 0 = town, day month year, 1 = town, month year, 2 = town, year, 3 = raw label, 4 = no line | How the date appears above the chronicle text. |
| `remembered` | output | bool | 0 |  | The raw date was stored in hst_EventHistoryFlags, where the commentary command looks it up. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `hst_ParseDate` | C source | EXACT | GOLDTL `0x004b3010` | [`hst_text.c`](../../../../src/Develop/DieGildeAddOn/game/hst_text.c) |

## Notes

- Month names are text ids month + 0x4f.
- Labels with ids of 0x4800 and above are treated as direct string pointers.
- Both DirectDraw editions use eight aligned fill and copy blocks for scratch buffers, date fields, and the remembered label (GOLD and GOLDDE 0x004b2ed0).

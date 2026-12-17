# Town chronicle reader

Generated from [`data/events/history-text-reader.json`](../../data/events/history-text-reader.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md)

Each town has a history text file (historie\text_H_<town>) with dated entries. An entry is three labels: the date, the text shown to the player and a command line with effects on the town. hst_HistoryTextActive says whether the chronicle can still be read; the cursor moves forward through the entries as the years pass.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/history-text-reader)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 4 | 15 | `hst_HistoryTextActive` |

Reviewed: a second reader compared every transition with the code.

![Town chronicle reader](../../svg/events/history-text-reader.svg)

```mermaid
stateDiagram-v2
    state "Chronicle off" as s0
    state "Chronicle on" as s1
    state "Compare entry date" as s2
    state "Move to next entry" as s3
    [*] --> s0
    s1 --> s0: load [!file_ok]
    s1 --> s1: load
    s0 --> s0: load
    s0 --> s1: enable
    s1 --> s0: disable
    s0 --> s0: read
    s1 --> s0: read [!date_ok]
    s1 --> s2: read
    s2 --> s3: [age == 1 && !pass_ok]
    s2 --> s3: [age == 1 && text_empty]
    s2 --> s3: [age == 1]
    s2 --> s1: [age ＜ 1]
    s2 --> s3
    s3 --> s0: [at_end]
    s3 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Chronicle off | `0` | initial | No history text is available or it has been read to the end. Readers get code 3 and no scroll opens. |  |
| Chronicle on | `1` | normal | Dated entries remain and the next one waits at the cursor. |  |
| Compare entry date |  | choice | The entry's year is compared with the current game year. |  |
| Move to next entry |  | choice | The cursor moves by three labels: date, text and command line. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Chronicle on | load | `!file_ok` | Chronicle off | The town has no history file, so there is no chronicle in this game. | `entries_passed = 0` | `txt_FindTextBank` `txt_ReloadTextFile` | `hst_LoadHistoryText.c:50` |
| 1 | Chronicle on | load |  | Chronicle on | The cursor is set to the first entry of the town's file and the four person groups are emptied. | `entries_passed = 0` | `txt_FindTextBank` | `hst_LoadHistoryText.c:57` |
| 2 | Chronicle off | load |  | Chronicle off | Loading sets the cursor but never switches the chronicle on by itself. | `entries_passed = 0` |  | `hst_LoadHistoryText.c:57` |
| 3 | Chronicle off | enable |  | Chronicle on | The chronicle is allowed to appear in this game. |  | `hst_SetHistoryScrollModeFlag` | `0x005452de` |
| 4 | Chronicle on | disable |  | Chronicle off | The chronicle is suppressed for a session started with mask 4 of the client mode byte (test al, 4 at 0x005438f3). What this mask stands for is not decided here. |  | `hst_SetHistoryScrollModeFlag` | `0x00543905` |
| 5 | Chronicle off | read |  | Chronicle off | Nothing to read: the caller does not open a scroll. | `result = 3`<br>returns `3` |  | `0x004b3740` |
| 6 | Chronicle on | read | `!date_ok` | Chronicle off | The label at the cursor is not a date. The file is considered broken or finished and the chronicle is switched off. | `result = 4`<br>returns `4` | `hst_ParseDate` | `0x004b37fe` |
| 7 | Chronicle on | read |  | Compare entry date | A dated entry was found; its year decides what happens. |  | `hst_ParseDate` | `0x004b3768` |
| 8 | Compare entry date | automatic | `age == 1 && !pass_ok` | Move to next entry | The entry is due, but a placeholder could not be filled (for example no person holds the named Amt, office). The entry is dropped silently. | `result = 5` | `hst_ParseTextPasses` | `0x004b3784` |
| 9 | Compare entry date | automatic | `age == 1 && text_empty` | Move to next entry | The entry is due but has no text, so it is not shown. Its command line has already run if the caller asked for command lines (hst_ParseTextPasses runs it before the text is tested). | `result = 6` |  | `0x004b3793` |
| 10 | Compare entry date | automatic | `age == 1` | Move to next entry | An event of last year is due. Its text is built with real names of town people and, if the caller asks for it, its command line is executed. | `result = 1` | `hst_ParseTextPasses` `hst_ParseCommandline_2nd_Pass` | `0x004b376a` |
| 11 | Compare entry date | automatic | `age < 1` | Chronicle on | The next entry lies in this year or the future. The cursor stays on it until its time comes. | `result = 2`<br>returns `2` |  | `0x004b378d` |
| 12 | Compare entry date | automatic |  | Move to next entry | The entry is two or more years old and was missed, so it is skipped. | `result = 0` |  | `0x004b3791` |
| 13 | Move to next entry | automatic | `at_end` | Chronicle off | That was the last entry. The chronicle goes silent for the rest of the game. | `entries_passed = entries_passed + 1` |  | `0x004b37b4` |
| 14 | Move to next entry | automatic |  | Chronicle on | More entries remain; the cursor points at the next date. | `entries_passed = entries_passed + 1` |  | `0x004b37ab` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `load` | hst_LoadHistoryText() | The game loop prepares the chronicle of the active town for a game. |
| `enable` | hst_SetHistoryScrollModeFlag(1) | WinMain switches the chronicle on in its start-up path. |
| `disable` | hst_SetHistoryScrollModeFlag(0) | main_RunGameLoop switches the chronicle off when mask 4 of the client mode byte (0x7747b0) is set. |
| `read` | hst_ReadNextChronicleEntry / hst_ReadDueText | A scroll window asks for the next entry that is due. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `file_ok` | input | bool | 1 |  | The history text file of the active town is loaded or could be loaded. |
| `date_ok` | input | bool | 1 |  | The label at the cursor is a valid date (hst_ParseDate). |
| `age` | input | int | 1 | -50..50 | Current game year minus the year of the entry. 1 means last year, which is the entry that is due now. |
| `pass_ok` | input | bool | 1 |  | The placeholders in the entry text could be filled in (hst_ParseTextPasses). |
| `text_empty` | input | bool | 0 |  | The entry has a date and perhaps commands, but no text to show. |
| `at_end` | input | bool | 0 |  | The cursor has moved past the last label of the file. |
| `result` | output | int | 0 | 0 = entry too old, skipped, 1 = text delivered, 2 = entry not due yet, 3 = chronicle inactive, 4 = bad date, 5 = text could not be built, 6 = empty text | What the reader tells the scroll window about the next entry. |
| `entries_passed` | output | int | 0 | 0.. | Entries the cursor has moved past since the file was loaded. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `hst_LoadHistoryText` | C source | RELOC | GOLDTL `0x004b1e60` | [`hst_LoadHistoryText.c`](../../../../src/Develop/DieGildeAddOn/game/hst_LoadHistoryText.c) |
| `hst_SetHistoryScrollModeFlag` | C source | RELOC | GOLDTL `0x004b20d0` | [`hst_SetHistoryScrollModeFlag.c`](../../../../src/Develop/DieGildeAddOn/game/hst_SetHistoryScrollModeFlag.c) |
| `hst_ReadNextChronicleEntry` | native disassembly | NEAR_MATCHING | GOLDTL `0x004b3720` | [`hst_ReadNextChronicleEntry.c`](../../../../src/Develop/DieGildeAddOn/game/hst_ReadNextChronicleEntry.c) |
| `hst_ReadDueText` | native disassembly | NEAR_MATCHING | GOLDTL `0x004b33c0` | [`hst_ReadDueText.c`](../../../../src/Develop/DieGildeAddOn/game/hst_ReadDueText.c) |
| `hst_ParseTextPasses` | C source | RELOC | GOLDTL `0x004b2dd0` | [`hst_ParseTextPasses.c`](../../../../src/Develop/DieGildeAddOn/game/hst_ParseTextPasses.c) |
| `WinMain` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00544c50` | [`WinMain.c`](../../../../src/Develop/DieGildeAddOn/game/WinMain.c) |
| `main_RunGameLoop` | native disassembly | NEAR_MATCHING | GOLDTL `0x005438c0` | [`main_RunGameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunGameLoop.c) |

## Sub-machines

- [Chronicle command line](history-command-dispatch.md): The third label of a chronicle entry is a command line with space separated words. hst_ParseCommandline_2nd_Pass looks each word up in a table of 27 command names and calls the handler, which changes the town: fires, sieges, taxes, laws, punishments. Commands may name a person slot of the group that the entry text filled before.
- [Chronicle date label](history-date-parse.md): hst_ParseDate reads a ten character date label DD.MM.YYYY from the history file. The year is returned relative to 1400. A day or month of 00 means the exact day or month is not known, and the displayed date becomes shorter.
- [Chronicle text placeholder](history-context-dispatch.md): Chronicle texts contain placeholders such as _NEW0_BUERGERMEISTER. hst_ParseContext picks a fitting person, building or amount from the running game and writes its name into the text. A group remembers up to eight picks so that later placeholders and the command line mean the same person.

## Notes

- After results 0, 5 and 6 the native function loops and examines the next entry at once; in the simulator fire read again.
- hst_ReadDueText (0x004b33c0) has the same flow but builds the text with hst_ParseText_Real, never runs command lines and has no result 5.
- hst_ParseText_Fake_2nd_Pass (NEAR_MATCHING, GOLDTL 0x004b2a10) was compared with native code for its return values: it returns 0 after the syntax error message 0x680ae0 (a space inside a label, more than two dashes, no digit after two dashes, a label left open at the end; returns at 0x004b2b83, 0x004b2ce8, 0x004b2d15) and 0 when hst_ParseContext fails, clearing the first field of the slot from hst_ParseCommandline_1st_Pass (0x004b2d7f-0x004b2d94). Otherwise it copies the expanded text and returns 1 (0x004b2dbb). This agrees with the C body, so a failed placeholder means a failed text result.
- GOLD compiles the flag setter as hst_SetHistoryScrollMode in hst_ParseCommandline_1st_Pass.c (0x004b1f90).

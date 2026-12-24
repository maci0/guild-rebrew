# Carrying out a sentence

Generated from [`data/cutscenes/cut-prozess-punishment.json`](../../data/cutscenes/cut-prozess-punishment.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Court trial (Prozess)](cut-prozess-trial.md)

Turns the sentence of the judge into consequences for the convicted person. The hosting machine sends the needed commands.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-prozess-punishment)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 8 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Carrying out a sentence](../../svg/cutscenes/cut-prozess-punishment.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Awaiting the sentence" as s0
    state "Which sentence?" as s1
    state "Pillory" as s2
    state "Fine" as s3
    state "Locked up" as s4
    state "Office lost" as s5
    state "Lower title" as s6
    state "Condemned to death" as s7
    [*] --> s0
    s0 --> s1: sentence-given
    s1 --> s2: [sentence == 0 || sentence == 2]
    s1 --> s3: [sentence == 1]
    s1 --> s3: [sentence == 3]
    s1 --> s4: [sentence == 4 || sentence == 6 || sentence == 8]
    s1 --> s5: [sentence == 5]
    s1 --> s6: [sentence == 7]
    s1 --> s7: [sentence == 9 && has_office]
    s1 --> s7: [sentence == 9]
    s1 --> s0
    s2 --> [*]
    s3 --> [*]
    s4 --> [*]
    s5 --> [*]
    s6 --> [*]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Awaiting the sentence |  | initial | The convicted person stands before the judge. |  |
| Which sentence? |  | choice | The number decides what happens. |  |
| Pillory |  | final | The person stands in the Pranger (pillory) through action 0x5c, HE_PRANGER, and loses 3 action points a day for one or three days. The packet carries a time one hour ahead, but the start handler books the first loss 5 minutes after creation. |  |
| Fine |  | final | The person pays three percent of his wealth, once or four times, through action 0x5b, HE_GELDSTRAFE (fine). The packet time is one hour ahead. |  |
| Locked up |  | final | The person cannot act for some time. |  |
| Office lost |  | final | The person loses the office. |  |
| Lower title |  | final | The citizen title drops to level 2, or to level 1 if it was low already. |  |
| Condemned to death |  | final | The person is locked up for good and the execution is planned with up to 16 spectators. | [Execution (Hinrichtung)](cut-hinrichtung.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Awaiting the sentence | sentence-given |  | Which sentence? | The host carries out what the judge decided. |  |  | `cut_ExecuteProzessPunishment:14` |
| 1 | Which sentence? | automatic | `sentence == 0 \|\| sentence == 2` | Pillory | The mildest or the third level: the pillory, for one day (sentence 0) or three days (sentence 2). |  | `cm_SendCopyEntityData` | `cut_ExecuteProzessPunishment:16` |
| 2 | Which sentence? | automatic | `sentence == 1` | Fine | One payment. | `fine = wealth * 3 / 100`<br>`payments = 1` | `cm_SendCopyEntityData` | `cut_ExecuteProzessPunishment:30` |
| 3 | Which sentence? | automatic | `sentence == 3` | Fine | Four payments. | `fine = wealth * 3 / 100`<br>`payments = 4` | `cm_SendCopyEntityData` | `cut_ExecuteProzessPunishment:58` |
| 4 | Which sentence? | automatic | `sentence == 4 \|\| sentence == 6 \|\| sentence == 8` | Locked up | Locked up for a short, middle or long term. | `block_term = sentence / 2 - 1` | `cm_SendBlockCharacter` | `cut_ExecuteProzessPunishment:72` |
| 5 | Which sentence? | automatic | `sentence == 5` | Office lost | The office is taken away. |  | `amt_SendOfficeCommand` | `cut_ExecuteProzessPunishment:75` |
| 6 | Which sentence? | automatic | `sentence == 7` | Lower title | The title is lowered. |  | `cm_RequestChangeAttribute` | `cut_ExecuteProzessPunishment:81` |
| 7 | Which sentence? | automatic | `sentence == 9 && has_office` | Condemned to death | The office falls vacant and the execution is put on the calendar. | `block_term = 255` | `cm_SendBlockCharacter` `cm_EnqueueStagedPacket` `amt_SendOfficeCommand` | `cut_ExecuteProzessPunishment:126` |
| 8 | Which sentence? | automatic | `sentence == 9` | Condemned to death | The execution is put on the calendar. | `block_term = 255` | `cm_SendBlockCharacter` `cm_EnqueueStagedPacket` | `cut_ExecuteProzessPunishment:122` |
| 9 | Which sentence? | automatic |  | Awaiting the sentence | An unknown sentence has no effect. |  |  | `cut_ExecuteProzessPunishment:128` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `sentence-given` | Sentence announced | The judge has spoken. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `sentence` | input | int | 3 | 0..9 | Sentence from 0 (mild) to 9 (death). |
| `has_office` | input | bool | 1 |  | The convicted person holds an office (Amt). |
| `human` | input | bool | 1 |  | The convicted person has person state 6 or 7 (a human player). The execution event then gets flags 0xa2 instead of 0x22: mask 0x80 makes cut_CutsceneReady wait while a human participant is busy in another scene instead of striking him off. No transition guard depends on it; it changes only the flags of the planned execution. |
| `wealth` | input | int | 10000 | 0..10000000 | Wealth of the convicted person. |
| `fine` | output | int | 0 | 0..10000000 | Money taken per payment: three percent of the wealth. |
| `payments` | output | int | 0 | 0..4 | Number of payments. |
| `block_term` | output | int | 0 | 0 = not blocked, 1 = short, 2 = middle, 3 = long, 255 = for good | Length code of the block. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_ExecuteProzessPunishment` | C source | RELOC | GOLDTL `0x004f6850` | [`cut_ExecuteProzessPunishment.c`](../../../../src/Develop/DieGildeAddOn/game/cut_ExecuteProzessPunishment.c) |
| `cut_FormatProzessPunishment` | C source | RELOC | GOLDTL `0x004f6ce0` | [`cut_FormatProzessPunishment.c`](../../../../src/Develop/DieGildeAddOn/game/cut_FormatProzessPunishment.c) |

## Notes

- The execution time is set near cut_ExecuteProzessPunishment:111 (one day later, at 10:00). The method is random among five (cut_ExecuteProzessPunishment:116).

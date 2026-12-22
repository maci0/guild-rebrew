# Charge text by crime kind

Generated from [`data/offices/gs-straftat-text-format.json`](../../data/offices/gs-straftat-text-format.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md) / [Crime record state (Straftat)](gs-straftat-record-state.md)

Builds the sentence that names a crime in the trial. The crime kind selects one of three range handlers and inside it one text id. Text ids come in pairs: the id as listed is used for a repeated offence and the next id for a single one.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gs-straftat-text-format)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 6 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Charge text by crime kind](../../svg/offices/gs-straftat-text-format.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Range of the crime kind" as s1
    state "Kinds 0 to 8" as s2
    state "Kinds 9 to 0x10" as s3
    state "Kinds 0x11 to 0x1c" as s4
    state "Text written" as s5
    [*] --> s0
    s0 --> s1: format
    s1 --> s2: [kind ＜ 9]
    s1 --> s3: [kind ＜ 0x11]
    s1 --> s4: [kind ＜ 0x1d]
    s1 --> s5
    s2 --> s5: [kind == 2]
    s2 --> s5: [kind == 3]
    s2 --> s5: [kind == 4]
    s2 --> s5: [kind == 8]
    s2 --> s5
    s3 --> s5: [kind == 0xe]
    s3 --> s5: [kind == 0x10]
    s3 --> s5
    s4 --> s5
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No charge text is being built. |  |
| Range of the crime kind |  | choice | Kinds below 9, below 0x11 and below 0x1d go to three separate handlers. |  |
| Kinds 0 to 8 |  | choice | Minor offences. Only kinds 2, 3, 4 and 8 have a text. |  |
| Kinds 9 to 0x10 |  | choice | Only kinds 0xe and 0x10 have a text. |  |
| Kinds 0x11 to 0x1c |  | choice | Serious crimes. Every kind in the range has a text. |  |
| Text written |  | final | The output buffer holds the charge sentence or the fallback sentence. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | format |  | Range of the crime kind | The charge is routed by its kind. | `text_id = 0`<br>`ret = 0` |  | `gs_FormatStraftatText.c:14` |
| 1 | Range of the crime kind | automatic | `kind < 9` | Kinds 0 to 8 | The charge is a minor offence (kinds 0 to 8). |  |  | `gs_FormatStraftatText.c:14` |
| 2 | Range of the crime kind | automatic | `kind < 0x11` | Kinds 9 to 0x10 | An offence of the middle range. |  |  | `gs_FormatStraftatText.c:17` |
| 3 | Range of the crime kind | automatic | `kind < 0x1d` | Kinds 0x11 to 0x1c | The charge is a serious crime (kinds 0x11 to 0x1c). |  |  | `gs_FormatStraftatText.c:20` |
| 4 | Range of the crime kind | automatic |  | Text written | An unknown kind writes nothing and returns 0. | returns `0` |  | `gs_FormatStraftatText.c:23` |
| 5 | Kinds 0 to 8 | automatic | `kind == 2` | Text written | Kind 2. The sentence takes the culprit and a second text chosen from the record value at +0x1d, with base 0x13f9 when the dword at +4 is below 0x75 and 0x13fb otherwise. | `text_id = 0x140a + (times <= 1)`<br>`ret = 1`<br>returns `1` |  | `gs_FormatStraftatTextLow.c:37` |
| 6 | Kinds 0 to 8 | automatic | `kind == 3` | Text written | Kind 3. The sentence names only the culprit. | `text_id = 0x140f + (times <= 1)`<br>`ret = 1`<br>returns `1` |  | `gs_FormatStraftatTextLow.c:45` |
| 7 | Kinds 0 to 8 | automatic | `kind == 4` | Text written | Kind 4. The sentence names culprit and victim. | `text_id = 0x1414 + (times <= 1)`<br>`ret = 1`<br>returns `1` |  | `gs_FormatStraftatTextLow.c:48` |
| 8 | Kinds 0 to 8 | automatic | `kind == 8` | Text written | Kind 8. The sentence names only the culprit. | `text_id = 0x1428 + (times <= 1)`<br>`ret = 1`<br>returns `1` |  | `gs_FormatStraftatTextLow.c:51` |
| 9 | Kinds 0 to 8 | automatic |  | Text written | No charge exists for this kind. The buffer gets the German sentence 'Hm, das ist doch nicht verboten' (that is not forbidden). | returns `0` |  | `gs_FormatStraftatTextLow.c:54` |
| 10 | Kinds 9 to 0x10 | automatic | `kind == 0xe` | Text written | Kind 0xe. The sentence names culprit, then victim. | `text_id = 0x1446 + (times <= 1)`<br>`ret = 1`<br>returns `1` |  | `gs_FormatStraftatTextMid.c:35` |
| 11 | Kinds 9 to 0x10 | automatic | `kind == 0x10` | Text written | Kind 0x10. The sentence names victim, then culprit. | `text_id = 0x1450 + (times <= 1)`<br>`ret = 1`<br>returns `1` |  | `gs_FormatStraftatTextMid.c:38` |
| 12 | Kinds 9 to 0x10 | automatic |  | Text written | No charge exists for this kind. The same fallback sentence is written. | returns `0` |  | `gs_FormatStraftatTextMid.c:41` |
| 13 | Kinds 0x11 to 0x1c | automatic |  | Text written | Each kind from 0x11 to 0x1c has its own sentence, five text ids apart. Kinds 0x11, 0x12 and 0x1b name only the culprit, 0x13, 0x16 and 0x19 name the victim first, the others the culprit first. Kind 0x18 also names a building and orders its arguments by game language. | `text_id = 0x1455 + (kind - 0x11) * 5 + (times <= 1)`<br>returns `0` |  | `gs_FormatStraftatTextHigh.c:40` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `format` | gs_FormatStraftatText(out, record, times) | cut_RunProzess asks for the wording of one charge. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 2 | 0..32 | Crime kind byte of the record (+0x1c). |
| `times` | input | int | 1 | 0..20 | Third argument: how often the crime was committed. |
| `text_id` | output | int | 0 |  | Text id used for the sentence. 0 when the fallback text or nothing is written. |
| `ret` | output | int | 0 |  | Return value: 1 when a low or middle handler knew the kind, otherwise 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gs_FormatStraftatText` | C source | RELOC | GOLDTL `0x004f56b0` | [`gs_FormatStraftatText.c`](../../../../src/Develop/DieGildeAddOn/game/gs_FormatStraftatText.c) |
| `gs_FormatStraftatTextLow` | C source | RELOC | GOLDTL `0x004f51d0` | [`gs_FormatStraftatTextLow.c`](../../../../src/Develop/DieGildeAddOn/game/gs_FormatStraftatTextLow.c) |
| `gs_FormatStraftatTextMid` | C source | RELOC | GOLDTL `0x004f5300` | [`gs_FormatStraftatTextMid.c`](../../../../src/Develop/DieGildeAddOn/game/gs_FormatStraftatTextMid.c) |
| `gs_FormatStraftatTextHigh` | C source | RELOC | GOLDTL `0x004f53a0` | [`gs_FormatStraftatTextHigh.c`](../../../../src/Develop/DieGildeAddOn/game/gs_FormatStraftatTextHigh.c) |

## Notes

- gs_FormatStraftatTextHigh returns 0 on every path, also after writing a text. The low and middle handlers return 1 for a known kind.
- The victim is looked up from the record id at +0x12. If the record is gone the index 0xfffe is passed to the text formatter.
- For kind 0x18 the building name comes from the id at +0x21 through the format '%1G', with the default word 'Gebaeude' (written with a-umlaut in the binary). Languages 0 and 1 pass culprit, victim, building. Language 2 passes culprit, building, victim.
- The names of the crime kinds are not in these files. The text ids 0x140a to 0x148c identify them in the string table.
- The three range handlers are pure mappings from kind to text id and argument order. They are listed as part of this dispatcher in the ledger.

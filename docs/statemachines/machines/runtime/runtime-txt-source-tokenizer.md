# Text source line scanner

Generated from [`data/runtime/runtime-txt-source-tokenizer.json`](../../data/runtime/runtime-txt-source-tokenizer.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Game text compile at start](runtime-txt-compile.md)

Inside txt_OpenText each line of a text source file is scanned character by character through a jump table. The scanner keeps a comment depth and a flag that says a quoted text was started and still needs its closing ';'. Labels start with '_', text variants with '(' and random text lists with '{'.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-txt-source-tokenizer)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 27 |  |

Reviewed: a second reader compared every transition with the code.

![Text source line scanner](../../svg/runtime/runtime-txt-source-tokenizer.svg)

```mermaid
stateDiagram-v2
    state "Between entries" as s0
    state "Text read, ' ' expected" as s1
    state "Inside a block comment" as s2
    state "Scan aborted" as s3
    [*] --> s0
    s0 --> s3: quote [text_overflow]
    s0 --> s1: quote [!bad_syntax]
    s0 --> s0: quote
    s1 --> s3: quote [text_overflow]
    s1 --> s1: quote [!bad_syntax]
    s1 --> s1: quote
    s1 --> s3: semicolon [entries ≥ 0x4800]
    s1 --> s0: semicolon
    s0 --> s3: semicolon [entries ≥ 0x4800]
    s0 --> s0: semicolon
    s1 --> s3: underscore
    s0 --> s3: underscore [labels_full]
    s0 --> s0: underscore
    s0 --> s0: paren [!bad_syntax]
    s0 --> s0: paren
    s0 --> s0: brace
    s0 --> s0: open-comment [closes_on_line]
    s0 --> s2: open-comment
    s1 --> s2: close-comment
    s1 --> s1: open-comment [closes_on_line]
    s1 --> s2: open-comment
    s0 --> s2: close-comment
    s2 --> s1: line [closes_on_line && pending]
    s2 --> s0: line [closes_on_line]
    s2 --> s2: line
    s0 --> s0: line
    s1 --> s1: line
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between entries | `depth == 0, pending == 0` | initial | The scanner expects a label, a quoted text or a comment. |  |
| Text read, ';' expected | `pending == 1` | normal | A quoted text was stored for the current label. The entry is complete only when the ';' arrives. |  |
| Inside a block comment | `depth != 0` | normal | Lines are skipped until one closes the comment. A depth of -1 after a stray "*/" skips lines the same way. |  |
| Scan aborted |  | final | txt_OpenText frees the text buffer and returns 0. Missing ';' names file and line in a box, too many labels names the line, too many entries shows "Zuviele Textenums!". An entry text over 0xfff bytes only formats "String too long in file %s in line %i" without a box and leaves the file open. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between entries | quote | `text_overflow` | Scan aborted | The entry text would pass 0xfff bytes. "String too long in file %s in line %i" is formatted, the text buffer freed and the compile ends without a box. | `err = 4` | `sprintf` `m_FreeTracked` | `0x0042d22c` |
| 1 | Between entries | quote | `!bad_syntax` | Text read, ';' expected | The text between the quotes is taken as the wording of the current entry. A comment inside the quotes is cut out; a "*/" before the "/*" or a missing "*/" shows "Missing '/*'" or "Missing '*/'" but the text is still stored. Further pieces after a comma on the same line are appended, joined with '\|'. | `pending = 1` |  | `0x0042ca94` |
| 2 | Between entries | quote |  | Between entries | The quoted text has no closing quote or is longer than 0xff bytes: "Syntax error in file %s in line %i" or "Line too long in file %s in line %i" is shown. Scanning goes on after the opening quote and no text is stored. | `err = 2` | `sprintf` `MessageBoxA` | `0x0042c857` |
| 3 | Text read, ';' expected | quote | `text_overflow` | Scan aborted | The entry text would pass 0xfff bytes. "String too long in file %s in line %i" is formatted, the text buffer freed and the compile ends without a box. | `err = 4` | `sprintf` `m_FreeTracked` | `0x0042d22c` |
| 4 | Text read, ';' expected | quote | `!bad_syntax` | Text read, ';' expected | A further quoted piece before the ';' is appended to the text of the same entry. The flag stays set. |  |  | `0x0042ca94` |
| 5 | Text read, ';' expected | quote |  | Text read, ';' expected | A further quoted piece is malformed. The box is shown, scanning goes on after the quote and the pending flag stays set. | `err = 2` | `sprintf` `MessageBoxA` | `0x0042c857` |
| 6 | Text read, ';' expected | semicolon | `entries >= 0x4800` | Scan aborted | The entry table is full. "Zuviele Textenums!" (too many text enums) is shown. | `err = 3` | `MessageBoxA` `m_FreeTracked` | `0x0042cc9b` |
| 7 | Text read, ';' expected | semicolon |  | Between entries | The entry is complete and counted. | `pending = 0`<br>`entries++` |  | `0x0042ccbc` |
| 8 | Between entries | semicolon | `entries >= 0x4800` | Scan aborted | The entry table is full also for an empty entry. "Zuviele Textenums!" (too many text enums) is shown. | `err = 3` | `MessageBoxA` `m_FreeTracked` | `0x0042cc9b` |
| 9 | Between entries | semicolon |  | Between entries | A ';' without a text in front of it still adds an entry under the current label and counts it. Its text stays empty. | `entries++` |  | `0x0042cbf1` |
| 10 | Text read, ';' expected | underscore |  | Scan aborted | A new label starts although the previous text has no ';'. The box says "Syntax error in file %s in line %i: missing ';'". | `err = 1` | `sprintf` `MessageBoxA` `m_FreeTracked` | `0x0042d160` |
| 11 | Between entries | underscore | `labels_full` | Scan aborted | Too many labels: "Zuviele Label! Zeile:%i" is shown and the compile ends. | `err = 5` | `sprintf` `MessageBoxA` `m_FreeTracked` | `0x0042d1d7` |
| 12 | Between entries | underscore |  | Between entries | A label name is read and becomes the id of the following text. |  |  | `0x0042c615` |
| 13 | Between entries | paren | `!bad_syntax` | Between entries | A parenthesised list gives several variants of one text, parsed by a helper. |  | `txt_ParseTextVariants` | `0x0042c53c` |
| 14 | Between entries | paren |  | Between entries | txt_ParseTextVariants rejects the list: "Syntax error in file %s in line %i" is shown, the rest of the line is skipped and scanning goes on with the next line. | `err = 2` | `sprintf` `MessageBoxA` | `0x0042c55b` |
| 15 | Between entries | brace |  | Between entries | A braced list gives texts from which one is picked at random, parsed by a helper. |  | `txt_ParseRandomText` | `0x0042c582` |
| 16 | Between entries | open-comment | `closes_on_line` | Between entries | A comment that opens and closes on one line: the depth goes up and straight down again. The rest of the line, also text after the "*/", is skipped. |  |  | `0x0042c5be` |
| 17 | Between entries | open-comment |  | Inside a block comment | A block comment opens and continues on later lines. | `depth++` |  | `0x0042c5a3` |
| 18 | Text read, ';' expected | close-comment |  | Inside a block comment | A stray "*/" between a text and its ';' sets the depth to -1 as well. The pending flag is kept while lines are skipped. | `depth = -1` | `sprintf` | `0x0042c5e1` |
| 19 | Text read, ';' expected | open-comment | `closes_on_line` | Text read, ';' expected | A one line comment between a text and its ';' is skipped. |  |  | `0x0042c5be` |
| 20 | Text read, ';' expected | open-comment |  | Inside a block comment | A block comment opens between a text and its ';'. The pending flag is kept while lines are skipped. | `depth++` |  | `0x0042c5a3` |
| 21 | Between entries | close-comment |  | Inside a block comment | A "*/" without an open comment makes the depth -1. "txt_TextOpen(): nested comments found. in file %s in line %i" is only formatted, no box is shown. The rest of the line is scanned, then every following line is skipped until one closes a comment. | `depth = -1` | `sprintf` | `0x0042c5e1` |
| 22 | Inside a block comment | line | `closes_on_line && pending` | Text read, ';' expected | The line ends the comment and the scanner still waits for the ';' of the text before it. | `depth = 0` |  | `0x0042c4c2` |
| 23 | Inside a block comment | line | `closes_on_line` | Between entries | A line without quotes that holds "*/" ends the comment. The line itself is skipped. | `depth = 0` |  | `0x0042c4c2` |
| 24 | Inside a block comment | line |  | Inside a block comment | The line belongs to the comment and is skipped. |  |  | `0x0042c493` |
| 25 | Between entries | line |  | Between entries | The next line is scanned from its first character. |  |  | `0x0042c493` |
| 26 | Text read, ';' expected | line |  | Text read, ';' expected | The ';' may follow on a later line. |  |  | `0x0042c493` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `line` | New line | fgets delivered the next line of the text file. |
| `quote` | Character '"' | A quoted text starts. |
| `semicolon` | Character ';' | End of a text entry. |
| `underscore` | Character '_' | A label name starts. |
| `open-comment` | Characters "/*" | A block comment starts. |
| `close-comment` | Characters "*/" | A block comment ends. |
| `paren` | Character '(' | A list of text variants starts. |
| `brace` | Character '{' | A random text list starts. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `closes_on_line` | input | bool | 0 |  | For an opening comment: the same line also holds the closing "*/". For a new line inside a comment: the line holds "*/" and no quote. |
| `bad_syntax` | input | bool | 0 |  | The quoted text has no closing quote on its line or is longer than 0xff bytes, or txt_ParseTextVariants rejects the variant list. The scanner shows a box and carries on. |
| `text_overflow` | input | bool | 0 |  | The quoted piece would make the text of the current entry longer than 0xfff bytes (checks at 0x0042ca0b, 0x0042ca4a and 0x0042cb1c). |
| `labels_full` | input | bool | 0 |  | The label count passes 0x4800 when this label is stored (compare at 0x0042c7e2). |
| `depth` | internal | int | 0 |  | Comment depth, the local at [esp+0x20]. A stray "*/" makes it -1, which the line start test treats like an open comment. |
| `pending` | internal | bool | 0 |  | A quoted text was read and its ';' has not been seen, the local at [esp+0x44]. |
| `entries` | internal | int | 0 |  | Finished text entries. |
| `err` | output | int | 0 | 0 = no error, 1 = missing ';', 2 = syntax error, scan continues, 3 = too many text entries, 4 = entry text longer than 0xfff bytes, 5 = too many labels | Last error reported. 1, 3, 4 and 5 end the scan; 2 is shown in a box and the scan continues. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `txt_OpenText` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0042bf20` | [`txt_OpenText.c`](../../../../src/Develop/Units/vfs/txt_OpenText.c) |

## Notes

- Character jump table at 0x0042d558 with index bytes at 0x0042d57c (character minus 9): tab 0x0042c530, '"' 0x0042c81d, '(' 0x0042c53c, '*' 0x0042c5da, '/' 0x0042c597, ';' 0x0042cbf1, '_' 0x0042c615, '{' 0x0042c582, all others 0x0042ccc8.
- Verified in the native code: the jump table targets, the depth increments and decrements, the line start test at 0x0042c493 to 0x0042c4c2, the pending flag set at 0x0042ca94, cleared at 0x0042ccbc and tested at 0x0042c615, and the entry limit compare at 0x0042cc9b.
- Unverified remainder: the label bookkeeping behind '_' beyond the pending test and the label limit, and the work of txt_ParseTextVariants and txt_ParseRandomText. The entry limit fails when the incremented count is greater than 0x4800 (0x0042cc9b), which the guard entries >= 0x4800 on the old count expresses.
- The C source of this function is SIZE_MISMATCH and was not used for line references.
- A line inside a comment that holds a quote is skipped and does not end the comment, even when it holds "*/" (0x0042c4a0 to 0x0042c4c2).

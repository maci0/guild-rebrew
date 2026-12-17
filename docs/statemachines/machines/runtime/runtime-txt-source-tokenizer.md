# Text source line scanner

Generated from [`data/runtime/runtime-txt-source-tokenizer.json`](../../data/runtime/runtime-txt-source-tokenizer.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Game text compile at start](runtime-txt-compile.md)

Inside txt_OpenText each line of a text source file is scanned character by character through a jump table. The scanner keeps a comment depth and a flag that says a quoted text was started and still needs its closing ';'. Labels start with '_', text variants with '(' and random text lists with '{'.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-txt-source-tokenizer)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 22 |  |

Not yet reviewed by a second reader.

![Text source line scanner](../../svg/runtime/runtime-txt-source-tokenizer.svg)

```mermaid
stateDiagram-v2
    state "Between entries" as s0
    state "Text read, ' ' expected" as s1
    state "Inside a block comment" as s2
    state "Scan aborted" as s3
    [*] --> s0
    s0 --> s1: quote [!bad_syntax]
    s0 --> s3: quote
    s1 --> s1: quote [!bad_syntax]
    s1 --> s3: quote
    s1 --> s3: semicolon [entries ≥ 0x4800]
    s1 --> s0: semicolon
    s0 --> s0: semicolon
    s1 --> s3: underscore
    s0 --> s0: underscore
    s0 --> s0: paren [!bad_syntax]
    s0 --> s3: paren
    s0 --> s0: brace
    s0 --> s0: open-comment [closes_on_line]
    s0 --> s2: open-comment
    s1 --> s1: open-comment [closes_on_line]
    s1 --> s2: open-comment
    s0 --> s0: close-comment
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
| Inside a block comment | `depth != 0` | normal | Lines are skipped until one closes the comment. |  |
| Scan aborted |  | final | The compile stops with a message box that names the file and the line. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between entries | quote | `!bad_syntax` | Text read, ';' expected | The text between the quotes is taken as the wording of the current entry. | `pending = 1` |  | `0x0042ca94` |
| 1 | Between entries | quote |  | Scan aborted | The quoted text is malformed: "Syntax error in file %s in line %i", "Line too long ..." or a missing comment mark is reported. | `err = 2` | `sprintf` `MessageBoxA` | `0x0042c857` |
| 2 | Text read, ';' expected | quote | `!bad_syntax` | Text read, ';' expected | A further quoted piece before the ';'. The same handler runs and the flag stays set. How the pieces are joined was not verified. |  |  | `0x0042ca94` |
| 3 | Text read, ';' expected | quote |  | Scan aborted | The further quoted piece is malformed and the compile stops. | `err = 2` | `sprintf` `MessageBoxA` | `0x0042c857` |
| 4 | Text read, ';' expected | semicolon | `entries >= 0x4800` | Scan aborted | The entry table is full. "Zuviele Textenums!" (too many text enums) is shown. | `err = 3` | `MessageBoxA` | `0x0042cc9b` |
| 5 | Text read, ';' expected | semicolon |  | Between entries | The entry is complete and counted. | `pending = 0`<br>`entries++` |  | `0x0042ccbc` |
| 6 | Between entries | semicolon |  | Between entries | A ';' without a text in front of it. The handler runs with the flag already clear; its effect on the entry count in this case was not verified. |  |  | `0x0042cbf1` |
| 7 | Text read, ';' expected | underscore |  | Scan aborted | A new label starts although the previous text has no ';'. The box says "Syntax error in file %s in line %i: missing ';'". | `err = 1` | `sprintf` `MessageBoxA` | `0x0042d160` |
| 8 | Between entries | underscore |  | Between entries | A label name is read and becomes the id of the following text. Too many labels end the compile with "Zuviele Label! Zeile:%i" (0x0042d1d7). |  |  | `0x0042c615` |
| 9 | Between entries | paren | `!bad_syntax` | Between entries | A parenthesised list gives several variants of one text, parsed by a helper. |  | `txt_ParseTextVariants` | `0x0042c53c` |
| 10 | Between entries | paren |  | Scan aborted | The variant list is malformed: "Syntax error in file %s in line %i". | `err = 2` | `sprintf` `MessageBoxA` | `0x0042c55b` |
| 11 | Between entries | brace |  | Between entries | A braced list gives texts from which one is picked at random, parsed by a helper. |  | `txt_ParseRandomText` | `0x0042c582` |
| 12 | Between entries | open-comment | `closes_on_line` | Between entries | A comment that opens and closes on one line: the depth goes up and straight down again. |  |  | `0x0042c5be` |
| 13 | Between entries | open-comment |  | Inside a block comment | A block comment opens and continues on later lines. | `depth++` |  | `0x0042c5a3` |
| 14 | Text read, ';' expected | open-comment | `closes_on_line` | Text read, ';' expected | A one line comment between a text and its ';' is skipped. |  |  | `0x0042c5be` |
| 15 | Text read, ';' expected | open-comment |  | Inside a block comment | A block comment opens between a text and its ';'. The pending flag is kept while lines are skipped. | `depth++` |  | `0x0042c5a3` |
| 16 | Between entries | close-comment |  | Between entries | A "*/" without an open comment makes the depth negative. The text "txt_TextOpen(): nested comments found. in file %s in line %i" is formatted. What happens to the depth afterwards was not verified; the model resets it. | `depth = 0` | `sprintf` | `0x0042c5e1` |
| 17 | Inside a block comment | line | `closes_on_line && pending` | Text read, ';' expected | The line ends the comment and the scanner still waits for the ';' of the text before it. | `depth = 0` |  | `0x0042c4c2` |
| 18 | Inside a block comment | line | `closes_on_line` | Between entries | A line without quotes that holds "*/" ends the comment. The line itself is skipped. | `depth = 0` |  | `0x0042c4c2` |
| 19 | Inside a block comment | line |  | Inside a block comment | The line belongs to the comment and is skipped. |  |  | `0x0042c493` |
| 20 | Between entries | line |  | Between entries | The next line is scanned from its first character. |  |  | `0x0042c493` |
| 21 | Text read, ';' expected | line |  | Text read, ';' expected | The ';' may follow on a later line. |  |  | `0x0042c493` |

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
| `bad_syntax` | input | bool | 0 |  | The quoted text or the variant list is malformed. |
| `depth` | internal | int | 0 |  | Comment depth, the local at [esp+0x20]. |
| `pending` | internal | bool | 0 |  | A quoted text was read and its ';' has not been seen, the local at [esp+0x44]. |
| `entries` | internal | int | 0 |  | Finished text entries. |
| `err` | output | int | 0 | 0 = no error, 1 = missing ';', 2 = syntax error, 3 = too many text entries | Why the scan stopped. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `txt_OpenText` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0042bf20` | [`txt_OpenText.c`](../../../../src/Develop/Units/vfs/txt_OpenText.c) |

## Notes

- Character jump table at 0x0042d558 with index bytes at 0x0042d57c (character minus 9): tab 0x0042c530, '"' 0x0042c81d, '(' 0x0042c53c, '*' 0x0042c5da, '/' 0x0042c597, ';' 0x0042cbf1, '_' 0x0042c615, '{' 0x0042c582, all others 0x0042ccc8.
- Verified in the native code: the jump table targets, the depth increments and decrements, the line start test at 0x0042c493 to 0x0042c4c2, the pending flag set at 0x0042ca94, cleared at 0x0042ccbc and tested at 0x0042c615, and the entry limit compare at 0x0042cc9b.
- Unverified remainder: the exact boundary of the entry limit compare (the model uses >= 0x4800), the handling of a line inside a comment that contains a quote, the label bookkeeping behind '_', and the checks that lead to "Missing '/*'" (0x0042c985) and "Missing '*/'" (0x0042c9b5).
- The C source of this function is SIZE_MISMATCH and was not used for line references.

# Text markup commands ($ escapes)

Generated from [`data/ui/ui-d2-markup-text-escapes.json`](../../data/ui/ui-d2-markup-text-escapes.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

All longer UI texts go through one layout routine. Plain characters are written as they come. A $ followed by a letter is a command: line breaks, alignment, tab stops, indents, font and color changes, and inline pictures, buttons and edit fields.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-markup-text-escapes)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 16 | 28 |  |

Reviewed: a second reader compared every transition with the code.

![Text markup commands ($ escapes)](../../svg/ui/ui-d2-markup-text-escapes.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No text being laid out" as s0
    state "Plain text" as s1
    state "Which command?" as s2
    state "Line break ($A, $N, $Y)" as s3
    state "Inline picture or button ($i)" as s4
    state "Clear and restart ($C)" as s5
    state "Edit control ($m, $l, $t)" as s6
    state "$M command" as s7
    state "Tab stop ($T)" as s8
    state "Indent ($＞ and $＜)" as s9
    state "Bracket glyph ($[ and $])" as s10
    state "Alignment ($L, $R, $Z, $B)" as s11
    state "Font or color ($F)" as s12
    state "Percent ($%)" as s13
    state "Unknown command" as s14
    state "Text laid out" as s15
    [*] --> s0
    s0 --> s1: begin
    s1 --> s1: char
    s1 --> s2: dollar
    s2 --> s3: [cmd == 65 || cmd == 78 || cmd == 89]
    s3 --> s1
    s2 --> s4: [cmd == 105]
    s4 --> s1
    s2 --> s5: [cmd == 67]
    s5 --> s1
    s2 --> s6: [cmd == 109 || cmd == 108 || cmd == 116]
    s6 --> s1
    s2 --> s7: [cmd == 77]
    s7 --> s1
    s2 --> s8: [cmd == 84]
    s8 --> s1
    s2 --> s9: [cmd == 62 || cmd == 60]
    s9 --> s1
    s2 --> s10: [cmd == 91 || cmd == 93]
    s10 --> s1
    s2 --> s11: [cmd == 76 || cmd == 82 || cmd == 90 || cmd == 66]
    s11 --> s1
    s2 --> s12: [cmd == 70]
    s12 --> s1
    s2 --> s13: [cmd == 37]
    s13 --> s1
    s2 --> s14
    s14 --> s1
    s1 --> s15: end
    s15 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No text being laid out |  | initial | No markup string is being processed. |  |
| Plain text |  | normal | Characters are added to the current line in the current font, color and alignment. Lines wrap at the window width. |  |
| Which command? |  | choice | A $ or % was read (0x0046c700). An optional digit after it is the numeric argument; the next character selects the command through a jump table. |  |
| Line break ($A, $N, $Y) |  | normal | The pending words are drawn and the pen moves to the start of a new line. $A advances n font heights for a digit n of 1 to 8, otherwise one; $N one and a half lines (0x0046c80f), $Y half a line (0x0046c88d). The height of a preceding inline button plus 7 replaces the step once. $A and $N also switch text coloring off, $Y does not. $N and $Y act only directly after a $; after a digit or a % the letter is laid out as text. |  |
| Inline picture or button ($i) |  | normal | A picture or button is placed in the text flow. The second letter picks the variant (ia, in, ic, ii, ib, it). What each variant looks like was not decoded. |  |
| Clear and restart ($C) |  | normal | The text collected so far in the window is thrown away and layout starts again at the top. |  |
| Edit control ($m, $l, $t) |  | normal | An edit control is placed in the text from the window's control slot table: $m an input field (variant $mt), $l an edit line (0x0046cf4c), $t a text input field (0x0046d066). $t is placed only when introduced by % (with or without digit); after $ its slot is skipped. |  |
| $M command |  | normal | Handler at 0x0046cff3: the $M is cut out of the window's source text and a zero width $M word is added to the line, which d2_RenderMarkupLine skips. What the marker is used for was not decoded. |  |
| Tab stop ($T) |  | normal | The pen jumps to a column position, so values line up in tables. |  |
| Indent ($> and $<) |  | normal | The left margin ($>) or the right margin ($<, 0x0046d2a2) of the following lines is set. |  |
| Bracket glyph ($[ and $]) |  | normal | A special bracket symbol is inserted: the opening one for $[ and the closing one for $] (0x0046d379). |  |
| Alignment ($L, $R, $Z, $B) |  | normal | The alignment of the following text changes: left, right, centered or justified. | [Text markup alignment mode](ui-d2-markup-align-mode.md) |
| Font or color ($F) |  | normal | $nF selects the font default font + n (the digit stands between $ and F). $nFF selects text color n from a nine entry palette, and color 9 switches coloring off again. |  |
| Percent ($%) |  | normal | Normally a % inside a word that is not doubled ends the word there; $% sets skip_percent_delimiter, which turns that off for the next word. The handler does not consume the %, so that % then starts another command with the character after it (0x0046d50a jumps back to the command test). |  |
| Unknown command |  | normal | The letter is not a known command. "Unknown textparameter: %%%c" is formatted into a local buffer that is never shown or reported, and the letter is not consumed, so it is laid out as plain text. |  |
| Text laid out |  | final | The whole string was processed. The window holds the resulting lines and controls. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No text being laid out | begin |  | Plain text | A form or dialog writes a text into the current window. |  |  | `0x0046c5a0` |
| 1 | Plain text | char |  | Plain text | An ordinary word is measured and added to the line; it wraps at the window width. |  |  | `0x0046d53e` |
| 2 | Plain text | dollar |  | Which command? | A $ starts a layout command. The following letter is looked up. |  |  | `0x0046c785` |
| 3 | Which command? | automatic | `cmd == 65 \|\| cmd == 78 \|\| cmd == 89` | Line break ($A, $N, $Y) | The command letter selects this handler. Line break ($A, $N, $Y). |  | `d2_RenderMarkupLine` | `0x0046c785` |
| 4 | Line break ($A, $N, $Y) | automatic |  | Plain text | The command is done and the following characters are plain text again. |  |  | `0x0046c785` |
| 5 | Which command? | automatic | `cmd == 105` | Inline picture or button ($i) | The command letter selects this handler. Inline picture or button ($i). |  | `d2_FindResourceByName` `d2_AddWindowTextButton` `d2_SetControlText` `d2_AddElementToWindow` | `0x0046c8e5` |
| 6 | Inline picture or button ($i) | automatic |  | Plain text | The command is done and the following characters are plain text again. |  |  | `0x0046c8e5` |
| 7 | Which command? | automatic | `cmd == 67` | Clear and restart ($C) | The command letter selects this handler. Clear and restart ($C). |  |  | `0x0046cd56` |
| 8 | Clear and restart ($C) | automatic |  | Plain text | The command is done and the following characters are plain text again. |  |  | `0x0046cd56` |
| 9 | Which command? | automatic | `cmd == 109 \|\| cmd == 108 \|\| cmd == 116` | Edit control ($m, $l, $t) | The command letter selects this handler. Edit control ($m, $l, $t). |  | `d2_AddWindowInputIcon` `d2_SetFieldTextId` `d2_PositionControl` `d2_AddWindowText` `d2_SetEditControlText` `d2_MeasureTextWidth` | `0x0046cd99` |
| 10 | Edit control ($m, $l, $t) | automatic |  | Plain text | The command is done and the following characters are plain text again. |  |  | `0x0046cd99` |
| 11 | Which command? | automatic | `cmd == 77` | $M command | The command letter selects this handler. $M command. |  |  | `0x0046cff3` |
| 12 | $M command | automatic |  | Plain text | The command is done and the following characters are plain text again. |  |  | `0x0046cff3` |
| 13 | Which command? | automatic | `cmd == 84` | Tab stop ($T) | The command letter selects this handler. Tab stop ($T). |  | `d2_MeasureTextWidth` `d2_RenderMarkupLine` | `0x0046d17b` |
| 14 | Tab stop ($T) | automatic |  | Plain text | The command is done and the following characters are plain text again. |  |  | `0x0046d17b` |
| 15 | Which command? | automatic | `cmd == 62 \|\| cmd == 60` | Indent ($> and $<) | The command letter selects this handler. Indent ($> and $<). |  | `d2_RenderMarkupLine` `d2_MeasureTextWidth` | `0x0046d240` |
| 16 | Indent ($> and $<) | automatic |  | Plain text | The command is done and the following characters are plain text again. |  |  | `0x0046d240` |
| 17 | Which command? | automatic | `cmd == 91 \|\| cmd == 93` | Bracket glyph ($[ and $]) | The command letter selects this handler. Bracket glyph ($[ and $]). |  |  | `0x0046d308` |
| 18 | Bracket glyph ($[ and $]) | automatic |  | Plain text | The command is done and the following characters are plain text again. |  |  | `0x0046d308` |
| 19 | Which command? | automatic | `cmd == 76 \|\| cmd == 82 \|\| cmd == 90 \|\| cmd == 66` | Alignment ($L, $R, $Z, $B) | The command letter selects this handler. Alignment ($L, $R, $Z, $B). |  |  | `0x0046d3a8` |
| 20 | Alignment ($L, $R, $Z, $B) | automatic |  | Plain text | The command is done and the following characters are plain text again. |  |  | `0x0046d3a8` |
| 21 | Which command? | automatic | `cmd == 70` | Font or color ($F) | The command letter selects this handler. Font or color ($F). |  | `d2_SelectFont` | `0x0046d429` |
| 22 | Font or color ($F) | automatic |  | Plain text | The command is done and the following characters are plain text again. |  |  | `0x0046d429` |
| 23 | Which command? | automatic | `cmd == 37` | Percent ($%) | The command letter selects this handler. Percent ($%). |  |  | `0x0046d50a` |
| 24 | Percent ($%) | automatic |  | Plain text | The command is done and the following characters are plain text again. |  |  | `0x0046d50a` |
| 25 | Which command? | automatic |  | Unknown command | No other command matches. Unknown command. |  | `sprintf` | `0x0046d516` |
| 26 | Unknown command | automatic |  | Plain text | The command is done and the following characters are plain text again. |  |  | `0x0046d516` |
| 27 | Plain text | end |  | Text laid out | The end of the string is reached. |  |  | `0x0046c6d8` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `begin` | d2_RenderMarkupText(text) | Text is appended to the current window, usually through io_AppendText. |
| `char` | Ordinary character | Any character other than $. |
| `dollar` | $ or % character | Start of a command: a $ or a % (0x0046c700). |
| `end` | End of string | The terminating zero byte. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cmd` | input | int | 65 | 37 = %, 60 = <, 62 = >, 65 = A, 66 = B, 67 = C, 70 = F, 76 = L, 77 = M, 78 = N, 82 = R, 84 = T, 89 = Y, 90 = Z, 91 = [, 93 = ], 105 = i, 108 = l, 109 = m, 116 = t | Character code of the command letter that follows the $. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RenderMarkupText` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0046c5a0` | [`d2_RenderMarkupText.c`](../../../../src/Develop/Units/d2.v1/d2_RenderMarkupText.c) |

## Sub-machines

- [Text line drawing tokens](ui-d2-markup-line-tokens.md): Draws one already laid out text line, stored by the layout pass as a list of word records (0x10119e0, 0x10c bytes each, count at 0x772530). Most markup commands were consumed by the layout pass. A few remain as words starting with $ and are handled while drawing: tab positions, highlight, a hidden marker and the two bracket symbols. Any other word, including other $ words, is drawn as text.
- [Text markup alignment mode](ui-d2-markup-align-mode.md): The alignment that the markup renderer applies to the following text. It starts left aligned and is switched by the commands $L, $R, $B and $Z. The value is kept as flag bits 0, 0x40, 0x80 and 0x100.

## Notes

- Read from GOLDTL native code (status SIZE_MISMATCH). The command switch uses the byte table at 0x0046dd04 and the jump table at 0x0046dcb0 with base character 0x25. All case targets were decoded from the tables. The handlers of A, N, Y, M, %, the default and the command test were read and agree with the C body; the $i variants are described only as far as marked.
- Handler addresses: A 0x0046c785, N 0x0046c80f, Y 0x0046c88d, i 0x0046c8e5, C 0x0046cd56, m 0x0046cd99, l 0x0046cf4c, M 0x0046cff3, t 0x0046d066, T 0x0046d17b, > 0x0046d240, < 0x0046d2a2, [ 0x0046d308, ] 0x0046d379, Z 0x0046d3a8, R 0x0046d3bb, B 0x0046d3fa, L 0x0046d40d, F 0x0046d429, % 0x0046d50a, default 0x0046d516.
- The plain text path was read natively and matches d2_RenderMarkupText.c:1029-1142: command test at 0x0046c700 ('%' or '$' starts a command; an optional digit after it becomes the numeric argument, 0x0046c736..0x0046c760), end of string at 0x0046c6d8 and 0x0046d546, plain text from 0x0046d53e: runs of spaces are skipped (0x0046d54c..0x0046d55c), the word ends at the next space, at a single '%' unless the $% flag [ebp-0x60] is set (0x0046d587..0x0046d5a0), or at the next '$' (0x0046d5a2..0x0046d5bc); it is measured with d2_MeasureTextWidth (0x0046d613). When it overflows the line, a window with flag 0x2000 is resized with d2_ResizeWindow (0x0046d632..0x0046d676), otherwise the word is split after a '~' or '-' and the line is drawn and advanced (from 0x0046d6de).

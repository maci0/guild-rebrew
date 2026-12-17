# Text line drawing tokens

Generated from [`data/ui/ui-d2-markup-line-tokens.json`](../../data/ui/ui-d2-markup-line-tokens.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Text markup commands ($ escapes)](ui-d2-markup-text-escapes.md)

Draws one already laid out text line, stored by the layout pass as a list of word records (0x10119e0, 0x10c bytes each, count at 0x772530). Most markup commands were consumed by the layout pass. A few remain as words starting with $ and are handled while drawing: tab positions, highlight, a hidden marker and the two bracket symbols. Any other word, including other $ words, is drawn as text.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-markup-line-tokens)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 10 | 17 |  |

Reviewed: a second reader compared every transition with the code.

![Text line drawing tokens](../../svg/ui/ui-d2-markup-line-tokens.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No line being drawn" as s0
    state "Drawing glyphs" as s1
    state "Which token?" as s2
    state "Tab token ($T)" as s3
    state "Highlight token ($H)" as s4
    state "Skipped token ($M)" as s5
    state "Opening bracket ($[)" as s6
    state "Closing bracket ($])" as s7
    state "Other token" as s8
    state "Line drawn" as s9
    [*] --> s0
    s0 --> s9: begin [suppress]
    s0 --> s1: begin
    s1 --> s1: char
    s1 --> s2: dollar
    s2 --> s3: [tok == 84]
    s3 --> s1
    s2 --> s4: [tok == 72]
    s4 --> s1
    s2 --> s5: [tok == 77]
    s5 --> s1
    s2 --> s6: [tok == 91]
    s6 --> s1
    s2 --> s7: [tok == 93]
    s7 --> s1
    s2 --> s8
    s8 --> s1
    s1 --> s9: end
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No line being drawn |  | initial | The line renderer is not running. |  |
| Drawing glyphs |  | normal | The words of one laid out line are drawn left to right, glyph by glyph. A word is pushed right past image controls of the window that overlap the line, a word with color mask 0x40 is drawn colored (font 0x55 switched to 0x53 and 0x56 to 0x54 for it), '~' characters are not drawn and suppress the word gap, and a word stops when the pen passes the right limit. Window flag 0x80 spreads the spare width over the gaps, 0x40 aligns right and 0x100 centers. |  |
| Which token? |  | choice | A $ token left in the line by the layout pass was reached. Its letter selects the case. |  |
| Tab token ($T) |  | normal | The pen jumps to the x position that the layout pass stored for this tab stop. |  |
| Highlight token ($H) |  | normal | The next drawn word is drawn with d2_DrawHighlightSprite; the $H word itself is skipped like $M. |  |
| Skipped token ($M) |  | normal | The word takes no space, adds no word gap and draws nothing. What it marks was not decoded. |  |
| Opening bracket ($[) |  | normal | Glyph 0 of the bracket font for the current font (resource 0x67d3b4 + 2 * (current font - default font)) is drawn and followed by the normal word gap. |  |
| Closing bracket ($]) |  | normal | Glyph 1 of the same bracket font is drawn and followed by the normal word gap. |  |
| Other token |  | normal | Any other letter after $ has no case: the word, including the $, is drawn as ordinary text (the default target 0x0046b83b is the ordinary word path). |  |
| Line drawn |  | final | The line is on the surface. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No line being drawn | begin | `suppress` | Line drawn | Text output is suppressed, so nothing is drawn; the window flags are restored and the word count is left as it is. |  |  | `0x0046b5f0` |
| 1 | No line being drawn | begin |  | Drawing glyphs | A window is redrawn and one of its text lines is drawn. |  |  | `0x0046b5f0` |
| 2 | Drawing glyphs | char |  | Drawing glyphs | An ordinary word is drawn glyph by glyph and the pen advances by each glyph's advance plus the font spacing, then by the word gap. |  | `d2_GetBankEntry` `d2_SetTextColor` `d2_SelectFont` `d2_DrawSpriteFromSet` `d2_DrawBankSpriteColored` `d2_DrawHighlightSprite` | `0x0046ba51` |
| 3 | Drawing glyphs | dollar |  | Which token? | The next word starts with $; its second letter selects the case. |  |  | `0x0046b5f0` |
| 4 | Which token? | automatic | `tok == 84` | Tab token ($T) | The token letter selects this case. Tab token ($T). |  |  | `0x0046b7d0` |
| 5 | Tab token ($T) | automatic |  | Drawing glyphs | The token is handled and drawing continues with the next character. |  |  | `0x0046b7d0` |
| 6 | Which token? | automatic | `tok == 72` | Highlight token ($H) | The token letter selects this case. Highlight token ($H). |  |  | `0x0046b7dd` |
| 7 | Highlight token ($H) | automatic |  | Drawing glyphs | The token is handled and drawing continues with the next character. |  |  | `0x0046b7dd` |
| 8 | Which token? | automatic | `tok == 77` | Skipped token ($M) | The token letter selects this case. Skipped token ($M). |  |  | `0x0046b7e5` |
| 9 | Skipped token ($M) | automatic |  | Drawing glyphs | The token is handled and drawing continues with the next character. |  |  | `0x0046b7e5` |
| 10 | Which token? | automatic | `tok == 91` | Opening bracket ($[) | The token letter selects this case. Opening bracket ($[). |  | `d2_GetResourceData` `d2_GetBankEntry` `d2_DrawSpriteFromSet` | `0x0046b7ec` |
| 11 | Opening bracket ($[) | automatic |  | Drawing glyphs | The token is handled and drawing continues with the next character. |  |  | `0x0046b7ec` |
| 12 | Which token? | automatic | `tok == 93` | Closing bracket ($]) | The token letter selects this case. Closing bracket ($]). |  | `d2_GetResourceData` `d2_GetBankEntry` `d2_DrawSpriteFromSet` | `0x0046b811` |
| 13 | Closing bracket ($]) | automatic |  | Drawing glyphs | The token is handled and drawing continues with the next character. |  |  | `0x0046b811` |
| 14 | Which token? | automatic |  | Other token | No case matches, so the word is drawn as ordinary text. |  |  | `0x0046b83b` |
| 15 | Other token | automatic |  | Drawing glyphs | The token is handled and drawing continues with the next character. |  |  | `0x0046b83b` |
| 16 | Drawing glyphs | end |  | Line drawn | All words are drawn; the word count 0x772530 is reset to 0 and the window flags are restored. |  |  | `0x0046b5f0` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `begin` | d2_RenderMarkupLine(line) | The renderer draws one text line. |
| `char` | Ordinary word | The next word record does not start with $, or starts with $ followed by a letter other than H, M, T, [ or ]. |
| `dollar` | $ word | The next word record starts with $ (0x0046b7a2). |
| `end` | End of line | All word records of the line were handled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tok` | input | int | 84 | 72 = H, 77 = M, 84 = T, 91 = [, 93 = ] | Character code of the token letter that follows the $. |
| `suppress` | input | bool | 0 |  | d2_SuppressTextOutput is 1: text is laid out but not drawn. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RenderMarkupLine` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0046b5f0` | [`d2_RenderMarkupLine.c`](../../../../src/Develop/Units/d2.v1/d2_RenderMarkupLine.c) |

## Notes

- Read from GOLDTL native code (status SIZE_MISMATCH). The token switch uses the byte table at 0x0046bba4 and the jump table at 0x0046bb8c with base character 0x48. The case targets were decoded from the tables. The word loop 0x0046b784..0x0046bb6a, the bracket glyph path 0x0046b94a, the highlight path 0x0046b994 and the plain or colored path 0x0046ba51 were read and agree with the C body; the $T word sets the pen to the x position stored in the record (+0x108).

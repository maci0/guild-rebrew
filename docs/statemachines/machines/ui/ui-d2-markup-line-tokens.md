# Text line drawing tokens

Generated from [`data/ui/ui-d2-markup-line-tokens.json`](../../data/ui/ui-d2-markup-line-tokens.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Text markup commands ($ escapes)](ui-d2-markup-text-escapes.md)

Draws one already laid out text line. Most markup commands were consumed by the layout pass. A few remain in the line as $ tokens and are handled while drawing: tab positions, highlight, and the two bracket symbols.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-markup-line-tokens)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 10 | 16 |  |

Not yet reviewed by a second reader.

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
| Drawing glyphs |  | normal | The characters of one laid out line are drawn left to right in the current font and color. |  |
| Which token? |  | choice | A $ token left in the line by the layout pass was reached. Its letter selects the case. |  |
| Tab token ($T) |  | normal | The pen jumps to the x position that the layout pass stored for this tab stop. |  |
| Highlight token ($H) |  | normal | Highlighting is switched for the following glyphs, then the token is skipped like $M. |  |
| Skipped token ($M) |  | normal | The token takes no space and draws nothing. What it marks was not decoded. |  |
| Opening bracket ($[) |  | normal | Special glyph 0, the opening bracket symbol, is drawn. |  |
| Closing bracket ($]) |  | normal | Special glyph 1, the closing bracket symbol, is drawn. |  |
| Other token |  | normal | Any other letter after $ is handled by the default case. Its effect was not decoded. |  |
| Line drawn |  | final | The line is on the surface. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No line being drawn | begin |  | Drawing glyphs | A window is redrawn and one of its text lines is drawn. |  |  | `0x0046b5f0` |
| 1 | Drawing glyphs | char |  | Drawing glyphs | An ordinary character is drawn and the pen advances by its width. |  |  | `0x0046b5f0` |
| 2 | Drawing glyphs | dollar |  | Which token? | The line contains a $ token that still matters at draw time. |  |  | `0x0046b5f0` |
| 3 | Which token? | automatic | `tok == 84` | Tab token ($T) | The token letter selects this case. Tab token ($T). |  |  | `0x0046b7d0` |
| 4 | Tab token ($T) | automatic |  | Drawing glyphs | The token is handled and drawing continues with the next character. |  |  | `0x0046b7d0` |
| 5 | Which token? | automatic | `tok == 72` | Highlight token ($H) | The token letter selects this case. Highlight token ($H). |  |  | `0x0046b7dd` |
| 6 | Highlight token ($H) | automatic |  | Drawing glyphs | The token is handled and drawing continues with the next character. |  |  | `0x0046b7dd` |
| 7 | Which token? | automatic | `tok == 77` | Skipped token ($M) | The token letter selects this case. Skipped token ($M). |  |  | `0x0046b7e5` |
| 8 | Skipped token ($M) | automatic |  | Drawing glyphs | The token is handled and drawing continues with the next character. |  |  | `0x0046b7e5` |
| 9 | Which token? | automatic | `tok == 91` | Opening bracket ($[) | The token letter selects this case. Opening bracket ($[). |  |  | `0x0046b7ec` |
| 10 | Opening bracket ($[) | automatic |  | Drawing glyphs | The token is handled and drawing continues with the next character. |  |  | `0x0046b7ec` |
| 11 | Which token? | automatic | `tok == 93` | Closing bracket ($]) | The token letter selects this case. Closing bracket ($]). |  |  | `0x0046b811` |
| 12 | Closing bracket ($]) | automatic |  | Drawing glyphs | The token is handled and drawing continues with the next character. |  |  | `0x0046b811` |
| 13 | Which token? | automatic |  | Other token | No other token matches. Other token. |  |  | `0x0046b83b` |
| 14 | Other token | automatic |  | Drawing glyphs | The token is handled and drawing continues with the next character. |  |  | `0x0046b83b` |
| 15 | Drawing glyphs | end |  | Line drawn | The end of the line is reached. |  |  | `0x0046b5f0` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `begin` | d2_RenderMarkupLine(line) | The renderer draws one text line. |
| `char` | Ordinary character | Any character other than $. |
| `dollar` | $ token | A token kept from the layout pass. |
| `end` | End of line | The terminating zero byte. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tok` | input | int | 84 | 72 = H, 77 = M, 84 = T, 91 = [, 93 = ] | Character code of the token letter that follows the $. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RenderMarkupLine` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0046b5f0` | [`d2_RenderMarkupLine.c`](../../../../src/Develop/Units/d2.v1/d2_RenderMarkupLine.c) |

## Notes

- Read from GOLDTL native code (status SIZE_MISMATCH). The token switch uses the byte table at 0x0046bba4 and the jump table at 0x0046bb8c with base character 0x48. The case targets were decoded from the tables. The glyph loop and the default case at 0x0046b83b were only skimmed, and the transitions for the glyph loop cite the function start.

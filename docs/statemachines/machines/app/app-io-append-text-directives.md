# Dialog text directives (io_AppendText)

Generated from [`data/app/app-io-append-text-directives.json`](../../data/app/app-io-append-text-directives.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md)

io_AppendText(text, ...) expands a game text like io_FormatTextBuffer and appends it to the text of the current dialog window (d2 window index at 0x772514), then redraws the window when a parameter directive or X asks for it. It knows the same directives plus four that act on the window: W, X, l or t, and m.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-io-append-text-directives)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 28 | 53 |  |

Reviewed: a second reader compared every transition with the code.

![Dialog text directives (io_AppendText)](../../svg/app/app-io-append-text-directives.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Copy plain text" as s0
    state "Literal percent" as s1
    state "Article case 4" as s2
    state "Clear" as s3
    state "Season of a date" as s4
    state "Article case 6" as s5
    state "Render directive F" as s6
    state "Gebaeude name" as s7
    state "Integer 'I'" as s8
    state "Person name" as s9
    state "Text or noun" as s10
    state "Money amount" as s11
    state "Article case 2" as s12
    state "Window directive W" as s13
    state "Present now" as s14
    state "Value with symbol 0x14" as s15
    state "Article case 3" as s16
    state "Article case 5" as s17
    state "Decimal number" as s18
    state "Integer" as s19
    state "Window parameter" as s20
    state "Render directive m" as s21
    state "Random text" as s22
    state "Article case 1" as s23
    state "Render directive v" as s24
    state "Objekt name" as s25
    state "Unknown letter" as s26
    state "Text finished" as s27
    [*] --> s0
    s0 --> s1: directive [ch == 0x25]
    s1 --> s0: done
    s0 --> s2: directive [ch == 0x42]
    s2 --> s0: done
    s0 --> s3: directive [ch == 0x43]
    s3 --> s0: done
    s0 --> s4: directive [ch == 0x44]
    s4 --> s0: done
    s0 --> s5: directive [ch == 0x45]
    s5 --> s0: done
    s0 --> s6: directive [ch == 0x46]
    s6 --> s0: done
    s0 --> s7: directive [ch == 0x47]
    s7 --> s0: done
    s0 --> s8: directive [ch == 0x49]
    s8 --> s0: done
    s0 --> s9: directive [ch == 0x4e]
    s9 --> s0: done
    s0 --> s10: directive [ch == 0x53 || ch == 0x73]
    s10 --> s0: done
    s0 --> s11: directive [ch == 0x54]
    s11 --> s0: done
    s0 --> s12: directive [ch == 0x55]
    s12 --> s0: done
    s0 --> s13: directive [ch == 0x57]
    s13 --> s0: done
    s0 --> s14: directive [ch == 0x58]
    s14 --> s0: done
    s0 --> s15: directive [ch == 0x61]
    s15 --> s0: done
    s0 --> s16: directive [ch == 0x62]
    s16 --> s0: done
    s0 --> s17: directive [ch == 0x65]
    s17 --> s0: done
    s0 --> s18: directive [ch == 0x66]
    s18 --> s0: done
    s0 --> s19: directive [ch == 0x69]
    s19 --> s0: done
    s0 --> s20: directive [ch == 0x6c || ch == 0x74]
    s20 --> s0: done
    s0 --> s21: directive [ch == 0x6d]
    s21 --> s0: done
    s0 --> s22: directive [ch == 0x72]
    s22 --> s0: done
    s0 --> s23: directive [ch == 0x75]
    s23 --> s0: done
    s0 --> s24: directive [ch == 0x76]
    s24 --> s0: done
    s0 --> s25: directive [ch == 0x77]
    s25 --> s0: done
    s0 --> s26: directive
    s26 --> s0: done
    s0 --> s27: end-of-text
    s27 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Copy plain text |  | initial | Ordinary characters are kept as they are until a directive marker (percent, dollar or opening brace) is found. |  |
| Literal percent | `'%'` | normal | A doubled percent sign. It is replaced by control character 0x16 so the later printf-style passes do not treat it as a directive. |  |
| Article case 4 | `'B'` | normal | Asks for an article of table B with a capital first letter before the next noun. Only honoured when written with a percent sign. |  |
| Clear | `'C'` | normal | Clear command: the first 0x80 bytes of the output buffer are zeroed. |  |
| Season of a date | `'D'` | normal | Inserts the name of the season that belongs to a game time argument. |  |
| Article case 6 | `'E'` | normal | Asks for an article of table E with a capital first letter before the next noun. |  |
| Render directive F | `'F'` | normal | Left in the text for the text renderer. Its meaning is decided there, not here. |  |
| Gebaeude name | `'G'` | normal | Inserts the type name of a Gebaeude (building) argument, followed by the building's own name if it has one, with the pending article in front. |  |
| Integer 'I' | `'I'` | normal | Inserts an integer argument without thousands dots, zero padded to the width given by a digit before I. |  |
| Person name | `'N'` | normal | Inserts the title and name of a character argument through gm_FormatEntityTitleAndName. It needs a digit before N (grammatical variant) and one after it (name layout). |  |
| Text or noun | `'S'/'s'` | normal | Inserts a text argument (text number or string). For a noun with variants the digit picks the grammatical form, s uses the short variant list unless a number that is 0 or above 1 was printed before, and a pending article is put in front. Written with a dollar sign ($S or $s) the directive is replaced by ten spaces instead. |  |
| Money amount | `'T'` | normal | Inserts an amount of money in the currency format of the active town (d2_FormatCurrencyString). Only honoured directly after a percent sign. |  |
| Article case 2 | `'U'` | normal | Asks for an article of table U with a capital first letter before the next noun. |  |
| Window directive W | `'W'` | normal | The text collected so far is written to the dialog window and d2_SetForm is called with the digit after W. What the player sees depends on the window code; unknown here. |  |
| Present now | `'X'` | normal | Marks the text so the window is drawn and shown at once after this call instead of with the next frame. |  |
| Value with symbol 0x14 | `'a'` | normal | Inserts an integer followed by control character 0x14, or the character alone. The glyph behind 0x14 is defined by the font, not by this code. |  |
| Article case 3 | `'b'` | normal | Asks for an article of table B before the next noun. Only honoured when written with a percent sign. |  |
| Article case 5 | `'e'` | normal | Asks for an article of table E before the next noun. |  |
| Decimal number | `'f'` | normal | Inserts a floating point argument; the digit after f gives the number of decimals. |  |
| Integer | `'i'` | normal | Inserts an integer argument with a dot after every three digits; with a digit before i the number is zero padded to that width first. A value of 0 or above 1 switches following s nouns to the plural. The two-letter codes ii, ic and ib store their argument in the window's parameter list, ia, in and it store -1, 2 or 5 there depending on whether the window type is 0x53 or 0x55; more than 0x40 parameters before a redraw report 'io_Text(): too many icons before redraw!'. |  |
| Window parameter | `'l'/'t'` | normal | Stores one argument in the parameter list of the dialog window. What the renderer does with l and t parameters is not established here. |  |
| Render directive m | `'m'` | normal | mt stores its two arguments in the window's parameter list, mb and any other letter after m store -1 there; the letters stay in the text for the renderer. |  |
| Random text | `'r'` | normal | Replaces the directive by one of several alternative texts chosen at random, so the same event does not always read the same. |  |
| Article case 1 | `'u'` | normal | Asks for an article of table U before the next noun. |  |
| Render directive v | `'v'` | normal | A vv pair uses up one argument without printing anything here; the renderer handles it. |  |
| Objekt name | `'w'` | normal | Inserts the name of the Objekt (item) type of an entity argument. |  |
| Unknown letter |  | normal | A marker followed by a letter that is no directive, such as the dollar codes the text renderer handles later. The text is left unchanged. |  |
| Text finished |  | final | The end of the text was reached and the result is handed to the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Copy plain text | directive | `ch == 0x25` | Literal percent | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051ac98` |
| 1 | Literal percent | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051ac98` |
| 2 | Copy plain text | directive | `ch == 0x42` | Article case 4 | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051a464` |
| 3 | Article case 4 | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051a464` |
| 4 | Copy plain text | directive | `ch == 0x43` | Clear | The letter after the marker and optional digit selects this handler through the jump table. |  | `d2_ClearWindowChildren` | `0x005192fd` |
| 5 | Clear | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x005192fd` |
| 6 | Copy plain text | directive | `ch == 0x44` | Season of a date | The letter after the marker and optional digit selects this handler through the jump table. |  | `gm_PackGameTime` `gm_GetSeasonFromDate` | `0x0051a86d` |
| 7 | Season of a date | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051a86d` |
| 8 | Copy plain text | directive | `ch == 0x45` | Article case 6 | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051a4ce` |
| 9 | Article case 6 | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051a4ce` |
| 10 | Copy plain text | directive | `ch == 0x46` | Render directive F | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051939d` |
| 11 | Render directive F | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051939d` |
| 12 | Copy plain text | directive | `ch == 0x47` | Gebaeude name | The letter after the marker and optional digit selects this handler through the jump table. |  | `io_SelectDelimitedString` `main_GetLanguage` | `0x0051a930` |
| 13 | Gebaeude name | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051a930` |
| 14 | Copy plain text | directive | `ch == 0x49` | Integer 'I' | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x00519df1` |
| 15 | Integer 'I' | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x00519df1` |
| 16 | Copy plain text | directive | `ch == 0x4e` | Person name | The letter after the marker and optional digit selects this handler through the jump table. |  | `gm_FormatEntityTitleAndName` | `0x0051a54a` |
| 17 | Person name | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051a54a` |
| 18 | Copy plain text | directive | `ch == 0x53 \|\| ch == 0x73` | Text or noun | The letter after the marker and optional digit selects this handler through the jump table. |  | `io_SelectDelimitedString` `io_CopyTrailingDigits` `main_GetLanguage` | `0x00519335` |
| 19 | Text or noun | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x00519335` |
| 20 | Copy plain text | directive | `ch == 0x54` | Money amount | The letter after the marker and optional digit selects this handler through the jump table. |  | `d2_FormatCurrencyString` | `0x0051985e` |
| 21 | Money amount | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051985e` |
| 22 | Copy plain text | directive | `ch == 0x55` | Article case 2 | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051a3fa` |
| 23 | Article case 2 | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051a3fa` |
| 24 | Copy plain text | directive | `ch == 0x57` | Window directive W | The letter after the marker and optional digit selects this handler through the jump table. |  | `d2_SetForm` | `0x0051a27d` |
| 25 | Window directive W | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051a27d` |
| 26 | Copy plain text | directive | `ch == 0x58` | Present now | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051a264` |
| 27 | Present now | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051a264` |
| 28 | Copy plain text | directive | `ch == 0x61` | Value with symbol 0x14 | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051a5fe` |
| 29 | Value with symbol 0x14 | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051a5fe` |
| 30 | Copy plain text | directive | `ch == 0x62` | Article case 3 | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051a404` |
| 31 | Article case 3 | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051a404` |
| 32 | Copy plain text | directive | `ch == 0x65` | Article case 5 | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051a4c4` |
| 33 | Article case 5 | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051a4c4` |
| 34 | Copy plain text | directive | `ch == 0x66` | Decimal number | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x00519eca` |
| 35 | Decimal number | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x00519eca` |
| 36 | Copy plain text | directive | `ch == 0x69` | Integer | The letter after the marker and optional digit selects this handler through the jump table. |  | `ReportClientMessage` | `0x005199cb` |
| 37 | Integer | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x005199cb` |
| 38 | Copy plain text | directive | `ch == 0x6c \|\| ch == 0x74` | Window parameter | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x00519828` |
| 39 | Window parameter | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x00519828` |
| 40 | Copy plain text | directive | `ch == 0x6d` | Render directive m | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051a1bb` |
| 41 | Render directive m | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051a1bb` |
| 42 | Copy plain text | directive | `ch == 0x72` | Random text | The letter after the marker and optional digit selects this handler through the jump table. |  | `ReportClientMessage` `gm_RandomMod` | `0x0051a705` |
| 43 | Random text | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051a705` |
| 44 | Copy plain text | directive | `ch == 0x75` | Article case 1 | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051a3a6` |
| 45 | Article case 1 | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051a3a6` |
| 46 | Copy plain text | directive | `ch == 0x76` | Render directive v | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051a1a1` |
| 47 | Render directive v | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051a1a1` |
| 48 | Copy plain text | directive | `ch == 0x77` | Objekt name | The letter after the marker and optional digit selects this handler through the jump table. |  | `io_SelectDelimitedString` | `0x0051990c` |
| 49 | Objekt name | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051990c` |
| 50 | Copy plain text | directive |  | Unknown letter | No handler exists for this letter. |  |  | `0x00519299` |
| 51 | Unknown letter | done |  | Copy plain text | Scanning goes on with the next character. |  |  | `0x00519299` |
| 52 | Copy plain text | end-of-text |  | Text finished | The whole text has been expanded; no characters are left. |  | `d2_DrawWindow` `d2_RenderFormToTextures` `d2_RenderAndPresentFrame` | `0x0051acd1` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `directive` | Marker found | The scan reached a percent, dollar or brace marker followed by a directive letter. |
| `done` | Handler done | The handler for the directive letter has finished its replacement. |
| `end-of-text` | End of text | The scan position passed the last character of the text. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ch` | input | int | 83 | 37 = '%', 66 = 'B', 67 = 'C', 68 = 'D', 69 = 'E', 70 = 'F', 71 = 'G', 73 = 'I', 78 = 'N', 83 = 'S', 84 = 'T', 85 = 'U', 87 = 'W', 88 = 'X', 97 = 'a', 98 = 'b', 101 = 'e', 102 = 'f', 105 = 'i', 108 = 'l', 109 = 'm', 114 = 'r', 115 = 's', 116 = 't', 117 = 'u', 118 = 'v', 119 = 'w' | Directive letter after the marker and an optional digit 0 to 9. |
| `digit` | input | int | -1 | -1..9 | Digit between marker and letter, -1 when absent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `io_AppendText` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00519190` | [`io_AppendText.c`](../../../../src/Develop/DieGildeAddOn/game/io_AppendText.c) |

## Findings

Native code differs from the recovered C source here.

- io_AppendText.c:974 handles %% with memcpy(text + i + 4, text + i + 1, ...); native GOLDTL 0x0051acbb..0x0051acc4 moves text + i + 1 to text + i, so the second percent sign is removed.
- io_AppendText.c:707 and 722 move the text after b and B to the marker position + 2 and continue at the marker position; native GOLDTL 0x0051a444..0x0051a45c and 0x0051a4a4..0x0051a4bc move it to the marker position itself and continue at the marker position - 1.

## Notes

- The directive set and the handler addresses were decoded from the native jump table (index bytes at 0x51aea4, targets at 0x51ae3c, letters 0x25 to 0x77). The meaning of each handler is taken from the C source, which is SIZE_MISMATCH. For every jump target the named calls of the native handler were compared in order with the C case and agree: C d2_ClearWindowChildren; S and s io_SelectDelimitedString, io_CopyTrailingDigits and main_GetLanguage; T d2_FormatCurrencyString; w io_SelectDelimitedString; i itoa, sprintf and ReportClientMessage; I and a two sprintf each; f itoa and sprintf; W strncat and d2_SetForm; N gm_FormatEntityTitleAndName; r ReportClientMessage and gm_RandomMod; D gm_PackGameTime, gm_GetSeasonFromDate and sprintf; G io_SelectDelimitedString, sprintf and main_GetLanguage. Constants and branches inside a handler were not compared.
- Returns -1 when no text engine is loaded (0x1052de0), when the window has no text buffer, or when the text entry is missing or too long.
- The C handler for C also clears the window's parameter list and child controls.
- After the loop the expanded text is appended to the window text and the window is marked for redraw (value 2 at +0x10161b8). Only when a parameter directive (l, t, m or an i icon code) was seen is the window drawn: d2_RenderAndPresentFrame with an X directive, else d2_RenderFormToTextures when the form's +0x198 is set, else d2_DrawWindow. Without such a directive only X causes a redraw (d2_RenderAndPresentFrame). Checked in native code at 0x0051ad5d to 0x0051ae33.
- The article states used by u, U, b, B, e and E follow the same scheme as app-io-format-text-article; io_AppendText keeps its own local copy of that state.
- GoldDETL 0x503c00 has the same size (7527 bytes); Gold 0x515990 is 9 bytes longer.

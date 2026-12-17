# Text formatting directives (io_FormatTextBuffer)

Generated from [`data/app/app-io-format-text-directives.json`](../../data/app/app-io-format-text-directives.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md)

io_FormatTextBuffer(output, text, ...) expands a game text into a buffer. The text is a text number below 0x4800 or a string. Markers %, $ and { followed by an optional digit and a letter are directives that insert arguments: numbers, money, names of people, buildings and items, season names, random variants, and German articles that agree with the following noun.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-io-format-text-directives)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 24 | 45 |  |

Reviewed: a second reader compared every transition with the code.

![Text formatting directives (io_FormatTextBuffer)](../../svg/app/app-io-format-text-directives.svg)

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
    state "Number with thousands dots" as s8
    state "Person name" as s9
    state "Text or noun" as s10
    state "Money amount" as s11
    state "Article case 2" as s12
    state "Value with symbol 0x14" as s13
    state "Article case 3" as s14
    state "Article case 5" as s15
    state "Decimal number" as s16
    state "Integer" as s17
    state "Random text" as s18
    state "Article case 1" as s19
    state "Render directive v" as s20
    state "Objekt name" as s21
    state "Unknown letter" as s22
    state "Text finished" as s23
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
    s0 --> s13: directive [ch == 0x61]
    s13 --> s0: done
    s0 --> s14: directive [ch == 0x62]
    s14 --> s0: done
    s0 --> s15: directive [ch == 0x65]
    s15 --> s0: done
    s0 --> s16: directive [ch == 0x66]
    s16 --> s0: done
    s0 --> s17: directive [ch == 0x69]
    s17 --> s0: done
    s0 --> s18: directive [ch == 0x72]
    s18 --> s0: done
    s0 --> s19: directive [ch == 0x75]
    s19 --> s0: done
    s0 --> s20: directive [ch == 0x76]
    s20 --> s0: done
    s0 --> s21: directive [ch == 0x77]
    s21 --> s0: done
    s0 --> s22: directive
    s22 --> s0: done
    s0 --> s23: end-of-text
    s23 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Copy plain text |  | initial | Ordinary characters are kept as they are until a directive marker (percent, dollar or opening brace) is found. |  |
| Literal percent | `'%'` | normal | A doubled percent sign. It is replaced by control character 0x16 so the later printf-style passes do not treat it as a directive. |  |
| Article case 4 | `'B'` | normal | Asks for an article of table B with a capital first letter before the next noun. Only honoured when written with a percent sign. | [Pending article for the next noun](app-io-format-text-article.md) |
| Clear | `'C'` | normal | Clear command: the first 0x80 bytes of the output buffer are zeroed. |  |
| Season of a date | `'D'` | normal | Inserts the name of the season that belongs to a game time argument. |  |
| Article case 6 | `'E'` | normal | Asks for an article of table E with a capital first letter before the next noun. | [Pending article for the next noun](app-io-format-text-article.md) |
| Render directive F | `'F'` | normal | Left in the text for the text renderer. Its meaning is decided there, not here. |  |
| Gebaeude name | `'G'` | normal | Inserts the type name of a Gebaeude (building) argument, followed by the building's own name if it has one, with the pending article in front. |  |
| Number with thousands dots | `'I'` | normal | Inserts an integer argument with a dot after every three digits, as money amounts are shown. |  |
| Person name | `'N'` | normal | Inserts the title and name of a character argument through gm_FormatEntityTitleAndName. It needs a digit before N (grammatical variant) and one after it (name layout). |  |
| Text or noun | `'S'/'s'` | normal | Inserts a text argument (text number or string). For a noun with variants the digit picks the grammatical form, s uses the short variant list unless a number that is 0 or above 1 was printed before, and a pending article is put in front. |  |
| Money amount | `'T'` | normal | Inserts an amount of money in the currency format of the active town (d2_FormatCurrencyString). Only honoured directly after a percent sign. |  |
| Article case 2 | `'U'` | normal | Asks for an article of table U with a capital first letter before the next noun. | [Pending article for the next noun](app-io-format-text-article.md) |
| Value with symbol 0x14 | `'a'` | normal | Inserts an integer followed by control character 0x14, or the character alone. The glyph behind 0x14 is defined by the font, not by this code. |  |
| Article case 3 | `'b'` | normal | Asks for an article of table B before the next noun. | [Pending article for the next noun](app-io-format-text-article.md) |
| Article case 5 | `'e'` | normal | Asks for an article of table E before the next noun. | [Pending article for the next noun](app-io-format-text-article.md) |
| Decimal number | `'f'` | normal | Inserts a floating point argument; the digit after f gives the number of decimals. |  |
| Integer | `'i'` | normal | Inserts an integer argument, zero padded to the given width if a digit precedes it. A value of 0 or above 1 switches following s nouns to the plural. The two-letter codes ii, ic, ib, ia and in are render directives and are skipped. |  |
| Random text | `'r'` | normal | Replaces the directive by one of several alternative texts chosen at random, so the same event does not always read the same. |  |
| Article case 1 | `'u'` | normal | Asks for an article of table U before the next noun. | [Pending article for the next noun](app-io-format-text-article.md) |
| Render directive v | `'v'` | normal | A vv pair uses up one argument without printing anything here; the renderer handles it. |  |
| Objekt name | `'w'` | normal | Inserts the name of the Objekt (item) type of an entity argument. |  |
| Unknown letter |  | normal | A marker followed by a letter that is no directive, such as the dollar codes the text renderer handles later. The text is left unchanged. |  |
| Text finished |  | final | The end of the text was reached and the result is handed to the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Copy plain text | directive | `ch == 0x25` | Literal percent | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051c713` |
| 1 | Literal percent | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051c713` |
| 2 | Copy plain text | directive | `ch == 0x42` | Article case 4 | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051be50` |
| 3 | Article case 4 | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051be50` |
| 4 | Copy plain text | directive | `ch == 0x43` | Clear | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051b01c` |
| 5 | Clear | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051b01c` |
| 6 | Copy plain text | directive | `ch == 0x44` | Season of a date | The letter after the marker and optional digit selects this handler through the jump table. |  | `gm_PackGameTime` `gm_GetSeasonFromDate` | `0x0051c078` |
| 7 | Season of a date | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051c078` |
| 8 | Copy plain text | directive | `ch == 0x45` | Article case 6 | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051bef1` |
| 9 | Article case 6 | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051bef1` |
| 10 | Copy plain text | directive | `ch == 0x46` | Render directive F | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051bd6f` |
| 11 | Render directive F | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051bd6f` |
| 12 | Copy plain text | directive | `ch == 0x47` | Gebaeude name | The letter after the marker and optional digit selects this handler through the jump table. |  | `io_SelectDelimitedString` `io_CopyTrailingDigits` `main_GetLanguage` | `0x0051c11c` |
| 13 | Gebaeude name | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051c11c` |
| 14 | Copy plain text | directive | `ch == 0x49` | Number with thousands dots | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051b63d` |
| 15 | Number with thousands dots | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051b63d` |
| 16 | Copy plain text | directive | `ch == 0x4e` | Person name | The letter after the marker and optional digit selects this handler through the jump table. |  | `gm_FormatEntityTitleAndName` | `0x0051bf3a` |
| 17 | Person name | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051bf3a` |
| 18 | Copy plain text | directive | `ch == 0x53 \|\| ch == 0x73` | Text or noun | The letter after the marker and optional digit selects this handler through the jump table. |  | `io_SelectDelimitedString` `io_CopyTrailingDigits` `main_GetLanguage` | `0x0051b02b` |
| 19 | Text or noun | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051b02b` |
| 20 | Copy plain text | directive | `ch == 0x54` | Money amount | The letter after the marker and optional digit selects this handler through the jump table. |  | `d2_FormatCurrencyString` | `0x0051b95e` |
| 21 | Money amount | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051b95e` |
| 22 | Copy plain text | directive | `ch == 0x55` | Article case 2 | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051bdbe` |
| 23 | Article case 2 | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051bdbe` |
| 24 | Copy plain text | directive | `ch == 0x61` | Value with symbol 0x14 | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051bff1` |
| 25 | Value with symbol 0x14 | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051bff1` |
| 26 | Copy plain text | directive | `ch == 0x62` | Article case 3 | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051be07` |
| 27 | Article case 3 | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051be07` |
| 28 | Copy plain text | directive | `ch == 0x65` | Article case 5 | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051bea8` |
| 29 | Article case 5 | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051bea8` |
| 30 | Copy plain text | directive | `ch == 0x66` | Decimal number | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051baa7` |
| 31 | Decimal number | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051baa7` |
| 32 | Copy plain text | directive | `ch == 0x69` | Integer | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051b4d2` |
| 33 | Integer | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051b4d2` |
| 34 | Copy plain text | directive | `ch == 0x72` | Random text | The letter after the marker and optional digit selects this handler through the jump table. |  | `ReportClientMessage` `gm_RandomMod` | `0x0051c5ca` |
| 35 | Random text | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051c5ca` |
| 36 | Copy plain text | directive | `ch == 0x75` | Article case 1 | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051bd75` |
| 37 | Article case 1 | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051bd75` |
| 38 | Copy plain text | directive | `ch == 0x76` | Render directive v | The letter after the marker and optional digit selects this handler through the jump table. |  |  | `0x0051bd55` |
| 39 | Render directive v | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051bd55` |
| 40 | Copy plain text | directive | `ch == 0x77` | Objekt name | The letter after the marker and optional digit selects this handler through the jump table. |  | `io_SelectDelimitedString` | `0x0051b9e8` |
| 41 | Objekt name | done |  | Copy plain text | The directive was replaced or skipped and scanning goes on behind it. |  |  | `0x0051b9e8` |
| 42 | Copy plain text | directive |  | Unknown letter | No handler exists for this letter. |  |  | `0x0051afc4` |
| 43 | Unknown letter | done |  | Copy plain text | Scanning goes on with the next character. |  |  | `0x0051afc4` |
| 44 | Copy plain text | end-of-text |  | Text finished | The whole text has been expanded; no characters are left. |  |  | `0x0051c760` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `directive` | Marker found | The scan reached a percent, dollar or brace marker followed by a directive letter. |
| `done` | Handler done | The handler for the directive letter has finished its replacement. |
| `end-of-text` | End of text | The scan position passed the last character of the text. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ch` | input | int | 83 | 37 = '%', 66 = 'B', 67 = 'C', 68 = 'D', 69 = 'E', 70 = 'F', 71 = 'G', 73 = 'I', 78 = 'N', 83 = 'S', 84 = 'T', 85 = 'U', 97 = 'a', 98 = 'b', 101 = 'e', 102 = 'f', 105 = 'i', 114 = 'r', 115 = 's', 117 = 'u', 118 = 'v', 119 = 'w' | Directive letter after the marker and an optional digit 0 to 9. |
| `digit` | input | int | -1 | -1..9 | Digit between marker and letter, -1 when absent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `io_FormatTextBuffer` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0051af00` | [`io_FormatTextBuffer.c`](../../../../src/Develop/DieGildeAddOn/game/io_FormatTextBuffer.c) |

## Sub-machines

- [Pending article for the next noun](app-io-format-text-article.md): While io_FormatTextBuffer expands a text, a directive u, U, b, B, e or E announces that the next inserted noun needs an article. The noun directive (S, s or G) then looks up the article in one of three tables by the noun's gender kind and grammatical form, puts it in front of the noun and clears the request. A second flag remembers that a printed number was 0 or more than 1, which makes s nouns plural.

## Notes

- The directive set and the handler addresses were decoded from the native jump table (index bytes at 0x51c7e4, targets at 0x51c78c, letters 0x25 to 0x77). The meaning of each handler is taken from the C source, which is SIZE_MISMATCH. For every jump target the named calls of the native handler were compared in order with the C case and agree: S and s and G io_SelectDelimitedString, sprintf, io_CopyTrailingDigits and main_GetLanguage; i three sprintf; I itoa and sprintf (the two sprintf(num, "%i") calls of the C share one call at 0x0051b81a); T d2_FormatCurrencyString; w io_SelectDelimitedString; f itoa and sprintf; a two sprintf; N gm_FormatEntityTitleAndName; D gm_PackGameTime, gm_GetSeasonFromDate and sprintf; r ReportClientMessage and gm_RandomMod; C, F, v and the article letters call only library string functions. Constants and branches inside a handler were not compared.
- The function does nothing when hst_CommandlineErrorFlag is 0, when the text entry is missing or longer than 0x17c0 characters. Several handlers return early when the result would exceed 0x17cb characters.
- The article handling is detailed in app-io-format-text-article.
- The same function exists at GoldDETL 0x505970 and Gold 0x517700 with the same size (6455 bytes).

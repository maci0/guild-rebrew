# Pending article for the next noun

Generated from [`data/app/app-io-format-text-article.json`](../../data/app/app-io-format-text-article.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Text formatting directives (io_FormatTextBuffer)](app-io-format-text-directives.md)

While io_FormatTextBuffer expands a text, a directive u, U, b, B, e or E announces that the next inserted noun needs an article. The noun directive (S, s or G) then looks up the article in one of three tables by the noun's gender kind and grammatical form, puts it in front of the noun and clears the request. A second flag remembers that a printed number was 0 or more than 1, which makes s nouns plural.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-io-format-text-article)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 7 | 20 |  |

Reviewed: a second reader compared every transition with the code.

![Pending article for the next noun](../../svg/app/app-io-format-text-article.svg)

```mermaid
stateDiagram-v2
    state "No article pending" as s0
    state "Table U, lower case" as s1
    state "Table U, capital" as s2
    state "Table B, lower case" as s3
    state "Table B, capital" as s4
    state "Table E, lower case" as s5
    state "Table E, capital" as s6
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: u
    any_state --> s2: upper-u
    any_state --> s3: b
    any_state --> s4: upper-b
    any_state --> s5: e
    any_state --> s6: upper-e
    s0 --> s0: number
    s1 --> s1: number
    s2 --> s2: number
    s3 --> s3: number
    s4 --> s4: number
    s5 --> s5: number
    s6 --> s6: number
    s0 --> s0: noun
    s1 --> s0: noun
    s2 --> s0: noun
    s3 --> s0: noun
    s4 --> s0: noun
    s5 --> s0: noun
    s6 --> s0: noun
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No article pending | `0` | initial | The next noun is inserted bare. |  |
| Table U, lower case | `1` | normal | The next noun gets the indefinite article from table U (text key _UNBESTIMMTER_ARTIKEL; English "a", plural "some"). |  |
| Table U, capital | `2` | normal | As state 1, for the start of a sentence. |  |
| Table B, lower case | `3` | normal | The next noun gets the definite article from table B (text key _BESTIMMTER_ARTIKEL; English "the"). |  |
| Table B, capital | `4` | normal | As state 3, for the start of a sentence. |  |
| Table E, lower case | `5` | normal | The next noun gets the possessive pronoun from table E (text key _POSSESIVPRONOMEN_2TER_FALL_PLURAL, the formal second person; English "your"). |  |
| Table E, capital | `6` | normal | As state 5, for the start of a sentence. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | u |  | Table U, lower case | The text asks for a table U article; the directive itself is removed from the text. |  |  | `0x0051bd9c` |
| 1 | any state | upper-u |  | Table U, capital | The text asks for a capitalised table U article. |  |  | `0x0051bdef` |
| 2 | any state | b |  | Table B, lower case | The text asks for a table B article. |  |  | `0x0051be2e` |
| 3 | any state | upper-b |  | Table B, capital | The text asks for a capitalised table B article. A B that does not follow a percent sign is left alone. |  |  | `0x0051be7f` |
| 4 | any state | e |  | Table E, lower case | The text asks for a table E article. |  |  | `0x0051becf` |
| 5 | any state | upper-e |  | Table E, capital | The text asks for a capitalised table E article. |  |  | `0x0051bf18` |
| 6 | No article pending | number |  | No article pending | A number was printed. Zero or more than one makes following s nouns plural; one or a negative number leaves the flag as it is. | `plural = plural \|\| number > 1 \|\| number == 0` |  | `0x0051b521` |
| 7 | Table U, lower case | number |  | Table U, lower case | A number between article and noun can set the plural flag; the article request stays. | `plural = plural \|\| number > 1 \|\| number == 0` |  | `0x0051b521` |
| 8 | Table U, capital | number |  | Table U, capital | A number between article and noun can set the plural flag; the article request stays. | `plural = plural \|\| number > 1 \|\| number == 0` |  | `0x0051b521` |
| 9 | Table B, lower case | number |  | Table B, lower case | A number between article and noun can set the plural flag; the article request stays. | `plural = plural \|\| number > 1 \|\| number == 0` |  | `0x0051b521` |
| 10 | Table B, capital | number |  | Table B, capital | A number between article and noun can set the plural flag; the article request stays. | `plural = plural \|\| number > 1 \|\| number == 0` |  | `0x0051b521` |
| 11 | Table E, lower case | number |  | Table E, lower case | A number between article and noun can set the plural flag; the article request stays. | `plural = plural \|\| number > 1 \|\| number == 0` |  | `0x0051b521` |
| 12 | Table E, capital | number |  | Table E, capital | A number between article and noun can set the plural flag; the article request stays. | `plural = plural \|\| number > 1 \|\| number == 0` |  | `0x0051b521` |
| 13 | No article pending | noun |  | No article pending | The noun is inserted without article. The plural flag is kept. | `table = 0`<br>`capital = 0` |  | `0x0051b02b` |
| 14 | Table U, lower case | noun |  | No article pending | Article and noun are inserted together, for example after a number written before them. | `table = 1`<br>`capital = 0`<br>`plural = 0` |  | `0x0051b25e` |
| 15 | Table U, capital | noun |  | No article pending | Article and noun are inserted with a capital first letter. | `table = 1`<br>`capital = 1`<br>`plural = 0` |  | `0x0051b25e` |
| 16 | Table B, lower case | noun |  | No article pending | Article and noun are inserted together. | `table = 2`<br>`capital = 0`<br>`plural = 0` |  | `0x0051b33d` |
| 17 | Table B, capital | noun |  | No article pending | Article and noun are inserted with a capital first letter. | `table = 2`<br>`capital = 1`<br>`plural = 0` |  | `0x0051b33d` |
| 18 | Table E, lower case | noun |  | No article pending | Article and noun are inserted together. | `table = 3`<br>`capital = 0`<br>`plural = 0` |  | `0x0051b404` |
| 19 | Table E, capital | noun |  | No article pending | Article and noun are inserted with a capital first letter. | `table = 3`<br>`capital = 1`<br>`plural = 0` |  | `0x0051b404` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `u` | Directive u | The text contains directive u: table U article wanted before the next noun. |
| `upper-u` | Directive U | The text contains directive U: capitalised table U article wanted. |
| `b` | Directive b | The text contains directive b: table B article wanted before the next noun. |
| `upper-b` | Directive %B | The text contains directive B after a percent sign: capitalised table B article wanted. |
| `e` | Directive e | The text contains directive e: table E article wanted before the next noun. |
| `upper-e` | Directive E | The text contains directive E: capitalised table E article wanted. |
| `number` | Directive i or I | An integer directive (i or I) inserted a number into the text. |
| `noun` | Directive S, s or G | A noun directive (S, s or G) inserts a noun or a building name. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `number` | input | int | 1 |  | Value of the last integer directive. |
| `plural` | internal | bool | 0 |  | Local flag at [esp+0x28]: a number that is 0 or above 1 was printed since the last S or s noun. |
| `table` | output | int | 0 | 0 = none, 1 = io_DirectivePrefixU, indefinite article, 2 = io_DirectivePrefixB, definite article, 3 = io_DirectivePrefixE, possessive your | Article table used for the noun. |
| `capital` | output | bool | 0 |  | The first letter of the result is made upper case (only when main_GetLanguage() is 0). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `io_FormatTextBuffer` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0051af00` | [`io_FormatTextBuffer.c`](../../../../src/Develop/DieGildeAddOn/game/io_FormatTextBuffer.c) |

## Notes

- The six stores of the state value (1 to 6) and the comparisons against 2, 4 and 6 were confirmed in the GoldTL bytes (state at [esp+0x1c]). For the noun handlers S, s (jump target 0x0051b02b) and G (0x0051c11c) the native calls agree in order with the C: io_SelectDelimitedString for the noun, then for each article table io_SelectDelimitedString, sprintf, io_CopyTrailingDigits and main_GetLanguage, and toupper for the capital forms. Constants and branches beyond the article state were not compared.
- The store for U at 0x51bdef is written as [esp+0x28] because three arguments are already pushed; it is the same variable as [esp+0x1c] in the other five handlers.
- In the C source the G handler clears the article state but not the plural flag; the S and s handlers clear both. The machine clears the flag for every article noun.
- If digits stand directly before the article position they are moved between article and noun (io_CopyTrailingDigits).
- In the S and s handlers the noun and the article are picked with io_SelectDelimitedString(text, digit, 4 or 8): 4 for s without the plural flag, 8 otherwise. io_SelectDelimitedString (GOLDTL 0x0042b2f0, EXACT) treats the text as a list of zero terminated strings: mode 4 returns string digit-1 and falls back to string 0 when it is empty; mode 8 returns string digit+3 and falls back to string 4 (string 6 if it is reached and not empty). So 4 reads the first four forms and 8 the next ones. The game's text data confirms the layout: each article and noun entry holds eight zero terminated forms, four singular cases then four plural cases (case 2 is the genitive, e.g. "of the", "of a"; nouns: "Storage Area" then "Storage Areas"). The article tables are views into the text entries (GOLDDETL defines in io_FormatTextBuffer.c:90, (address - txt_TextEntries) / 4): B = texts 0x38..0x3a, U = 0x3b..0x3d, E = 0x3e..0x40, one entry per noun gender kind. Only the English text data was available, where the three gender entries are identical. The G handler always uses 4.

# Person name layouts (io_FormatEntityNameMarkup)

Generated from [`data/app/app-io-entity-name-format.json`](../../data/app/app-io-entity-name-format.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md)

Builds the display name of a character in one of nine layouts selected by the format argument, from the first name, family name, sex, titles and offices stored in the entity slot. name_variant 2 produces the possessive form.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-io-entity-name-format)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 13 | 21 |  |

Reviewed: a second reader compared every transition with the code.

![Person name layouts (io_FormatEntityNameMarkup)](../../svg/app/app-io-entity-name-format.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Validate entity" as s0
    state "1 First name" as s1
    state "2 Title and first name" as s2
    state "3 Office, first and family name" as s3
    state "4 Role and first name" as s4
    state "5 Office title only" as s5
    state "6 Family name" as s6
    state "7 First and family name" as s7
    state "8 Office or title with name" as s8
    state "9 Status title with name" as s9
    state "Invalid entity" as s10
    state "Town name" as s11
    state "Name written" as s12
    [*] --> s0
    s0 --> s10: format [!valid]
    s0 --> s11: format [is_town]
    s0 --> s1: format [fmt == 1]
    s0 --> s2: format [fmt == 2]
    s0 --> s3: format [fmt == 3]
    s0 --> s4: format [fmt == 4]
    s0 --> s5: format [fmt == 5]
    s0 --> s6: format [fmt == 6]
    s0 --> s7: format [fmt == 7]
    s0 --> s8: format [fmt == 8]
    s0 --> s9: format [fmt == 9]
    s1 --> s12: done
    s2 --> s12: done
    s3 --> s12: done
    s4 --> s12: done
    s5 --> s12: done
    s6 --> s12: done
    s7 --> s12: done
    s8 --> s12: done
    s9 --> s12: done
    s0 --> s12: format
    s10 --> [*]
    s11 --> [*]
    s12 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Validate entity |  | initial | An index outside 0 to 0x2ff yields the fallback text and return value 0. The town entity itself is answered with the town name. |  |
| 1 First name | `1` | normal | Only the name at +0x30. In the possessive variant an s or an apostrophe is added. |  |
| 2 Title and first name | `2` | normal | The title from the text bank at 0x114 (0x11e for the other sex) chosen by byte +0xd, then the first name. Without a title only the name. |  |
| 3 Office, first and family name | `3` | normal | The office or rank title chosen by byte +0x166 (text bank 0x253 or 0x27b), then first name and family name as far as they exist. The possessive ending is added after the family name. |  |
| 4 Role and first name | `4` | normal | A role title chosen by byte +0x164 (bank 0x130 or 0x18f) or else byte +0x165 (bank 0x20d or 0x230), then the first name. In the possessive variant an s or an apostrophe is appended after the first name, and twice when the character has neither title (the untitled branch already formats it with the ending). Bank 0x130/0x18f is the master grade (key _BERUFE, entry 0 'No Master Grade', 1 'Master Thief'), bank 0x20d/0x230 the job (key _PERSONAL, entry 0 freelance, 1 'Journeyman Thief'). |  |
| 5 Office title only | `5` | normal | Only the office or rank title of byte +0x166. |  |
| 6 Family name | `6` | normal | The family name at +0x40, or the first name when there is none. |  |
| 7 First and family name | `7` | normal | First name and family name joined by the markup $A, with possessive ending if asked for. |  |
| 8 Office or title with name | `8` | normal | The office title if the character has one, otherwise the title of byte +0xd, then $A and the possessive first name. Outside the possessive variant the name part stays empty in this source. |  |
| 9 Status title with name | `9` | normal | Office or title and first name separated by a space. Entity flag bits 0x200 to 0x2000 replace the office by entry 0x23 to 0x27 of the same text bank, tested in the order 0x1000 Emperor (Empress), 0x2000 Pope (Popess), 0x800 Chancellor of the Empire, 0x400 Grey Eminence, 0x200 Marshal of the Empire (read from the game's text data). The title text is taken in the requested grammatical variant. |  |
| Invalid entity |  | final | The fallback text (entry 4 of the text view at 0x4644) was written. |  |
| Town name |  | final | The name of the active town, with an s added in the possessive variant. |  |
| Name written |  | final | The formatted name is in the output buffer and 1 is returned. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Validate entity | format | `!valid` | Invalid entity | No such entity: a placeholder text is written. | `ret = 0` |  | `io_FormatEntityNameMarkup.c:34` |
| 1 | Validate entity | format | `is_town` | Town name | The entity is the town, so its name comes from the town table. | `ret = 1` |  | `io_FormatEntityNameMarkup.c:46` |
| 2 | Validate entity | format | `fmt == 1` | 1 First name | The caller asked for name layout 1. | `ret = 1` |  | `io_FormatEntityNameMarkup.c:54` |
| 3 | Validate entity | format | `fmt == 2` | 2 Title and first name | The caller asked for name layout 2. | `ret = 1` |  | `io_FormatEntityNameMarkup.c:66` |
| 4 | Validate entity | format | `fmt == 3` | 3 Office, first and family name | The caller asked for name layout 3. | `ret = 1` |  | `io_FormatEntityNameMarkup.c:79` |
| 5 | Validate entity | format | `fmt == 4` | 4 Role and first name | The caller asked for name layout 4. | `ret = 1` |  | `io_FormatEntityNameMarkup.c:115` |
| 6 | Validate entity | format | `fmt == 5` | 5 Office title only | The caller asked for name layout 5. | `ret = 1` |  | `io_FormatEntityNameMarkup.c:153` |
| 7 | Validate entity | format | `fmt == 6` | 6 Family name | The caller asked for name layout 6. | `ret = 1` |  | `io_FormatEntityNameMarkup.c:156` |
| 8 | Validate entity | format | `fmt == 7` | 7 First and family name | The caller asked for name layout 7. | `ret = 1` |  | `io_FormatEntityNameMarkup.c:174` |
| 9 | Validate entity | format | `fmt == 8` | 8 Office or title with name | The caller asked for name layout 8. | `ret = 1` |  | `io_FormatEntityNameMarkup.c:198` |
| 10 | Validate entity | format | `fmt == 9` | 9 Status title with name | The caller asked for name layout 9. | `ret = 1` |  | `io_FormatEntityNameMarkup.c:220` |
| 11 | 1 First name | done |  | Name written | The text for this layout is complete. |  |  | `io_FormatEntityNameMarkup.c:54` |
| 12 | 2 Title and first name | done |  | Name written | The text for this layout is complete. |  |  | `io_FormatEntityNameMarkup.c:66` |
| 13 | 3 Office, first and family name | done |  | Name written | The text for this layout is complete. |  |  | `io_FormatEntityNameMarkup.c:79` |
| 14 | 4 Role and first name | done |  | Name written | The text for this layout is complete. |  |  | `io_FormatEntityNameMarkup.c:115` |
| 15 | 5 Office title only | done |  | Name written | The text for this layout is complete. |  |  | `io_FormatEntityNameMarkup.c:153` |
| 16 | 6 Family name | done |  | Name written | The text for this layout is complete. |  |  | `io_FormatEntityNameMarkup.c:156` |
| 17 | 7 First and family name | done |  | Name written | The text for this layout is complete. |  |  | `io_FormatEntityNameMarkup.c:174` |
| 18 | 8 Office or title with name | done |  | Name written | The text for this layout is complete. |  |  | `io_FormatEntityNameMarkup.c:198` |
| 19 | 9 Status title with name | done |  | Name written | The text for this layout is complete. |  |  | `io_FormatEntityNameMarkup.c:220` |
| 20 | Validate entity | format |  | Name written | An unknown layout number writes nothing but still returns 1. | `ret = 1` |  | `io_FormatEntityNameMarkup.c:53` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `format` | io_FormatEntityNameMarkup() | Some text code asks for the display name of an entity in a given layout. |
| `done` | Layout written | The selected layout has written its text to the output buffer. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `valid` | input | bool | 1 |  | Entity index is within 0 to 0x2ff. |
| `is_town` | input | bool | 0 |  | The slot is gm_CityEntity. |
| `fmt` | input | int | 7 | 1..9 | format argument. |
| `ret` | output | int | -1 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `io_FormatEntityNameMarkup` | C source | RELOC | GOLDTL `0x005186c0` | [`io_FormatEntityNameMarkup.c`](../../../../src/Develop/DieGildeAddOn/game/io_FormatEntityNameMarkup.c) |

## Notes

- RELOC in GoldTL (0x5186c0), GoldDETL (0x503130) and Gold (0x514ec0).
- The range test rejects index 0xfffe first, so the placeholder branch for 0xfffe that follows it cannot be reached.
- No C source calls this function by name. In GoldTL it is called at 0x0052dfa9 (d2_ShowBuildingInfoPanel), 0x0052e68b (d2_OpenBuildingInfoPanel), 0x0052e865 (d2_OpenPersonInfoPanel), 0x0052eab7 and 0x0052ef09 (d2_UpdateSelectionPanel area), the building and person panels.
- The text bank base numbers come in pairs selected by byte +9 of the slot (sex). In the game's text data the lower base of each pair is the male bank (keys _TITEL_MAENNLICH 0x114, _BERUFE_MAENNLICH 0x130, _PERSONAL_MAENNLICH 0x20d, _AEMTER_MAENNLICH 0x253) and the higher the female bank (0x11e, 0x18f, 0x230, 0x27b), so byte +9 is 0 for men and nonzero for women.

# Chronicle text placeholder

Generated from [`data/events/history-context-dispatch.json`](../../data/events/history-context-dispatch.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md) / [Town chronicle reader](history-text-reader.md)

Chronicle texts contain placeholders such as _NEW0_BUERGERMEISTER. hst_ParseContext picks a fitting person, building or amount from the running game and writes its name into the text. A group remembers up to eight picks so that later placeholders and the command line mean the same person.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/history-context-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 19 | 49 |  |

Reviewed: a second reader compared every transition with the code.

![Chronicle text placeholder](../../svg/events/history-context-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Check prefix and slot" as s0
    state "Choose the handler" as s1
    state "BUERGERMEISTER" as s2
    state "BISCHOF" as s3
    state "RND_GILDENMEISTER" as s4
    state "RND_AMTSTRAEGERIN" as s5
    state "RND_AMTSTRAEGER" as s6
    state "RND_AMTSPERSON" as s7
    state "REICHSTER_EINWOHNER" as s8
    state "BESTES_WIRTSHAUS" as s9
    state "GELD" as s10
    state "STADTKASSE" as s11
    state "RND_KIRCHENBERUF" as s12
    state "RND_REICH" as s13
    state "RND_NPC_EINWOHNER" as s14
    state "RND_HANDELSHERR" as s15
    state "RND_SPIELER" as s16
    state "Placeholder filled" as s17
    state "Placeholder failed" as s18
    [*] --> s0
    s0 --> s18: [sel != 4 && !group_ok]
    s0 --> s18: [sel != 4 && (slot ＜ 0 || slot ＞ 7)]
    s0 --> s1
    s1 --> s18: [token ≥ 15]
    s1 --> s2: [token == 0]
    s1 --> s3: [token == 1]
    s1 --> s4: [token == 2]
    s1 --> s5: [token == 3]
    s1 --> s6: [token == 4]
    s1 --> s7: [token == 5]
    s1 --> s8: [token == 6]
    s1 --> s9: [token == 7]
    s1 --> s10: [token == 8]
    s1 --> s11: [token == 9]
    s1 --> s12: [token == 10]
    s1 --> s13: [token == 11]
    s1 --> s14: [token == 12]
    s1 --> s15: [token == 13]
    s1 --> s16: [token == 14]
    s2 --> s17: [handler_ok]
    s2 --> s18
    s3 --> s17: [handler_ok]
    s3 --> s18
    s4 --> s17: [handler_ok]
    s4 --> s18
    s5 --> s17: [handler_ok]
    s5 --> s18
    s6 --> s17: [handler_ok]
    s6 --> s18
    s7 --> s17: [handler_ok]
    s7 --> s18
    s8 --> s17: [handler_ok]
    s8 --> s18
    s9 --> s17: [handler_ok]
    s9 --> s18
    s10 --> s17: [handler_ok]
    s10 --> s18
    s11 --> s17: [handler_ok]
    s11 --> s18
    s12 --> s17: [handler_ok]
    s12 --> s18
    s13 --> s17: [handler_ok]
    s13 --> s18
    s14 --> s17: [handler_ok]
    s14 --> s18
    s15 --> s17: [handler_ok]
    s15 --> s18
    s16 --> s17: [handler_ok]
    s16 --> s18
    s17 --> [*]
    s18 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Check prefix and slot |  | initial, choice | The prefix tells whether a new pick is made or an earlier one is used. |  |
| Choose the handler |  | choice | The placeholder name selects what is looked for in the town. |  |
| BUERGERMEISTER | `0` | choice | The name of the mayor (office 0xf), the first active person with that office. |  |
| BISCHOF | `1` | choice | The name of the holder of church office 0x15 or 0x1a. |  |
| RND_GILDENMEISTER | `2` | choice | A random guild master (offices 0x1e to 0x21). | [Random office holder or cleric](history-random-person.md) |
| RND_AMTSTRAEGERIN | `3` | choice | A random female office holder, without mayor and bishop. | [Random office holder or cleric](history-random-person.md) |
| RND_AMTSTRAEGER | `4` | choice | A random male office holder, without mayor and bishop. | [Random office holder or cleric](history-random-person.md) |
| RND_AMTSPERSON | `5` | choice | A random office holder of either sex, without mayor and bishop. | [Random office holder or cleric](history-random-person.md) |
| REICHSTER_EINWOHNER | `6` | choice | The richest inhabitant of the town. |  |
| BESTES_WIRTSHAUS | `7` | choice | The tavern (Wirtshaus) with the highest building value. |  |
| GELD | `8` | choice | A sum of money: a percentage of the fortune of a person chosen earlier. |  |
| STADTKASSE | `9` | choice | A sum of money: a percentage of the town treasury. |  |
| RND_KIRCHENBERUF | `10` | choice | A random person with a church profession (classes 0xd to 0x12). | [Random office holder or cleric](history-random-person.md) |
| RND_REICH | `11` | choice | One of the five richest people, chosen at random. | [One of the five richest](history-top-five-pick.md) |
| RND_NPC_EINWOHNER | `12` | choice | An inhabitant who is not yet in any group, optionally of a given sex. Despite the RND in the name the handler takes the first such slot in table order that also passes gm_IsSlotActiveBuilding, with no random draw (hst_HandleRndNpcEinwohner.c). |  |
| RND_HANDELSHERR | `13` | choice | One of the five richest merchants and craftsmen, chosen at random. | [One of the five richest](history-top-five-pick.md) |
| RND_SPIELER | `14` | choice | A random player character who is not yet in any group. |  |
| Placeholder filled |  | final | The name or amount has been written into the chronicle text. |  |
| Placeholder failed |  | final | No text was written. The whole chronicle entry is then dropped. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Check prefix and slot | automatic | `sel != 4 && !group_ok` | Placeholder failed | A remembered pick was asked for, but the entry opened no group (message: Wrong group reference). | returns `0` |  | `0x004b23dc` |
| 1 | Check prefix and slot | automatic | `sel != 4 && (slot < 0 \|\| slot > 7)` | Placeholder failed | Only eight picks fit in a group (message: Wrong slot reference). | returns `0` |  | `0x004b23be` |
| 2 | Check prefix and slot | automatic |  | Choose the handler | Prefix and slot are valid. A _NEW placeholder stores its kind in the slot; _USE takes the kind from there. | `kind_saved = sel == 0 && token < 15` |  | `0x004b23f9` |
| 3 | Choose the handler | automatic | `token >= 15` | Placeholder failed | The placeholder name is not one of the fifteen known ones (message: Unknown Replacement). | returns `0` |  | `0x004b2470` |
| 4 | Choose the handler | automatic | `token == 0` | BUERGERMEISTER | The placeholder BUERGERMEISTER asks its handler for a pick. |  | `hst_HandleBuergermeister` | `hst_person_token_handlers.c:102` |
| 5 | Choose the handler | automatic | `token == 1` | BISCHOF | The placeholder BISCHOF asks its handler for a pick. |  | `hst_HandleBischof` | `hst_person_token_handlers.c:180` |
| 6 | Choose the handler | automatic | `token == 2` | RND_GILDENMEISTER | The placeholder RND_GILDENMEISTER asks its handler for a pick. |  | `hst_HandleRndGildenmeister` | `hst_person_token_handlers.c:259` |
| 7 | Choose the handler | automatic | `token == 3` | RND_AMTSTRAEGERIN | The placeholder RND_AMTSTRAEGERIN asks its handler for a pick. |  | `hst_HandleRndAmtstraegerin` | `hst_person_token_handlers.c:390` |
| 8 | Choose the handler | automatic | `token == 4` | RND_AMTSTRAEGER | The placeholder RND_AMTSTRAEGER asks its handler for a pick. |  | `hst_HandleRndAmtstraeger` | `hst_person_token_handlers.c:536` |
| 9 | Choose the handler | automatic | `token == 5` | RND_AMTSPERSON | The placeholder RND_AMTSPERSON asks its handler for a pick. |  | `hst_HandleRndAmtsperson` | `hst_person_token_handlers.c:682` |
| 10 | Choose the handler | automatic | `token == 6` | REICHSTER_EINWOHNER | The placeholder REICHSTER_EINWOHNER asks its handler for a pick. |  | `hst_SelectRichestPerson` | `hst_SelectRichestPerson.c:31` |
| 11 | Choose the handler | automatic | `token == 7` | BESTES_WIRTSHAUS | The placeholder BESTES_WIRTSHAUS asks its handler for a pick. |  | `hst_HandleBestesWirtshaus` | `hst_HandleBestesWirtshaus.c:19` |
| 12 | Choose the handler | automatic | `token == 8` | GELD | The placeholder GELD asks its handler for a pick. |  | `hst_HandleGeld` | `hst_person_token_handlers.c:832` |
| 13 | Choose the handler | automatic | `token == 9` | STADTKASSE | The placeholder STADTKASSE asks its handler for a pick. |  | `hst_HandleStadtkasse` | `hst_HandleStadtkasse.c:34` |
| 14 | Choose the handler | automatic | `token == 10` | RND_KIRCHENBERUF | The placeholder RND_KIRCHENBERUF asks its handler for a pick. |  | `hst_HandleRndKirchenberuf` | `hst_person_token_handlers.c:909` |
| 15 | Choose the handler | automatic | `token == 11` | RND_REICH | The placeholder RND_REICH asks its handler for a pick. |  | `hst_HandleRndReich` | `hst_HandleRndReich.c:31` |
| 16 | Choose the handler | automatic | `token == 12` | RND_NPC_EINWOHNER | The placeholder RND_NPC_EINWOHNER asks its handler for a pick. |  | `hst_HandleRndNpcEinwohner` | `hst_HandleRndNpcEinwohner.c:17` |
| 17 | Choose the handler | automatic | `token == 13` | RND_HANDELSHERR | The placeholder RND_HANDELSHERR asks its handler for a pick. |  | `hst_HandleRndHandelsherr` | `hst_HandleRndHandelsherr.c:32` |
| 18 | Choose the handler | automatic | `token == 14` | RND_SPIELER | The placeholder RND_SPIELER asks its handler for a pick. |  | `hst_HandleRndSpieler` | `hst_person_token_handlers.c:1049` |
| 19 | BUERGERMEISTER | automatic | `handler_ok` | Placeholder filled | BUERGERMEISTER found a match and wrote it into the text. | returns `1` |  | `0x004b249c` |
| 20 | BUERGERMEISTER | automatic |  | Placeholder failed | BUERGERMEISTER found nobody suitable. The group is closed, so later placeholders and commands of this entry fail too. | `group_active = 0`<br>returns `0` |  | `0x004b24a4` |
| 21 | BISCHOF | automatic | `handler_ok` | Placeholder filled | BISCHOF found a match and wrote it into the text. | returns `1` |  | `0x004b249c` |
| 22 | BISCHOF | automatic |  | Placeholder failed | BISCHOF found nobody suitable. The group is closed, so later placeholders and commands of this entry fail too. | `group_active = 0`<br>returns `0` |  | `0x004b24a4` |
| 23 | RND_GILDENMEISTER | automatic | `handler_ok` | Placeholder filled | RND_GILDENMEISTER found a match and wrote it into the text. | returns `1` |  | `0x004b249c` |
| 24 | RND_GILDENMEISTER | automatic |  | Placeholder failed | RND_GILDENMEISTER found nobody suitable. The group is closed, so later placeholders and commands of this entry fail too. | `group_active = 0`<br>returns `0` |  | `0x004b24a4` |
| 25 | RND_AMTSTRAEGERIN | automatic | `handler_ok` | Placeholder filled | RND_AMTSTRAEGERIN found a match and wrote it into the text. | returns `1` |  | `0x004b249c` |
| 26 | RND_AMTSTRAEGERIN | automatic |  | Placeholder failed | RND_AMTSTRAEGERIN found nobody suitable. The group is closed, so later placeholders and commands of this entry fail too. | `group_active = 0`<br>returns `0` |  | `0x004b24a4` |
| 27 | RND_AMTSTRAEGER | automatic | `handler_ok` | Placeholder filled | RND_AMTSTRAEGER found a match and wrote it into the text. | returns `1` |  | `0x004b249c` |
| 28 | RND_AMTSTRAEGER | automatic |  | Placeholder failed | RND_AMTSTRAEGER found nobody suitable. The group is closed, so later placeholders and commands of this entry fail too. | `group_active = 0`<br>returns `0` |  | `0x004b24a4` |
| 29 | RND_AMTSPERSON | automatic | `handler_ok` | Placeholder filled | RND_AMTSPERSON found a match and wrote it into the text. | returns `1` |  | `0x004b249c` |
| 30 | RND_AMTSPERSON | automatic |  | Placeholder failed | RND_AMTSPERSON found nobody suitable. The group is closed, so later placeholders and commands of this entry fail too. | `group_active = 0`<br>returns `0` |  | `0x004b24a4` |
| 31 | REICHSTER_EINWOHNER | automatic | `handler_ok` | Placeholder filled | REICHSTER_EINWOHNER found a match and wrote it into the text. | returns `1` |  | `0x004b249c` |
| 32 | REICHSTER_EINWOHNER | automatic |  | Placeholder failed | REICHSTER_EINWOHNER found nobody suitable. The group is closed, so later placeholders and commands of this entry fail too. | `group_active = 0`<br>returns `0` |  | `0x004b24a4` |
| 33 | BESTES_WIRTSHAUS | automatic | `handler_ok` | Placeholder filled | BESTES_WIRTSHAUS found a match and wrote it into the text. | returns `1` |  | `0x004b249c` |
| 34 | BESTES_WIRTSHAUS | automatic |  | Placeholder failed | BESTES_WIRTSHAUS found nobody suitable. The group is closed, so later placeholders and commands of this entry fail too. | `group_active = 0`<br>returns `0` |  | `0x004b24a4` |
| 35 | GELD | automatic | `handler_ok` | Placeholder filled | GELD found a match and wrote it into the text. | returns `1` |  | `0x004b249c` |
| 36 | GELD | automatic |  | Placeholder failed | GELD found nobody suitable. The group is closed, so later placeholders and commands of this entry fail too. | `group_active = 0`<br>returns `0` |  | `0x004b24a4` |
| 37 | STADTKASSE | automatic | `handler_ok` | Placeholder filled | STADTKASSE found a match and wrote it into the text. | returns `1` |  | `0x004b249c` |
| 38 | STADTKASSE | automatic |  | Placeholder failed | STADTKASSE found nobody suitable. The group is closed, so later placeholders and commands of this entry fail too. | `group_active = 0`<br>returns `0` |  | `0x004b24a4` |
| 39 | RND_KIRCHENBERUF | automatic | `handler_ok` | Placeholder filled | RND_KIRCHENBERUF found a match and wrote it into the text. | returns `1` |  | `0x004b249c` |
| 40 | RND_KIRCHENBERUF | automatic |  | Placeholder failed | RND_KIRCHENBERUF found nobody suitable. The group is closed, so later placeholders and commands of this entry fail too. | `group_active = 0`<br>returns `0` |  | `0x004b24a4` |
| 41 | RND_REICH | automatic | `handler_ok` | Placeholder filled | RND_REICH found a match and wrote it into the text. | returns `1` |  | `0x004b249c` |
| 42 | RND_REICH | automatic |  | Placeholder failed | RND_REICH found nobody suitable. The group is closed, so later placeholders and commands of this entry fail too. | `group_active = 0`<br>returns `0` |  | `0x004b24a4` |
| 43 | RND_NPC_EINWOHNER | automatic | `handler_ok` | Placeholder filled | RND_NPC_EINWOHNER found a match and wrote it into the text. | returns `1` |  | `0x004b249c` |
| 44 | RND_NPC_EINWOHNER | automatic |  | Placeholder failed | RND_NPC_EINWOHNER found nobody suitable. The group is closed, so later placeholders and commands of this entry fail too. | `group_active = 0`<br>returns `0` |  | `0x004b24a4` |
| 45 | RND_HANDELSHERR | automatic | `handler_ok` | Placeholder filled | RND_HANDELSHERR found a match and wrote it into the text. | returns `1` |  | `0x004b249c` |
| 46 | RND_HANDELSHERR | automatic |  | Placeholder failed | RND_HANDELSHERR found nobody suitable. The group is closed, so later placeholders and commands of this entry fail too. | `group_active = 0`<br>returns `0` |  | `0x004b24a4` |
| 47 | RND_SPIELER | automatic | `handler_ok` | Placeholder filled | RND_SPIELER found a match and wrote it into the text. | returns `1` |  | `0x004b249c` |
| 48 | RND_SPIELER | automatic |  | Placeholder failed | RND_SPIELER found nobody suitable. The group is closed, so later placeholders and commands of this entry fail too. | `group_active = 0`<br>returns `0` |  | `0x004b24a4` |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `sel` | input | int | 0 | 0 = _NEW: pick and remember, 1 = _USE: take the remembered pick, 2 = _REL: relative to the remembered pick, 4 = no prefix: pick without remembering | Prefix of the placeholder; it says whether a new pick is made or an old one used. |
| `group_ok` | input | bool | 1 |  | The chronicle entry has opened a person group to remember its picks. |
| `slot` | input | int | 0 | -1..9 | Place in the group, 0 to 7, that the placeholder names. |
| `token` | input | int | 0 | 0 = BUERGERMEISTER, 1 = BISCHOF, 2 = RND_GILDENMEISTER, 3 = RND_AMTSTRAEGERIN, 4 = RND_AMTSTRAEGER, 5 = RND_AMTSPERSON, 6 = REICHSTER_EINWOHNER, 7 = BESTES_WIRTSHAUS, 8 = GELD, 9 = STADTKASSE, 10 = RND_KIRCHENBERUF, 11 = RND_REICH, 12 = RND_NPC_EINWOHNER, 13 = RND_HANDELSHERR, 14 = RND_SPIELER, 15 = unknown | Placeholder kind: matched from the text, or the remembered kind of the slot for _USE. |
| `handler_ok` | input | bool | 1 |  | The handler found somebody or something suitable. |
| `kind_saved` | output | bool | 0 |  | The slot now remembers the placeholder kind. |
| `group_active` | output | bool | 1 |  | The person group is still valid for the rest of the entry. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `hst_ParseContext` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004b2300` | [`hst_ParseContext.c`](../../../../src/Develop/DieGildeAddOn/game/hst_ParseContext.c) |
| `hst_HandleBuergermeister` | C source | RELOC | GOLDTL `0x004ae2a0` | [`hst_person_token_handlers.c`](../../../../src/Develop/DieGildeAddOn/game/hst_person_token_handlers.c) |
| `hst_HandleBischof` | C source | RELOC | GOLDTL `0x004ae3c0` | [`hst_person_token_handlers.c`](../../../../src/Develop/DieGildeAddOn/game/hst_person_token_handlers.c) |
| `hst_HandleRndGildenmeister` | C source | RELOC | GOLDTL `0x004ae4e0` | [`hst_person_token_handlers.c`](../../../../src/Develop/DieGildeAddOn/game/hst_person_token_handlers.c) |
| `hst_HandleRndAmtstraegerin` | C source | RELOC | GOLDTL `0x004ae740` | [`hst_person_token_handlers.c`](../../../../src/Develop/DieGildeAddOn/game/hst_person_token_handlers.c) |
| `hst_HandleRndAmtstraeger` | C source | RELOC | GOLDTL `0x004aea40` | [`hst_person_token_handlers.c`](../../../../src/Develop/DieGildeAddOn/game/hst_person_token_handlers.c) |
| `hst_HandleRndAmtsperson` | C source | RELOC | GOLDTL `0x004aed40` | [`hst_person_token_handlers.c`](../../../../src/Develop/DieGildeAddOn/game/hst_person_token_handlers.c) |
| `hst_SelectRichestPerson` | C source | RELOC | GOLDTL `0x004af050` | [`hst_SelectRichestPerson.c`](../../../../src/Develop/DieGildeAddOn/game/hst_SelectRichestPerson.c) |
| `hst_HandleBestesWirtshaus` | C source | RELOC | GOLDTL `0x004af1d0` | [`hst_HandleBestesWirtshaus.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleBestesWirtshaus.c) |
| `hst_HandleGeld` | C source | RELOC | GOLDTL `0x004af2f0` | [`hst_person_token_handlers.c`](../../../../src/Develop/DieGildeAddOn/game/hst_person_token_handlers.c) |
| `hst_HandleStadtkasse` | C source | RELOC | GOLDTL `0x004af400` | [`hst_HandleStadtkasse.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleStadtkasse.c) |
| `hst_HandleRndKirchenberuf` | C source | RELOC | GOLDTL `0x004af530` | [`hst_person_token_handlers.c`](../../../../src/Develop/DieGildeAddOn/game/hst_person_token_handlers.c) |
| `hst_HandleRndReich` | C source | RELOC | GOLDTL `0x004af800` | [`hst_HandleRndReich.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleRndReich.c) |
| `hst_HandleRndNpcEinwohner` | C source | RELOC | GOLDTL `0x004afa10` | [`hst_HandleRndNpcEinwohner.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleRndNpcEinwohner.c) |
| `hst_HandleRndHandelsherr` | C source | RELOC | GOLDTL `0x004afb60` | [`hst_HandleRndHandelsherr.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleRndHandelsherr.c) |
| `hst_HandleRndSpieler` | C source | RELOC | GOLDTL `0x004afd70` | [`hst_person_token_handlers.c`](../../../../src/Develop/DieGildeAddOn/game/hst_person_token_handlers.c) |

## Sub-machines

- [One of the five richest](history-top-five-pick.md): Two handlers look for a wealthy person. They go through all 768 people, keep a sorted list of the five largest fortunes and then draw one of the five at random.
- [Random office holder or cleric](history-random-person.md): Five placeholder handlers pick a random person with a certain office or profession. They start at a random place in the list of 768 people and walk once around it. A digit in the placeholder says whether players, computer characters or both may be picked.

## Notes

- The handler table (GOLDTL 0x00680758, 15 pointers) and the prefix table (0x00680738: _NEW, _USE, _REL) were read from the binary.
- GELD only works with _REL; RND_AMTSPERSON, RND_SPIELER, REICHSTER_EINWOHNER, RND_REICH, RND_HANDELSHERR and BESTES_WIRTSHAUS refuse _REL. STADTKASSE ignores the prefix. The remaining handlers treat _REL like a pick that is not remembered.
- REICHSTER_EINWOHNER and RND_NPC_EINWOHNER need an option digit: 0 any, 1 and 2 select the value 0 or 1 of the gender byte.
- RND_AMTSTRAEGER and RND_AMTSTRAEGERIN share one code; RND_AMTSTRAEGERIN stands first in the table, so the longer name is found.
- The BISCHOF search accepts a person with office 0x15 without testing that he is active, because the active test only belongs to office 0x1a. With _USE only office 0x15 is accepted.
- hst_ResetHistoryGroup clears only the first four of the eight slots, while hst_IsCandidateUnlisted checks all eight. Slots 4 to 7 can keep people from an earlier entry.
- hst_SplitFormatPrefix takes the text between the dashes as format string; one character after the second dash is the handler's option digit.

# Random office holder or cleric

Generated from [`data/events/history-random-person.json`](../../data/events/history-random-person.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md) / [Town chronicle reader](history-text-reader.md) / [Chronicle text placeholder](history-context-dispatch.md)

Five placeholder handlers pick a random person with a certain office or profession. They start at a random place in the list of 768 people and walk once around it. A digit in the placeholder says whether players, computer characters or both may be picked.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/history-random-person)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 5 | 12 |  |

Reviewed: a second reader compared every transition with the code.

![Random office holder or cleric](../../svg/events/history-random-person.svg)

```mermaid
stateDiagram-v2
    state "No search" as s0
    state "Walking the people list" as s1
    state "Person found" as s2
    state "Name written" as s3
    state "Nobody fits" as s4
    [*] --> s0
    s0 --> s3: start [mode == 1 && saved_ok]
    s0 --> s4: start [mode == 1]
    s0 --> s1: start
    s1 --> s2: next-person [fits && who == 0]
    s1 --> s2: next-person [fits && who == 1 && !is_player]
    s1 --> s2: next-person [fits && who == 2 && is_player]
    s1 --> s1: next-person [fits && who == 2 && left ＞ 1]
    s1 --> s1: next-person [left ＞ 1]
    s1 --> s2: next-person [npc_found || (fits && who == 2)]
    s1 --> s4: next-person
    s2 --> s3: [mode == 0]
    s2 --> s3
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No search |  | initial | No placeholder is being filled. |  |
| Walking the people list |  | normal | The search goes around the list once from a random start, so every fitting person has a chance. |  |
| Person found |  | choice | A person was chosen and his name goes into the text. |  |
| Name written |  | final | The chronicle text names this person. Return value 1. |  |
| Nobody fits |  | final | Return value 0; the chronicle entry is dropped. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No search | start | `mode == 1 && saved_ok` | Name written | The same person as in an earlier placeholder is named again. | returns `1` | `gm_LookupEntityRecordById` | `hst_person_token_handlers.c:264` |
| 1 | No search | start | `mode == 1` | Nobody fits | The remembered person has died or lost the office since. | returns `0` |  | `hst_person_token_handlers.c:261` |
| 2 | No search | start |  | Walking the people list | A random starting point in the list is drawn. | `left = 768`<br>`npc_found = 0` | `gm_RandomMod` | `hst_person_token_handlers.c:268` |
| 3 | Walking the people list | next-person | `fits && who == 0` | Person found | Anybody may be picked and this person fits. |  |  | `hst_person_token_handlers.c:271` |
| 4 | Walking the people list | next-person | `fits && who == 1 && !is_player` | Person found | Only computer characters are wanted and this one fits. |  |  | `hst_person_token_handlers.c:285` |
| 5 | Walking the people list | next-person | `fits && who == 2 && is_player` | Person found | A player with the wanted office was found; players are preferred here. |  |  | `hst_person_token_handlers.c:305` |
| 6 | Walking the people list | next-person | `fits && who == 2 && left > 1` | Walking the people list | A suitable computer character is kept in reserve in case no player fits. | `npc_found = 1`<br>`left = left - 1` |  | `hst_person_token_handlers.c:302` |
| 7 | Walking the people list | next-person | `left > 1` | Walking the people list | This person does not fit and the search goes on. | `left = left - 1` |  | `hst_person_token_handlers.c:276` |
| 8 | Walking the people list | next-person | `npc_found \|\| (fits && who == 2)` | Person found | The whole list was searched without a fitting player, so the reserve computer character is used. | `left = 0` |  | `hst_person_token_handlers.c:315` |
| 9 | Walking the people list | next-person |  | Nobody fits | Nobody in town fits the placeholder. | `left = 0`<br>returns `0` |  | `hst_person_token_handlers.c:318` |
| 10 | Person found | automatic | `mode == 0` | Name written | The person is remembered in the slot so that later text and commands can refer to him. | `saved = 1`<br>returns `1` | `io_FormatTextBuffer` | `hst_person_token_handlers.c:322` |
| 11 | Person found | automatic |  | Name written | The person is named once and not remembered. | returns `1` | `io_FormatTextBuffer` | `hst_person_token_handlers.c:325` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | handler called | A chronicle placeholder asks for such a person. |
| `next-person` | next list entry | The search looks at the next person, wrapping around at the end of the list. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 0 | 0 = _NEW, 1 = _USE, 2 = _REL, 4 = no prefix | Prefix of the placeholder: new pick, remembered pick or pick without remembering. |
| `who` | input | int | 1 | 0 = any person, 1 = computer characters only, 2 = players preferred | Digit at the end of the placeholder; any other text counts as 1. |
| `saved_ok` | input | bool | 1 |  | The remembered person still lives and still has an office. |
| `fits` | input | bool | 0 |  | The person looked at has the wanted office, profession and sex and is in no group yet. |
| `is_player` | input | bool | 0 |  | The person looked at is a player character (type 6 or 7). |
| `left` | internal | int | 768 | 0..768 | People in the list that the search has not looked at yet. |
| `npc_found` | internal | bool | 0 |  | A suitable computer character was seen and is kept as a substitute. |
| `saved` | output | bool | 0 |  | The person was stored in the group slot. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `hst_HandleRndGildenmeister` | C source | RELOC | GOLDTL `0x004ae4e0` | [`hst_person_token_handlers.c`](../../../../src/Develop/DieGildeAddOn/game/hst_person_token_handlers.c) |
| `hst_HandleRndAmtstraegerin` | C source | RELOC | GOLDTL `0x004ae740` | [`hst_person_token_handlers.c`](../../../../src/Develop/DieGildeAddOn/game/hst_person_token_handlers.c) |
| `hst_HandleRndAmtstraeger` | C source | RELOC | GOLDTL `0x004aea40` | [`hst_person_token_handlers.c`](../../../../src/Develop/DieGildeAddOn/game/hst_person_token_handlers.c) |
| `hst_HandleRndAmtsperson` | C source | RELOC | GOLDTL `0x004aed40` | [`hst_person_token_handlers.c`](../../../../src/Develop/DieGildeAddOn/game/hst_person_token_handlers.c) |
| `hst_HandleRndKirchenberuf` | C source | RELOC | GOLDTL `0x004af530` | [`hst_person_token_handlers.c`](../../../../src/Develop/DieGildeAddOn/game/hst_person_token_handlers.c) |

## Notes

- Line references point at hst_HandleRndGildenmeister; the other four handlers repeat the same search with another test.
- Tests: guild master office field +0x169 in 0x1e to 0x21; office holders field +0x166 above 0 and not 0xf, 0x15 or 0x1a, plus sex 1 (Amtstraegerin) or 0 (Amtstraeger); church professions class 0xd to 0x12.
- hst_HandleRndGildenmeister does not test whether the person is already in a group; the other four handlers do.
- hst_HandleRndAmtsperson returns 0 for mode 2; the other four handlers search for mode 2 as for a pick without remembering.
- For _USE, hst_HandleRndKirchenberuf only checks that the remembered person is still active, not that he still has a church profession (hst_person_token_handlers.c:822); the others test the office byte (+0x169 or +0x166).

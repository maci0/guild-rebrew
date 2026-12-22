# One of the five richest

Generated from [`data/events/history-top-five-pick.json`](../../data/events/history-top-five-pick.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md) / [Town chronicle reader](history-text-reader.md) / [Chronicle text placeholder](history-context-dispatch.md)

Two handlers look for a wealthy person. They go through all 768 people, keep a sorted list of the five largest fortunes and then draw one of the five at random.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/history-top-five-pick)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![One of the five richest](../../svg/events/history-top-five-pick.svg)

```mermaid
stateDiagram-v2
    state "No search" as s0
    state "Collecting the richest" as s1
    state "Name written" as s2
    state "Nobody found" as s3
    [*] --> s0
    s0 --> s3: start [mode == 2]
    s0 --> s2: start [mode == 1 && saved_ok]
    s0 --> s3: start [mode == 1]
    s0 --> s1: start
    s1 --> s1: person [eligible && richer]
    s1 --> s1: person
    s1 --> s3: end [listed == 0]
    s1 --> s2: end
    s2 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No search |  | initial | No placeholder is being filled. |  |
| Collecting the richest |  | normal | Fortunes are compared and the five largest are kept in order. |  |
| Name written |  | final | The chronicle text names this person. |  |
| Nobody found |  | final | Return value 0; the chronicle entry is dropped. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No search | start | `mode == 2` | Nobody found | A relative placeholder makes no sense for a person. | returns `0` |  | `hst_HandleRndReich.c:58` |
| 1 | No search | start | `mode == 1 && saved_ok` | Name written | The person remembered earlier is named again. | returns `1` | `gm_LookupEntityRecordById` | `hst_HandleRndReich.c:130` |
| 2 | No search | start | `mode == 1` | Nobody found | The remembered person no longer exists. | returns `0` |  | `hst_HandleRndReich.c:127` |
| 3 | No search | start |  | Collecting the richest | The list starts empty, with fortunes of -10000000 as place holders. | `listed = 0` |  | `hst_HandleRndReich.c:132` |
| 4 | Collecting the richest | person | `eligible && richer` | Collecting the richest | The person enters the list, the poorest of the five drops out and the list is sorted again. | `listed = min(listed + 1, 5)` | `gm_CalcPersonWealth` `hst_IsCandidateUnlisted` | `hst_HandleRndReich.c:137` |
| 5 | Collecting the richest | person |  | Collecting the richest | The person is too poor, has the wrong profession or already plays a part in an entry. |  |  | `hst_HandleRndReich.c:135` |
| 6 | Collecting the richest | end | `listed == 0` | Nobody found | Nobody in town qualifies. | returns `0` |  | `hst_HandleRndReich.c:153` |
| 7 | Collecting the richest | end |  | Name written | One of the five places is drawn at random and that person is named, so it is not always the richest one. | `saved = mode == 0`<br>returns `1` | `gm_RandomMod` `io_FormatTextBuffer` | `hst_HandleRndReich.c:156` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | handler called | A chronicle placeholder asks for a wealthy person. |
| `person` | next person | The next of the 768 people is examined. |
| `end` | list finished | All 768 people have been compared and the draw can be made. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 0 | 0 = _NEW, 1 = _USE, 2 = _REL, 4 = no prefix | Prefix of the placeholder: new pick, remembered pick or pick without remembering. |
| `saved_ok` | input | bool | 1 |  | The remembered person is still active. |
| `eligible` | input | bool | 1 |  | The person is active, has the wanted profession or player type and is in no group yet. |
| `richer` | input | bool | 1 |  | The person's fortune is larger than the fifth on the list. |
| `listed` | internal | int | 0 | 0..5 | How many places of the list of the five richest are filled. |
| `saved` | output | bool | 0 |  | The person was stored in the group slot. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `hst_HandleRndReich` | C source | RELOC | GOLDTL `0x004af800` | [`hst_HandleRndReich.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleRndReich.c) |
| `hst_HandleRndHandelsherr` | C source | RELOC | GOLDTL `0x004afb60` | [`hst_HandleRndHandelsherr.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleRndHandelsherr.c) |

## Notes

- The draw always uses five places. With fewer than five candidates an empty place (index 0xffff) can be drawn, which addresses a record far outside the people table. The code has no check for it.
- hst_HandleRndReich has the option digit 0 any, 1 computer characters, 2 players; a missing or out of range digit selects 1 (hst_HandleRndReich.c:112-114). hst_HandleRndHandelsherr only accepts professions 0x13 to 0x45 without 0x1f to 0x21, 0x28 to 0x2d and 0x34 to 0x39.

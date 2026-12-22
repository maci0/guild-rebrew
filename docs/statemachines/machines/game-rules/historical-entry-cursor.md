# Historical entry cursor

Generated from [`data/game-rules/historical-entry-cursor.json`](../../data/game-rules/historical-entry-cursor.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [People and dynasties](map-game-rules-people.md)

Two cursors walk the lists of historical office holders and historical rulers. Each time amt_InitRulerEntity creates such a person the matching cursor moves on: the pending id becomes the current one and the following list entry becomes pending.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/historical-entry-cursor)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 9 | `gm_NextHistoricalOfficeId / gm_NextHistoricalRulerId` |

Reviewed: a second reader compared every transition with the code.

![Historical entry cursor](../../svg/game-rules/historical-entry-cursor.svg)

```mermaid
stateDiagram-v2
    state "Next entry pending" as s0
    state "List exhausted" as s1
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: advance [found && !is_last]
    s0 --> s1: advance [found && is_last]
    s0 --> s0: advance
    s1 --> s1: advance
    any_state --> s0: reset
    any_state --> s0: load-save [saved_pending]
    any_state --> s1: load-save
    any_state --> s1: load-failed
    any_state --> s1: free
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Next entry pending |  | initial | Another historical person is waiting in the list. gm_NextHistoricalOfficeId holds its key. |  |
| List exhausted | `-1` | normal | The last historical person has appeared. The pending id is -1 and the cursor no longer moves. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Next entry pending | advance | `found && !is_last` | Next entry pending | The pending person becomes the current one and the next list entry becomes pending. |  |  | `gm_AdvanceHistoricalEntry.c:20` |
| 1 | Next entry pending | advance | `found && is_last` | List exhausted | The last person of the list becomes the current one. Nothing is pending any more. |  |  | `gm_AdvanceHistoricalEntry.c:23` |
| 2 | Next entry pending | advance |  | Next entry pending | The pending id is not in the list, so nothing changes. |  |  | `gm_AdvanceHistoricalEntry.c:16` |
| 3 | List exhausted | advance |  | List exhausted | With pending id -1 no entry matches and the cursor stays where it is. |  |  | `gm_AdvanceHistoricalEntry.c:16` |
| 4 | any state | reset |  | Next entry pending | The first historical person of each list becomes pending; nobody is current yet after the table load. |  |  | `gm_historical_table.c:27` |
| 5 | any state | load-save | `saved_pending` | Next entry pending | The savegame continues the list where it stopped. |  |  | `ls_LoadHighOfficeTargets.c:15` |
| 6 | any state | load-save |  | List exhausted | The savegame holds -1 as pending id or could not be read, so no further historical person appears. |  |  | `ls_LoadHighOfficeTargets.c:11` |
| 7 | any state | load-failed |  | List exhausted | The historical list file could not be loaded at start-up. gm_LoadHistoricalTable has already set every id to -1 and leaves them there. |  |  | `gm_historical_table.c:25` |
| 8 | any state | free |  | List exhausted | The lists are gone, so the cursor is cleared. |  |  | `gm_FreeHistoricalTable.c:30` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `advance` | gm_AdvanceHistoricalEntry() | A historical person was just created by amt_InitRulerEntity (lines 131 and 146). |
| `reset` | gm_LoadHistoricalTable() or gm_ResetHistoricalCursors() | The historical lists are loaded successfully at start-up, or a new game is started from the main menu or the status button: both pending ids are set to the first key of their list. |
| `load-save` | ls_LoadHighOfficeTargets(stream) | A savegame is loaded: the current and pending ids of both cursors are read from it. A read error sets all of them to -1. |
| `load-failed` | historical table load fails | ai_LoadHistoricalDfn returns nonzero at start-up. |
| `free` | gm_FreeHistoricalTable() | The lists are freed and every id is set to -1. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `found` | input | bool | 1 |  | The pending id occurs as key in the list. |
| `is_last` | input | bool | 0 |  | The matching entry is the last one of the list. |
| `saved_pending` | input | bool | 1 |  | The pending id read from the savegame is not -1. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_AdvanceHistoricalEntry` | C source | RELOC | GOLDTL `0x004adfe0` | [`gm_AdvanceHistoricalEntry.c`](../../../../src/Develop/DieGildeAddOn/game/gm_AdvanceHistoricalEntry.c) |
| `gm_AdvanceRulerHistoricalEntry` | C source | RELOC | GOLDTL `0x004adf80` | [`gm_AdvanceRulerHistoricalEntry.c`](../../../../src/Develop/DieGildeAddOn/game/gm_AdvanceRulerHistoricalEntry.c) |
| `gm_LoadHistoricalTable` | C source | RELOC | GOLDTL `0x004acbb0` | [`gm_historical_table.c`](../../../../src/Develop/DieGildeAddOn/game/gm_historical_table.c) |
| `gm_ResetHistoricalCursors` | C source | RELOC | GOLDTL `0x004acee0` | [`gm_historical_table.c`](../../../../src/Develop/DieGildeAddOn/game/gm_historical_table.c) |
| `ls_LoadHighOfficeTargets` | C source | RELOC | GOLDTL `0x004adba0` | [`ls_LoadHighOfficeTargets.c`](../../../../src/Develop/DieGildeAddOn/loadsave/ls_LoadHighOfficeTargets.c) |
| `gm_FreeHistoricalTable` | C source | RELOC | GOLDTL `0x004acf00` | [`gm_FreeHistoricalTable.c`](../../../../src/Develop/DieGildeAddOn/game/gm_FreeHistoricalTable.c) |

## Notes

- gm_AdvanceRulerHistoricalEntry is the same code on hst_HistoricalRulerEntries, gm_CurrentHistoricalRulerId and gm_NextHistoricalRulerId (lines 17 to 26 of its file).
- In Gold the two functions are named gm_AdvancePrimaryQueryCursor (0x004adec0) and gm_AdvanceSecondaryQueryCursor (0x004ade60). The globals pair them: Primary uses count 0x00600f40, list 0x00600f48 and ids 0x006f0710/0x006f0714, laid out like the GoldTL office cursor (0x0067fba8, 0x0067fbb0, 0x007728c0/0x007728c4), while Secondary uses 0x00600f44, 0x00600f4c and 0x006f0718/0x006f071c like the GoldTL ruler cursor (0x0067fbac, 0x0067fbb4, 0x007728c8/0x007728cc). Primary is the office cursor, Secondary the ruler cursor.
- The first pending id is written by gm_LoadHistoricalTable (gm_historical_table.c:27-28, first key of each list after a successful load), again by gm_ResetHistoricalCursors on a new game (d2_AddStatusTextButton.c:694, d2_AddStatusTextButton.c:270), and from the savegame by ls_LoadHighOfficeTargets. amt_SpawnHistoricalOfficeHolders requests the pending person (amt_SpawnHistoricalOfficeHolders.c:31-40).

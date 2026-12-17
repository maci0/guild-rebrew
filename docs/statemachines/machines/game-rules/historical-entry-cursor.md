# Historical entry cursor

Generated from [`data/game-rules/historical-entry-cursor.json`](../../data/game-rules/historical-entry-cursor.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [People and dynasties](map-game-rules-people.md)

Two cursors walk the lists of historical office holders and historical rulers. Each time amt_InitRulerEntity creates such a person the matching cursor moves on: the pending id becomes the current one and the following list entry becomes pending.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/historical-entry-cursor)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 | `gm_NextHistoricalOfficeId / gm_NextHistoricalRulerId` |

![Historical entry cursor](../../svg/game-rules/historical-entry-cursor.svg)

```mermaid
stateDiagram-v2
    state "Next entry pending" as s0
    state "List exhausted" as s1
    [*] --> s0
    s0 --> s0: advance [found && !is_last]
    s0 --> s1: advance [found && is_last]
    s0 --> s0: advance
    s1 --> s1: advance
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Next entry pending |  | initial | Another historical person is waiting in the list. gm_NextHistoricalOfficeId holds its key. |  |
| List exhausted | `-1` | normal | The last historical person has appeared. The pending id is -1 and the cursor no longer moves. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Next entry pending | advance | `found && !is_last` | Next entry pending | The pending person becomes the current one and the next list entry becomes pending. |  |  | `gm_AdvanceHistoricalEntry.c:21` |
| 1 | Next entry pending | advance | `found && is_last` | List exhausted | The last person of the list becomes the current one. Nothing is pending any more. |  |  | `gm_AdvanceHistoricalEntry.c:24` |
| 2 | Next entry pending | advance |  | Next entry pending | The pending id is not in the list, so nothing changes. |  |  | `gm_AdvanceHistoricalEntry.c:17` |
| 3 | List exhausted | advance |  | List exhausted | With pending id -1 no entry matches and the cursor stays where it is. |  |  | `gm_AdvanceHistoricalEntry.c:17` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `advance` | gm_AdvanceHistoricalEntry() | A historical person was just created by amt_InitRulerEntity (lines 131 and 146). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `found` | input | bool | 1 |  | The pending id occurs as key in the list. |
| `is_last` | input | bool | 0 |  | The matching entry is the last one of the list. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_AdvanceHistoricalEntry` | C source | RELOC | GOLDTL `0x004adfe0` | [`gm_AdvanceHistoricalEntry.c`](../../../../src/Develop/DieGildeAddOn/game/gm_AdvanceHistoricalEntry.c) |
| `gm_AdvanceRulerHistoricalEntry` | C source | RELOC | GOLDTL `0x004adf80` | [`gm_AdvanceRulerHistoricalEntry.c`](../../../../src/Develop/DieGildeAddOn/game/gm_AdvanceRulerHistoricalEntry.c) |

## Notes

- gm_AdvanceRulerHistoricalEntry is the same code on hst_HistoricalRulerEntries, gm_CurrentHistoricalRulerId and gm_NextHistoricalRulerId (lines 17 to 26 of its file).
- In Gold the two functions are named gm_AdvancePrimaryQueryCursor (0x004adec0) and gm_AdvanceSecondaryQueryCursor (0x004ade60). The pairing with the GoldTL names follows the address order and was not checked against the globals.
- Who writes the first pending id was not read.

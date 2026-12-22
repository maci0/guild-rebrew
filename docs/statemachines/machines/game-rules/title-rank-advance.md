# Title rank advance

Generated from [`data/game-rules/title-rank-advance.json`](../../data/game-rules/title-rank-advance.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [People and dynasties](map-game-rules-people.md)

gm_AdvanceTitle checks one person's wealth against the threshold of the next Titel (title of nobility, byte +0x0d, 1 to 9). Persons of the lowest title are only invited to acquire the next one. From title 2 on the title rises by one step.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/title-rank-advance)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 7 | `ENTITY_RECORD title byte (+0x0d)` |

Reviewed: a second reader compared every transition with the code.

![Title rank advance](../../svg/game-rules/title-rank-advance.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Compare wealth" as s1
    state "No change" as s2
    state "Invited to first title" as s3
    state "Title raised" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: check
    s1 --> s2: [!valid]
    s1 --> s2: [rich_enough && title == 1 && !office_found]
    s1 --> s3: [rich_enough && title == 1]
    s1 --> s4: [rich_enough && title ＜ 9 && !is_player]
    s1 --> s4: [rich_enough && title ＜ 9]
    s1 --> s2
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The person's title is not being checked. |  |
| Compare wealth |  | choice | The person's wealth is compared with the threshold of the next title. |  |
| No change |  | normal | The person keeps the title: not valid, not rich enough or already at title 9. |  |
| Invited to first title |  | normal | A person of the lowest title is rich enough for the next. The eligibility flag is set and a player is told where to go. |  |
| Title raised |  | normal | The person holds the next higher title, or the ceremony action that grants it has been started. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | check |  | Compare wealth | The yearly title check reaches this person. |  |  | `gm_AdvanceTitle.c:50` |
| 1 | Compare wealth | automatic | `!valid` | No change | Empty slots, non persons and the dead have no title to raise. |  |  | `gm_AdvanceTitle.c:52` |
| 2 | Compare wealth | automatic | `rich_enough && title == 1 && !office_found` | No change | The person would qualify, but the town has no place to acquire the title. |  |  | `gm_AdvanceTitle.c:72` |
| 3 | Compare wealth | automatic | `rich_enough && title == 1` | Invited to first title | The first step up is not automatic. The person is marked as eligible (bit 0x4000) and a human player gets message 0x161d with a jump to the object in the category 0x0f building where the title is acquired. | `invited = 1` | `gm_StartFilteredEntitySearch` `gm_QueryEntities` `cm_RequestChangeBits` `he_MessageBoxQuickjump` | `gm_AdvanceTitle.c:78` |
| 4 | Compare wealth | automatic | `rich_enough && title < 9 && !is_player` | Title raised | An AI person simply receives the next title. | `title++` | `cm_RequestChangeAttribute` | `gm_AdvanceTitle.c:100` |
| 5 | Compare wealth | automatic | `rich_enough && title < 9` | Title raised | For a human player action 0x69 is created with the new title, which presents the award. The model raises the title at once; in the game that action applies it. | `title++` | `cm_SendCopyEntityData` `gm_AddTime` | `gm_AdvanceTitle.c:159` |
| 6 | Compare wealth | automatic |  | No change | Not rich enough for the next title, or already at title 9. |  |  | `gm_AdvanceTitle.c:236` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `check` | gm_AdvanceTitle(entityIndex) | gm_UpdateAllTitles calls this for each of the 768 entity slots. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `valid` | input | bool | 1 |  | The slot is used, its kind is 1 to 9 and health is not 0. |
| `title` | internal | int | 1 | 1..9 | Title byte +0x0d of the person. |
| `rich_enough` | input | bool | 1 |  | gm_CalcPersonWealth exceeds gm_TitleWealthThresholds[min(title + 1, 10)]. |
| `office_found` | input | bool | 1 |  | A building of category 0x0f exists and contains an object of kind 0x110, the place where the title can be acquired. |
| `is_player` | input | bool | 1 |  | Kind byte is 6 or 7, a human player. |
| `invited` | output | bool | 0 |  | Bit 0x4000 of flags +0x1c8 was requested. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_AdvanceTitle` | C source | RELOC | GOLDTL `0x004f6d60` | [`gm_AdvanceTitle.c`](../../../../src/Develop/DieGildeAddOn/game/gm_AdvanceTitle.c) |
| `gm_UpdateAllTitles` | C source | RELOC | GOLDTL `0x004f7100` | [`gm_UpdateAllBuildingLevels.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateAllBuildingLevels.c) |

## Notes

- After a promotion of a dynasty member (kinds 5, 6, 7) the other human players (kinds 6 and 7) also get an action 0x69 naming the promoted person (lines 140 to 192); the loop stops after gm_PlayerCount notices or at the end of the slot table. When the promoted person is of kind 5 each notice is delayed by gm_RandomMod(4) hours and gm_RandomMod(8) * 7 minutes (line 184). The model does not track these notices.
- Title 1 becomes title 2 through the Buergerrecht (citizenship) purchase, which needs bit 0x4000 (PrepareBuergerrecht.c:25). An AI person runs ai_RunBuergerrecht (GoldTL 0x00499ad0, RELOC): it pays 0x3e80 (16000) to the object of kind 0x115 in the category 0x0f building, writes title 2 to +0x0d and clears bit 0x4000 (ai_RunBuergerrecht.c:69-74). A human player accepts in d2_RunBuergerrechtDialog (GoldTL 0x005a92c0, RELOC), which pays the same amount, clears bit 0x4000 and sends action 0x69 with title 2 to the other players (d2_RunBuergerrechtDialog.c:199-215).
- gm_TitleWealthThresholds (GoldTL 0x006653a0, read from the executable; game_float_constants.c:58) holds 10 entries, 0, 160000, 320000, 640000, 1600000, 3200000, 6400000, 8000000, 16000000, 32000000, indexed by title 0 to 9. The check reads index title + 1 capped at 10, so a title 1 person needs more than 320000 and a title 8 person more than 32000000. At title 9 index 10 lies past the table, but title 9 cannot rise anyway.
- The comment above the function in the C file (theft counter) does not match the code.
- The caller gm_UpdateAllTitles lives in gm_UpdateAllBuildingLevels.c.

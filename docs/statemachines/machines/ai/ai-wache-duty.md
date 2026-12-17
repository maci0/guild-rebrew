# Duty choice of the guard master (Wache)

Generated from [`data/ai/ai-wache-duty.json`](../../data/ai/ai-wache-duty.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Upkeep pass of a service master (Wache, Diebe, Raeuber)](ai-meister-upkeep.md)

After its housekeeping the master of a guard house decides, at most once in every third hour after 06:00, what its free men do: patrol the most crime ridden city quarter (action 0x43), inspect a business there (0x64), patrol the Umland outside the walls (0x65), or prepare an attack on a rival building (ai_CalcAngriff). At least half of the staff must be free.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-wache-duty)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 9 | `meister->f_1b4 & 0x20` |

Reviewed: a second reader compared every transition with the code.

![Duty choice of the guard master (Wache)](../../svg/ai/ai-wache-duty.svg)

```mermaid
stateDiagram-v2
    state "Waiting for the duty hour" as s0
    state "Duty chosen this hour" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: duty [hour ≤ 6 || !slot_ok]
    s1 --> s1: duty [latched]
    s0 --> s1: duty [free ＜ min(staff / 2, staff - staff / 2)]
    s0 --> s1: duty [!owner_human && bold && attack_planned && free …]
    s0 --> s1: duty [((!owner_human && bold && !attack_planned) || (…]
    s0 --> s1: duty [!(!owner_human && bold) && choice == 1 && place…]
    s0 --> s1: duty [!(!owner_human && bold) && choice == 1 && place…]
    s0 --> s1: duty [free ≥ 2]
    s0 --> s1: duty
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for the duty hour |  | initial | Outside the master's hour the latch is clear. |  |
| Duty chosen this hour |  | normal | Further passes in the same hour do nothing. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | duty | `hour <= 6 \|\| !slot_ok` | Waiting for the duty hour | Night, or not this master's hour: the latch is released. | `latched = 0`<br>`msg = 0` |  | `0x00480c3b` |
| 1 | Duty chosen this hour | duty | `latched` | Duty chosen this hour | The duty for this hour was already chosen. | `msg = 0` |  | `0x004803f9` |
| 2 | Waiting for the duty hour | duty | `free < min(staff / 2, staff - staff / 2)` | Duty chosen this hour | Fewer than half of the men are free: 'hat gerade keine Leute' (has no people right now). | `latched = 1`<br>`msg = 0` |  | `0x004804a6` |
| 3 | Waiting for the duty hour | duty | `!owner_human && bold && attack_planned && free >= 2` | Duty chosen this hour | An AI owned guard house 'moechte angreifen' (wants to attack) and ai_CalcAngriff has a raid in preparation. The men it left over go on patrol outside the town. | `latched = 1`<br>`msg = 0x65` | `gm_RandomFloat01` `ai_CalcAngriff` `cm_SendCopyEntityData` | `0x00480579` |
| 4 | Waiting for the duty hour | duty | `((!owner_human && bold && !attack_planned) \|\| (!(!owner_human && bold) && (choice == 0 \|\| (owner_human && has_target && coin)))) && place_found && free > 0` | Duty chosen this hour | City patrol (Streife): the quarter with the most crime is found on the 8 by 8 grid, a building there is chosen (the one whose owner the master likes best), and up to four free men are sent. | `latched = 1`<br>`msg = 0x43` | `gm_RandomMod` `gm_StartFilteredEntitySearch` `gm_PosToStatsGrid` `gm_FindNextFilteredEntity` `gm_GetEntityRelation` `cm_SendCopyEntityData` | `0x004806e7` |
| 5 | Waiting for the duty hour | duty | `!(!owner_human && bold) && choice == 1 && place_found && last_relation == 0 && free > 0` | Duty chosen this hour | Inspection (Betriebspruefung): in the same quarter the building whose owner the master likes least is chosen and one free man is sent. | `latched = 1`<br>`msg = 0x64` | `gm_RandomMod` `gm_StartFilteredEntitySearch` `gm_PosToStatsGrid` `gm_FindNextFilteredEntity` `gm_GetEntityRelation` `gm_SetupEntityQuery` `cm_SendCopyEntityData` | `0x0048096c` |
| 6 | Waiting for the duty hour | duty | `!(!owner_human && bold) && choice == 1 && place_found` | Duty chosen this hour | The inspection is dropped without a message because the last compared relation value is not zero. | `latched = 1`<br>`msg = 0` |  | `0x00480a38` |
| 7 | Waiting for the duty hour | duty | `free >= 2` | Duty chosen this hour | Umland patrol: up to six free men go to one of eight named places outside the town. This is also the fallback when the city has no suitable building. At least two men are needed. | `latched = 1`<br>`msg = 0x65` | `gm_RandomMod` `gm_SetupEntityQuery` `cm_SendCopyEntityData` | `0x00480ab5` |
| 8 | Waiting for the duty hour | duty |  | Duty chosen this hour | The free men stay in the guard house this hour, because there are too few of them for any duty. | `latched = 1`<br>`msg = 0` |  | `0x00480ab5` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `duty` | duty block of ai_CalcMeisterWache | Reached at the end of every upkeep pass. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hour` | input | int | 9 | 0..23 | Current game hour (0..23). |
| `slot_ok` | input | bool | 1 |  | (entity id + hour) % 3 == 0: this master's hour. |
| `latched` | internal | bool | 0 |  | f_1b4 bit 0x20: the duty was already chosen in this hour. |
| `staff` | input | int | 4 | 0..12 | Workers employed and at home. |
| `free` | input | int | 3 | 0..12 | Of those, workers without a job. |
| `owner_human` | input | bool | 0 |  | The guard house belongs to a human player (kind 6 or 7). |
| `has_target` | input | bool | 0 |  | ai_target_entity_id is set. |
| `coin` | input | bool | 0 |  | gm_RandomMod(2) != 0, drawn for a human owner with a target. |
| `choice` | input | int | 0 | 0 = 0 city patrol, 1 = 1 inspect business, 2 = 2 Umland patrol | Random duty draw gm_RandomMod(3). |
| `bold` | input | bool | 0 |  | AI owner only: gm_RandomFloat01 above 0.85, three or more free men, and the game year is at least 7 minus the difficulty level. |
| `attack_planned` | input | bool | 0 |  | ai_CalcAngriff returned nonzero. |
| `place_found` | input | bool | 1 |  | A building exists in the most crime ridden city quarter. |
| `last_relation` | input | int | 0 | 0..100 | Relation value stored last while the inspection compares the owners of the buildings in the quarter. It decides whether the inspection is sent at all. |
| `msg` | output | int | 0 | 0 = none, 67 = 0x43 Streife (city patrol), 100 = 0x64 Betriebspruefung (inspection), 101 = 0x65 Umland patrol | Action kind sent, 0 for none. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_CalcMeisterWache` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00480330` | [`ai_CalcMeisterWache.c`](../../../../src/Develop/DieGildeAddOn/game/ai_CalcMeisterWache.c) |

## Sub-machines

- [Attack calculation of a guard master (ai_CalcAngriff)](ai-attack-calculation.md): ai_CalcAngriff prepares and launches a raid on a rival building over several calls. The master keeps one target (ai_target_entity_id). It first sends up to eight men to spy on it (Gebaeude-Spionage, action 0x40). Once a spy report on the target exists in the guard house and is good enough, and at least three men are free, it sends the attack (action 0x49) and forgets the target.

## Notes

- ai_CalcMeisterWache is SIZE_MISMATCH. The duty block 0x004803d3 to 0x00480c53 was read natively from end to end and its decisions agree with the C body.
- The inspection almost never happens. Before the worker search the code returns unless the stack slot tested at 0x00480a21 and 0x00480a38 is zero; that slot holds the last relation value stored at 0x00480924 (or the master's name pointer when none was stored). The C expresses this as 'name != 0' (ai_CalcMeisterWache.c:349). This is original behaviour, not a reconstruction error.
- A test for draw 4 exists natively too (0x00480572). gm_RandomMod(3) never yields 4, so it is dead.
- The patrol message (kind 0x43, HE_STREIFE) carries gm_RandomMod(4) + 2 in byte +0x89 (ai_CalcMeisterWache.c:238), which lands in action record byte +0xdd. Nothing reads that byte: no C source names it, and the native kind 0x43 handlers he_InitStreife (GOLDTL 0x0054d840), he_UpdateRobberyAction (0x0054da10) and he_RedirectStreifeSelection (0x00531320) only touch the neighbouring waypoint counter byte +0xdc. The value has no effect.
- Patrol and inspection share the send call at 0x00480aa2, the Umland patrol sends at 0x00480c28.
- Not modelled: when gm_SetupEntityQuery finds no main room for the guard house, the inspection and the Umland patrol return without a message ('gm_GetGebaeudeHauptraum() failed', ai_CalcMeisterWache.c:398).

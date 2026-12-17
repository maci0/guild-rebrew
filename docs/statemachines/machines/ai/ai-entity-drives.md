# AI entity drive selection

Generated from [`data/ai/ai-entity-drives.json`](../../data/ai/ai-entity-drives.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md)

Each entity has 13 drives (desires) with a score that grows by its increment and decays by its damping every tick, limited to 0..1000. The current drive keeps the focus until another drive scores at least as high as the current one weighted by a factor that falls from 2.0 towards 0 while the focus lasts.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-entity-drives)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 3 | 4 | `entity.current_drive_id (+0x130)` |

![AI entity drive selection](../../svg/ai/ai-entity-drives.svg)

```mermaid
stateDiagram-v2
    state "Following the current drive" as s0
    state "Update scores" as s1
    state "Does another drive win?" as s2
    [*] --> s0
    s0 --> s1: update
    s1 --> s2
    s2 --> s0: [challenger != drive && challenger_score * 1000 …]
    s2 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Following the current drive |  | initial | The entity pursues one drive. Method scores are weighted by drive, so this decides what kind of action it prefers. |  |
| Update scores |  | choice | The focus value and every drive except the current one are advanced: score = clamp(increment + score - damping * score, 0, 1000). |  |
| Does another drive win? |  | choice | The current drive counts with weight 2.0 - focus * 0.002, so a fresh focus is hard to break and an old one is easy to break. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Following the current drive | update |  | Update scores | A game tick updates the entity's drives. | `switched = 0`<br>`penalty = 0`<br>`focus = min(max(focus_inc + focus - focus_damp_pct * focus / 100, 0), 1000)` |  | `ai_UpdateEntityDrives.c:271` |
| 1 | Update scores | automatic |  | Does another drive win? | Special cases: drive 1 is always reset to 0, drive 0 is reset while the entity has more than 6 action points (+0x194), drive 2 is reset for entities with a residence or of kind 3, and drive 3 scales its increment by the float at +0x1e4. |  |  | `ai_UpdateEntityDrives.c:288` |
| 2 | Does another drive win? | automatic | `challenger != drive && challenger_score * 1000 > (2000 - focus * 2) * current_score \|\| (challenger > drive && challenger_score * 1000 == (2000 - focus * 2) * current_score)` | Following the current drive | Another drive takes over. The abandoned drive loses 50 points when it sat at the cap, and the focus value restarts at 0. | `penalty = current_score >= 1000 ? 50 : 0`<br>`drive = challenger`<br>`focus = 0`<br>`switched = 1` |  | `ai_UpdateEntityDrives.c:341` |
| 3 | Does another drive win? | automatic |  | Following the current drive | The current drive keeps the focus. |  |  | `ai_UpdateEntityDrives.c:341` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | ai_UpdateEntityDrives() | Called for every used entity slot by ai_UpdateAllEntityDrives, once per game tick while ai_TickEnabled is set. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `challenger` | input | int | 4 | 0..12 | Index of the highest scoring other drive after the update (later index wins ties). |
| `challenger_score` | input | int | 400 | 0..1000 | Its score, 0..1000. |
| `current_score` | input | int | 300 | 0..1000 | Score of the current drive, 0..1000. The current drive's own score is not updated by this routine. |
| `focus_inc` | input | int | 10 |  | drive_focus_decay_increment (+0x124). |
| `focus_damp_pct` | input | int | 0 | 0..100 | drive_focus_decay_damping (+0x128) in percent. |
| `drive` | internal | int | 0 | 0..12 | entity.current_drive_id. |
| `focus` | internal | int | 0 | 0..1000 | drive_focus_decay (+0x12c), 0..1000. Grows while the same drive stays current. |
| `switched` | output | bool | 0 |  | 1 when the call changed the current drive. |
| `penalty` | output | int | 0 |  | 50 when the abandoned drive was at the cap of 1000 and lost 50 points. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_UpdateEntityDrives` | C source | RELOC | GOLDTL `0x0047cf60` | [`ai_UpdateEntityDrives.c`](../../../../src/Develop/DieGildeAddOn/game/ai_UpdateEntityDrives.c) |
| `ai_UpdateAllEntityDrives` | C source | RELOC | GOLDTL `0x0047cf30` | [`ai_UpdateAllEntityDrives.c`](../../../../src/Develop/DieGildeAddOn/game/ai_UpdateAllEntityDrives.c) |

## Notes

- Drive names are not in this file. The method ids 2, 3 and 8 are named DummyBeruf, DummyVergnuegen and DummyFortpflanzung, and the Buergermeister callbacks test drives 6, 7 and 9, but a full list of the 13 drives was not established here.
- The scan picks the last maximum because the comparison is >= while walking indices upward (lines 331 and 336). The guard models a tie as won by the challenger only when its index is above the current drive.
- ai_UpdateAllEntityDrives walks all 768 slots (0x65400 bytes of 0x21c) and skips slots whose id word is 0xffff. The GOLD build reads g_slot_table, GOLDTL and GOLDDETL read gm_EntitySlotTable.
- Scores are floats in the game. The machine uses integers and percent for the damping.

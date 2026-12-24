# Round counters advance

Generated from [`data/game-rules/round-counters-advance.json`](../../data/game-rules/round-counters-advance.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md) / [Round change update](round-update.md)

gm_AdvanceRoundCounters runs inside the yearly round update. It shifts five statistic histories by one year, recomputes the tax slots of all 768 persons, applies the faith law and clears the per round counters of all 256 buildings.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/round-counters-advance)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Round counters advance](../../svg/game-rules/round-counters-advance.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Shift histories" as s1
    state "Recompute tax slots" as s2
    state "Faith law" as s3
    state "Reset building counters" as s4
    state "Done" as s5
    [*] --> s0
    s0 --> s1: call
    s5 --> s1: call
    s1 --> s2
    s2 --> s3: [(flag & 1) != 0]
    s2 --> s4
    s3 --> s4
    s4 --> s5
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The step is not running. |  |
| Shift histories |  | choice | Five 17 entry statistic histories move one place (16 entries are copied down) so the newest slot is free for the new year. |  |
| Recompute tax slots |  | choice | Every person's tax figures for the round are recomputed and the two per round sums in the entity table are cleared. |  |
| Faith law |  | choice | The law on religion is enforced on the townspeople. | [Faith law tick](faith-law-tick.md) |
| Reset building counters |  | choice | The yearly counters of every building start again at zero. |  |
| Done |  | normal | The counter step has finished. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | call |  | Shift histories | The yearly counter step starts. | `batch = 0` |  | `gm_AdvanceRoundCounters:13` |
| 1 | Done | call |  | Shift histories | The counter step of the next round starts. | `batch = 0` |  | `gm_AdvanceRoundCounters:13` |
| 2 | Shift histories | automatic |  | Recompute tax slots | The five yearly tax histories (GoldTL 0x0099f6a0 to 0x0099f7f0) are shifted and their newest entry zeroed. Then the taxes of all 768 entity slots are computed; whenever more than 64 commands are queued the queue is flushed. |  | `memcpy` `gm_CalcEntityTaxSlots` `cm_StepCommandQueue` | `gm_AdvanceRoundCounters:27` |
| 3 | Recompute tax slots | automatic | `(flag & 1) != 0` | Faith law | With mask 1 of the flag set the faith law runs. The function also collects up to 8 owned buildings of category 7 with their prototype level, but nothing uses that list afterwards. |  | `gm_ApplyFaithLaw` `gm_StartFilteredEntitySearch` `gm_FindNextFilteredEntity` | `gm_AdvanceRoundCounters:40` |
| 4 | Recompute tax slots | automatic |  | Reset building counters | Without mask 1 the faith law step is skipped. |  |  | `gm_AdvanceRoundCounters:62` |
| 5 | Faith law | automatic |  | Reset building counters | The faith law pass is finished. |  |  | `gm_AdvanceRoundCounters:62` |
| 6 | Reset building counters | automatic |  | Done | For all 256 buildings the crime takings counter at +0x4d is zeroed. Buildings of type 0x0b to 0x0d also get field +0x69 zeroed. |  |  | `gm_AdvanceRoundCounters:64` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | gm_AdvanceRoundCounters(flag) | The round update reaches its counter step. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `flag` | input | int | 3 | 0..3 | Argument. gm_RunRoundUpdate passes 3 (gm_RunRoundUpdate:127) and 2 (gm_RunRoundUpdate:165). Mask 1 enables the faith law step, so 3 runs it and 2 skips it. |
| `batch` | internal | int | 0 | 0..80 | g_6f1b98, commands queued since the last flush of the command queue. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_AdvanceRoundCounters` | C source | RELOC | GOLDTL `0x004fd280` | [`gm_AdvanceRoundCounters.c`](../../../../src/Develop/DieGildeAddOn/game/gm_AdvanceRoundCounters.c) |

## Sub-machines

- [Faith law tick](faith-law-tick.md): gm_ApplyFaithLaw enforces law 2, the law on religion, every fourth game year. With a state religion every adult townsman of the wrong faith is reported for a crime. With free choice of faith, townspeople of low piety switch faith at random.

## Notes

- The five history arrays (GoldTL 0x0099f6a0, 0x0099f6e4, 0x0099f728, 0x0099f76c, 0x0099f7b0; the C names g_91b580 and so on are placeholders) hold 17 yearly tax totals each, the newest at the end. During the year the tax functions add to the newest entry when bit 2 of their flag is set: law 9 gm_CollectCityTaxOffers (0x004fc6ea), law 0x0a gm_ApplySteuerLaw0aToSlots (0x004fc7ea), law 0x0d gm_CalcLaw0x0dTaxSlot (0x004fc92d), law 0x0c gm_CalcLaw0x0cTaxSlot (0x004fca51), law 0x0b gm_ApplyLaw0x0bTaxSlot (0x004fcb3d). d2_ShowTaxStatistics (0x004fc490) lists the first array by round, and ls_SaveCityStatsAndCrimeGrid and ls_LoadStatsAndCrimeGrid store them. Building field +0x4d sums the money taken by crimes and fights credited to that building: ransom (gm_HandleLoesegeld:99), robbery (he_RunAngriff:165), burglary (he_RunEinbruch:356), pickpocketing (he_RunTaschendieb:231) and combat loot (d2_ShowCombatEndCutscene:196,388,501).
- The building scan at gm_AdvanceRoundCounters:43-59 fills two local arrays that are never read.

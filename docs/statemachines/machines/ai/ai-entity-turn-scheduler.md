# AI entity turn scheduler

Generated from [`data/ai/ai-entity-turn-scheduler.json`](../../data/ai/ai-entity-turn-scheduler.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md)

Spreads the computer players' decision turns over game time. Each game tick it converts the elapsed game minutes into a number of entity slots to visit (12.8 per minute, so all 768 slots in one hour) and continues round robin from the saved cursor. It runs between hour 6 and hour 22 only.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-entity-turn-scheduler)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 4 | 8 | `ai_NextTurnEntityIndex` |

Not yet reviewed by a second reader.

![AI entity turn scheduler](../../svg/ai/ai-entity-turn-scheduler.svg)

```mermaid
stateDiagram-v2
    state "Waiting for the next tick" as s0
    state "Time gate" as s1
    state "How many slots this tick?" as s2
    state "Visit slots" as s3
    [*] --> s0
    s0 --> s1: tick
    s1 --> s0: [minutes ≤ 0 || hour ＞ 0x16 || hour ＜ 6]
    s1 --> s0: [new_day]
    s1 --> s2
    s2 --> s3: [minutes ＞ 0x3c]
    s2 --> s3: [carry5 + (minutes * 64) % 5 ≥ 5]
    s2 --> s3
    s3 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for the next tick |  | initial | Between ticks. The cursor and the fractional carry keep their values. |  |
| Time gate |  | choice | The computer players only think during the day and only when game time has advanced. |  |
| How many slots this tick? |  | choice | Elapsed minutes become a number of slots. A gap of more than an hour is capped at one full round. |  |
| Visit slots |  | choice | The scheduler walks the slots from the cursor. Each used slot gets its Meister objects repaired, possibly a decision turn, and possibly a step of wound healing. | [AI entity decision turn](ai-entity-turn.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for the next tick | tick |  | Time gate | A game tick arrives. The difficulty factors are refreshed from gm_DifficultyLevel on every call. | `visited = 0` | `gm_GetElapsedMinutes` | `ai_StepEntityTurns.c:60` |
| 1 | Time gate | automatic | `minutes <= 0 \|\| hour > 0x16 \|\| hour < 6` | Waiting for the next tick | No game time has passed, or it is night: nobody takes a turn. |  |  | `ai_StepEntityTurns.c:65` |
| 2 | Time gate | automatic | `new_day` | Waiting for the next tick | The saved timestamp is from an earlier day. It is set to now and the turns resume with the next tick. |  |  | `ai_StepEntityTurns.c:68` |
| 3 | Time gate | automatic |  | How many slots this tick? | Daytime and time has passed, so slots are scheduled. |  |  | `ai_StepEntityTurns.c:72` |
| 4 | How many slots this tick? | automatic | `minutes > 0x3c` | Visit slots | More than an hour has passed. One full round of 768 slots is run and the saved timestamp advances by only one hour, so the backlog is worked off over the following ticks. | `visited = 0x300` |  | `ai_StepEntityTurns.c:72` |
| 5 | How many slots this tick? | automatic | `carry5 + (minutes * 64) % 5 >= 5` | Visit slots | 12.8 slots per minute. The fractional rest has added up to a whole slot, which is visited now. | `visited = minutes * 64 / 5 + 1`<br>`carry5 = carry5 + (minutes * 64) % 5 - 5` |  | `ai_StepEntityTurns.c:79` |
| 6 | How many slots this tick? | automatic |  | Visit slots | 12.8 slots per minute. The fractional rest is carried to the next tick. | `visited = minutes * 64 / 5`<br>`carry5 = carry5 + (minutes * 64) % 5` |  | `ai_StepEntityTurns.c:78` |
| 7 | Visit slots | automatic |  | Waiting for the next tick | Every visited slot in use is processed and the cursor is saved for the next tick. An entity gets a decision turn only between hour 7 and 21, outside client mode flag 0x80, and for kinds other than 5 only when its id parity matches the hour. | `cursor = (cursor + visited) % 0x300` | `ai_RepairMeisterObjects` `ai_UpdateEntityTurn` `gm_IsLocalSimEntity` `cm_RequestChangeAttribute` | `ai_StepEntityTurns.c:86` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | ai_StepEntityTurns() | Called once per game tick from cm_ExAdvanceGameTick while ai_TickEnabled is set. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `minutes` | input | int | 5 | 0.. | gm_GetElapsedMinutes(ai_LastTurnTimestamp, now). |
| `hour` | input | int | 10 | 0..23 | Hour of gm_GameTime. |
| `new_day` | input | bool | 0 |  | ai_LastTurnTimestamp.unit_0 < now.unit_0: the saved timestamp is from an earlier time unit (day). |
| `cursor` | internal | int | 0 | 0..767 | ai_NextTurnEntityIndex: next entity slot to visit. |
| `carry5` | internal | int | 0 | 0..4 | ai_TurnCarryAccumulator in fifths: fractional slots carried to the next tick. |
| `visited` | output | int | 0 |  | Number of entity slots visited by this call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StepEntityTurns` | C source | RELOC | GOLDTL `0x0047da10` | [`ai_StepEntityTurns.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StepEntityTurns.c) |
| `ai_UpdateEntityTurn` | C source | RELOC | GOLDTL `0x0047d810` | [`ai_UpdateEntityTurn.c`](../../../../src/Develop/DieGildeAddOn/game/ai_UpdateEntityTurn.c) |

## Sub-machines

- [AI entity decision turn](ai-entity-turn.md): One decision turn of a computer-run entity. It hires a Meister (workshop manager) for every own workshop that lacks one, updates the feud target, builds the action candidates, selects a method and runs it when the method changed or is flagged as repeatable.

## Notes

- The wrap test at ai_StepEntityTurns.c:107 (cursor == 0x300) can never be true because the cursor is reduced modulo 0x300 in the loop. The hour increment and carry reset behind it are dead code.
- After each visit an entity simulated here whose field +0x24 is not 0, or any entity with flag bits 0x3000 at +0x1cc, gets a change of -x + (int)(0.89 x) on +0x24 (ai_StepEntityTurns.c:95..101), so the field loses 11% of its value per visit. The C struct calls it gold, but +0x24 is an integer health modifier: gm_AgeAndUpdateEntity (RELOC, gm_AgeAndUpdateEntity.c:242) adds it to the health value +0x1c and the character dies when the sum reaches 0; combat sets it to -(health) - 20 or 10 - health (cut_unit_defeat_and_pickup.c:67, 71), revival and the death cutscene reset it to 0, and a miracle halves negative values (gm_ApplyMiracleEffect.c:100, NEAR_MATCHING C body). The step is the slow healing of wounds.
- The debug strings 'Player count: ...' and 'Next Player: %i' are formatted into a local buffer and not shown.
- ai_DifficultyFactor = gm_DifficultyLevel and ai_DifficultyRate = gm_DifficultyLevel * 0.0625 + 0.5 are written on every call, also at night.

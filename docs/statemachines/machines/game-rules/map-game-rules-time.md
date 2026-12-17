# Rounds, time and weather

Generated from [`data/game-rules/map-game-rules-time.json`](../../data/game-rules/map-game-rules-time.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md)

Rounds, time and weather: the 10 machines of this part of the game and what activates them. A game minute, day or round passes, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-game-rules-time)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 11 | 20 |  |

![Rounds, time and weather](../../svg/game-rules/map-game-rules-time.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Rules waiting" as s0
    state "Ambient animal slot" as s1
    state "Daily weather roll" as s2
    state "Game clock advance" as s3
    state "Interior ambience track" as s4
    state "Outdoor ambient sound" as s5
    state "Player turn begin sequence" as s6
    state "Random turn event dispatcher" as s7
    state "Round change update" as s8
    state "Shift hour latch" as s9
    state "Timed special object expiry" as s10
    [*] --> s0
    s0 --> s1: to-ambient-animal-slot
    s1 --> s0: done
    s0 --> s2: to-weather-day
    s2 --> s0: done
    s0 --> s3: to-game-clock-advance
    s3 --> s0: done
    s0 --> s4: to-interior-ambient-track
    s4 --> s0: done
    s0 --> s5: to-ambient-audio
    s5 --> s0: done
    s0 --> s6: to-player-turn-begin
    s6 --> s0: done
    s0 --> s7: to-entity-turn-event-dispatch
    s7 --> s0: done
    s0 --> s8: to-round-update
    s8 --> s0: done
    s0 --> s9: to-worker-hour-latch
    s9 --> s0: done
    s0 --> s10: to-timed-object-expiry
    s10 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Rules waiting |  | initial | No rule is being applied. The world waits for a tick, a round end or an order. |  |
| Ambient animal slot |  | normal | Life of one of the 32 decorative animals in the city view (dogs, cats, cows, sheep, other livestock, birds). gm_UpdateAmbientAnimals spawns at most one animal every 350 ticks and updates one slot per call in rotation. | [Ambient animal slot](ambient-animal-slot.md) |
| Daily weather roll |  | normal | Once per game day gm_UpdateWeatherAndSky rolls the weather for the active town: the season decides between rain weather and snow, 24 hourly strengths are drawn from the weather chance of the town, and the rain, snow and sky effects are rebuilt to match. | [Daily weather roll](weather-day.md) |
| Game clock advance |  | normal | gm_AdvanceGameClock is the timer callback that moves the game time forward during a round. It stops adding time once the clock reaches hour 23, which holds the day at its end until the round update starts a new one. | [Game clock advance](game-clock-advance.md) |
| Interior ambience track |  | normal | While the player is inside a building gm_UpdateAmbientAudio keeps one looping ambience track: tavern noise in the Wirtshaus guest room, a scriptorium track in room 0xf7, workshop noise in production buildings. | [Interior ambience track](interior-ambient-track.md) |
| Outdoor ambient sound |  | normal | gm_UpdateAmbientAudio runs every frame. In the city view it plays season dependent one shot sounds (birds, dog barks, horses, chickens) on random timers and keeps a cricket loop running, quieter the higher the camera is. | [Outdoor ambient sound](ambient-audio.md) |
| Player turn begin sequence |  | normal | gm_BeginPlayerTurn runs once when a new round starts for the local player. It fades out, syncs with the host, makes sure the standing round actions exist, shows the round scroll, settles event costs, queues random events and resets per round NPC data. | [Player turn begin sequence](player-turn-begin.md) |
| Random turn event dispatcher |  | normal | Routes one random turn event (Zufallsereignis) for an entity to one of 69 handlers. gm_SendRandomTurnEvents queues the events as action 0x42 packets and gm_DispatchEntityMessage runs the handler when the action fires. | [Random turn event dispatcher](entity-turn-event-dispatch.md) |
| Round change update |  | normal | gm_RunRoundUpdate runs once when a round (game year turn) ends: it clears the per round flags of all 768 characters, shows the round start form, and on the host runs the yearly passes (buildings, ageing, taxes, offices, titles, economy, disasters, immigrants) before the next round begins. | [Round change update](round-update.md) |
| Shift hour latch |  | normal | gm_UpdateWorkerArrival acts once per character at 7:00, 12:00 and 18:00. Bit 0x1000 of the character flags at +0x1b4 remembers that the hour was handled; any other hour clears it. | [Shift hour latch](worker-hour-latch.md) |
| Timed special object expiry |  | normal | Special objects with a duration (potions, scents, protective items in use) carry a minute counter. gm_TickStampedItems visits 32 character slots per call, subtracts the elapsed game minutes and, when the time is up, switches the object off, tells the player and removes it. | [Timed special object expiry](timed-object-expiry.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Rules waiting | to-ambient-animal-slot |  | Ambient animal slot | A game minute, day or round passes. |  |  |  |
| 1 | Ambient animal slot | done |  | Rules waiting | Ambient animal slot has finished its step and control returns to the caller. |  |  |  |
| 2 | Rules waiting | to-weather-day |  | Daily weather roll | A game minute, day or round passes. |  |  |  |
| 3 | Daily weather roll | done |  | Rules waiting | Daily weather roll has finished its step and control returns to the caller. |  |  |  |
| 4 | Rules waiting | to-game-clock-advance |  | Game clock advance | A game minute, day or round passes. |  |  |  |
| 5 | Game clock advance | done |  | Rules waiting | Game clock advance has finished its step and control returns to the caller. |  |  |  |
| 6 | Rules waiting | to-interior-ambient-track |  | Interior ambience track | A game minute, day or round passes. |  |  |  |
| 7 | Interior ambience track | done |  | Rules waiting | Interior ambience track has finished its step and control returns to the caller. |  |  |  |
| 8 | Rules waiting | to-ambient-audio |  | Outdoor ambient sound | A game minute, day or round passes. |  |  |  |
| 9 | Outdoor ambient sound | done |  | Rules waiting | Outdoor ambient sound has finished its step and control returns to the caller. |  |  |  |
| 10 | Rules waiting | to-player-turn-begin |  | Player turn begin sequence | A game minute, day or round passes. |  |  |  |
| 11 | Player turn begin sequence | done |  | Rules waiting | Player turn begin sequence has finished its step and control returns to the caller. |  |  |  |
| 12 | Rules waiting | to-entity-turn-event-dispatch |  | Random turn event dispatcher | A game minute, day or round passes. |  |  |  |
| 13 | Random turn event dispatcher | done |  | Rules waiting | Random turn event dispatcher has finished its step and control returns to the caller. |  |  |  |
| 14 | Rules waiting | to-round-update |  | Round change update | A game minute, day or round passes. |  |  |  |
| 15 | Round change update | done |  | Rules waiting | Round change update has finished its step and control returns to the caller. |  |  |  |
| 16 | Rules waiting | to-worker-hour-latch |  | Shift hour latch | A game minute, day or round passes. |  |  |  |
| 17 | Shift hour latch | done |  | Rules waiting | Shift hour latch has finished its step and control returns to the caller. |  |  |  |
| 18 | Rules waiting | to-timed-object-expiry |  | Timed special object expiry | A game minute, day or round passes. |  |  |  |
| 19 | Timed special object expiry | done |  | Rules waiting | Timed special object expiry has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-ambient-animal-slot` | Ambient animal slot | A game minute, day or round passes: Ambient animal slot. |
| `to-weather-day` | Daily weather roll | A game minute, day or round passes: Daily weather roll. |
| `to-game-clock-advance` | Game clock advance | A game minute, day or round passes: Game clock advance. |
| `to-interior-ambient-track` | Interior ambience track | A game minute, day or round passes: Interior ambience track. |
| `to-ambient-audio` | Outdoor ambient sound | A game minute, day or round passes: Outdoor ambient sound. |
| `to-player-turn-begin` | Player turn begin sequence | A game minute, day or round passes: Player turn begin sequence. |
| `to-entity-turn-event-dispatch` | Random turn event dispatcher | A game minute, day or round passes: Random turn event dispatcher. |
| `to-round-update` | Round change update | A game minute, day or round passes: Round change update. |
| `to-worker-hour-latch` | Shift hour latch | A game minute, day or round passes: Shift hour latch. |
| `to-timed-object-expiry` | Timed special object expiry | A game minute, day or round passes: Timed special object expiry. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UpdateAmbientAnimals` | C source | RELOC | GOLDTL `0x004bbd70` | [`gm_UpdateAmbientAnimals.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateAmbientAnimals.c) |
| `gm_UpdateWeatherAndSky` | C source | RELOC | GOLDTL `0x0052a3a0` | [`gm_UpdateWeatherAndSky.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateWeatherAndSky.c) |
| `gm_AdvanceGameClock` | C source | RELOC | GOLDTL `0x00538060` | [`gm_AdvanceGameClock.c`](../../../../src/Develop/DieGildeAddOn/game/gm_AdvanceGameClock.c) |
| `gm_UpdateAmbientAudio` | C source | RELOC | GOLDTL `0x004c16c0` | [`gm_UpdateAmbientAudio.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateAmbientAudio.c) |
| `gm_BeginPlayerTurn` | native disassembly | NEAR_MATCHING | GOLDTL `0x00540020` | [`gm_BeginPlayerTurn.c`](../../../../src/Develop/DieGildeAddOn/game/gm_BeginPlayerTurn.c) |
| `gm_DispatchEntityMessage` | C source | RELOC | GOLDTL `0x004bbbd0` | [`gm_entity_turn_events.c`](../../../../src/Develop/DieGildeAddOn/game/gm_entity_turn_events.c) |
| `gm_RunRoundUpdate` | C source | RELOC | GOLDTL `0x00543080` | [`gm_RunRoundUpdate.c`](../../../../src/Develop/DieGildeAddOn/game/gm_RunRoundUpdate.c) |
| `gm_UpdateWorkerArrival` | C source | RELOC | GOLDTL `0x004833a0` | [`gm_UpdateWorkerArrival.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateWorkerArrival.c) |
| `gm_TickStampedItems` | C source | RELOC | GOLDTL `0x005c6310` | [`gm_TickStampedItems.c`](../../../../src/Develop/DieGildeAddOn/game/gm_TickStampedItems.c) |

## Sub-machines

- [Ambient animal slot](ambient-animal-slot.md): Life of one of the 32 decorative animals in the city view (dogs, cats, cows, sheep, other livestock, birds). gm_UpdateAmbientAnimals spawns at most one animal every 350 ticks and updates one slot per call in rotation. An animal is marked for removal in winter or once it is old enough, and a marked animal is removed when it is not visible, in winter, or while more animals exist than the detail setting allows.
- [Daily weather roll](weather-day.md): Once per game day gm_UpdateWeatherAndSky rolls the weather for the active town: the season decides between rain weather and snow, 24 hourly strengths are drawn from the weather chance of the town, and the rain, snow and sky effects are rebuilt to match.
- [Game clock advance](game-clock-advance.md): gm_AdvanceGameClock is the timer callback that moves the game time forward during a round. It stops adding time once the clock reaches hour 23, which holds the day at its end until the round update starts a new one.
- [Interior ambience track](interior-ambient-track.md): While the player is inside a building gm_UpdateAmbientAudio keeps one looping ambience track: tavern noise in the Wirtshaus guest room, a scriptorium track in room 0xf7, workshop noise in production buildings. The volume follows the number of people in the room.
- [Outdoor ambient sound](ambient-audio.md): gm_UpdateAmbientAudio runs every frame. In the city view it plays season dependent one shot sounds (birds, dog barks, horses, chickens) on random timers and keeps a cricket loop running, quieter the higher the camera is. Rain, winter and interiors silence the loops.
- [Player turn begin sequence](player-turn-begin.md): gm_BeginPlayerTurn runs once when a new round starts for the local player. It fades out, syncs with the host, makes sure the standing round actions exist, shows the round scroll, settles event costs, queues random events and resets per round NPC data.
- [Random turn event dispatcher](entity-turn-event-dispatch.md): Routes one random turn event (Zufallsereignis) for an entity to one of 69 handlers. gm_SendRandomTurnEvents queues the events as action 0x42 packets and gm_DispatchEntityMessage runs the handler when the action fires.
- [Round change update](round-update.md): gm_RunRoundUpdate runs once when a round (game year turn) ends: it clears the per round flags of all 768 characters, shows the round start form, and on the host runs the yearly passes (buildings, ageing, taxes, offices, titles, economy, disasters, immigrants) before the next round begins.
- [Shift hour latch](worker-hour-latch.md): gm_UpdateWorkerArrival acts once per character at 7:00, 12:00 and 18:00. Bit 0x1000 of the character flags at +0x1b4 remembers that the hour was handled; any other hour clears it.
- [Timed special object expiry](timed-object-expiry.md): Special objects with a duration (potions, scents, protective items in use) carry a minute counter. gm_TickStampedItems visits 32 character slots per call, subtracts the elapsed game minutes and, when the time is up, switches the object off, tells the player and removes it.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

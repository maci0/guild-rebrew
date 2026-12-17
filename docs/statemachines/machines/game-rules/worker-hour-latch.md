# Shift hour latch

Generated from [`data/game-rules/worker-hour-latch.json`](../../data/game-rules/worker-hour-latch.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md)

gm_UpdateWorkerArrival acts once per character at 7:00, 12:00 and 18:00. Bit 0x1000 of the character flags at +0x1b4 remembers that the hour was handled; any other hour clears it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/worker-hour-latch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 5 | `entity + 0x1b4 & 0x1000` |

Reviewed: a second reader compared every transition with the code.

![Shift hour latch](../../svg/game-rules/worker-hour-latch.svg)

```mermaid
stateDiagram-v2
    state "Armed" as s0
    state "Handled this hour" as s1
    [*] --> s0
    s0 --> s1: update [(hour == 7 || hour == 12 || hour == 18) && serv…]
    s0 --> s1: update [hour == 7 || hour == 12 || hour == 18]
    s0 --> s0: update
    s1 --> s1: update [hour == 7 || hour == 12 || hour == 18]
    s1 --> s0: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Armed | `0` | initial | The next shift hour has not been handled yet. |  |
| Handled this hour | `4096` | normal | The shift hour was handled; further calls in the same hour do nothing. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Armed | update | `(hour == 7 \|\| hour == 12 \|\| hour == 18) && servant_found && lucky` | Handled this hour | At a shift hour the first churchyard helper of the same building is picked and, one time in four, its script flag is set to 0. What the helper then does is decided by its script and was not read here. | `latched = 1`<br>`triggers++` | `he_SetEntityScriptFlag` | `gm_UpdateWorkerArrival.c:51` |
| 1 | Armed | update | `hour == 7 \|\| hour == 12 \|\| hour == 18` | Handled this hour | A shift hour without an idle helper or without luck still sets the latch. | `latched = 1` |  | `gm_UpdateWorkerArrival.c:41` |
| 2 | Armed | update |  | Armed | No shift begins at this hour, so nobody is called. Shift hours are 7:00, 12:00 and 18:00. |  |  | `gm_UpdateWorkerArrival.c:35` |
| 3 | Handled this hour | update | `hour == 7 \|\| hour == 12 \|\| hour == 18` | Handled this hour | Same hour again: nothing happens. |  |  | `gm_UpdateWorkerArrival.c:38` |
| 4 | Handled this hour | update |  | Armed | The hour has passed and the latch is cleared for the next shift hour. | `latched = 0` |  | `gm_UpdateWorkerArrival.c:35` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | gm_UpdateWorkerArrival(entity) | Per character update. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hour` | input | int | 7 | 0..23 | Hour of the game clock. |
| `servant_found` | input | bool | 0 |  | A character linked to the same building at +0x16c (the workplace link, named home in the C), with role byte +0x165 equal to 0x1c, kind 0x14 (a churchyard helper, as seen in running games), mask 1 of +0x1b4 set (the helper is idling) and a character instance at +0x184 whose +0x2c holds the id of that building (see character-script-flag). |
| `lucky` | input | bool | 0 |  | gm_RandomFloat01() > 0.75. |
| `latched` | internal | bool | 0 |  | Bit 0x1000 is set. |
| `triggers` | output | int | 0 |  | Times he_SetEntityScriptFlag(found, 0) was called, putting an idling churchyard helper back to work (see character-script-flag). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UpdateWorkerArrival` | C source | RELOC | GOLDTL `0x004833a0` | [`gm_UpdateWorkerArrival.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateWorkerArrival.c) |

## Notes

- The function name is inferred. Kind 0x14 records are the churchyard helpers (seen in running games); they are aged like people but take no AI turns.

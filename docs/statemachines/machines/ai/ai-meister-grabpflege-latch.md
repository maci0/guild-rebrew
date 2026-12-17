# Meister grave care trigger (Grabpflege)

Generated from [`data/ai/ai-meister-grabpflege-latch.json`](../../data/ai/ai-meister-grabpflege-latch.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Meister production planning pass](ai-master-production.md) / [Graveyard Meister production pass](ai-plan-master-production.md)

Three times a day (hours 7, 12 and 18) every Meister (workshop manager) that ai_PlanMasterProduction reaches tries once to start grave care (Grabpflege, action 0x8d) in his building; only a building with object 0x1f8 and a grave slot below the threshold gets one. Mask 0x800 at entity+0x1b4 latches the hour so the attempt runs only once per trigger hour.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-meister-grabpflege-latch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 8 | `entity+0x1b4 bit 0x800` |

Reviewed: a second reader compared every transition with the code.

![Meister grave care trigger (Grabpflege)](../../svg/ai/ai-meister-grabpflege-latch.svg)

```mermaid
stateDiagram-v2
    state "Armed (bit 0x800 clear)" as s0
    state "Latched (bit 0x800 set)" as s1
    state "Try to start grave care" as s2
    [*] --> s0
    s0 --> s0: tick [hour != 7 && hour != 0xc && hour != 0x12]
    s1 --> s0: tick [hour != 7 && hour != 0xc && hour != 0x12]
    s1 --> s1: tick
    s0 --> s2: tick
    s2 --> s1: [care_active]
    s2 --> s1: [!slot_found]
    s2 --> s1: [!worker_found]
    s2 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Armed (bit 0x800 clear) | `0` | initial | No grave care was tried in the current trigger hour. The next call in hour 7, 12 or 18 will try once. |  |
| Latched (bit 0x800 set) | `0x800` | normal | Grave care was already tried in this trigger hour. Further calls do nothing until the hour changes. |  |
| Try to start grave care |  | choice | The Meister checks whether care is already running, picks the grave that needs it most and an employee to do it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Armed (bit 0x800 clear) | tick | `hour != 7 && hour != 0xc && hour != 0x12` | Armed (bit 0x800 clear) | Outside the three care hours nothing happens and the latch stays clear. | `sent = 0` |  | `0x004831f0` |
| 1 | Latched (bit 0x800 set) | tick | `hour != 7 && hour != 0xc && hour != 0x12` | Armed (bit 0x800 clear) | The trigger hour is over, so the latch is cleared for the next one. | `sent = 0` |  | `0x004831f0` |
| 2 | Latched (bit 0x800 set) | tick |  | Latched (bit 0x800 set) | Still the same trigger hour: the Meister does not try again. | `sent = 0` |  | `0x004831f0` |
| 3 | Armed (bit 0x800 clear) | tick |  | Try to start grave care | A trigger hour has come. The latch is set before anything else, so the attempt happens once whatever its result. | `sent = 0` |  | `0x004831f0` |
| 4 | Try to start grave care | automatic | `care_active` | Latched (bit 0x800 set) | Grave care is already under way on this graveyard. |  | `he_StartHandlungSearch` | `0x004831f0` |
| 5 | Try to start grave care | automatic | `!slot_found` | Latched (bit 0x800 set) | No grave on the graveyard needs care. |  | `gv_FindLowestCostSlot` `gm_RandomMod` | `0x004831f0` |
| 6 | Try to start grave care | automatic | `!worker_found` | Latched (bit 0x800 set) | No employee of the graveyard is free to do the work. |  |  | `0x004831f0` |
| 7 | Try to start grave care | automatic |  | Latched (bit 0x800 set) | Action 0x8d is sent for the building owner with the grave slot and the chosen employee. | `sent = 1` | `gm_GetEntitySlotIndex` `cm_SendCopyEntityData` | `0x004831f0` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | ai_StartGrabpflege() | Called from ai_PlanMasterProduction for a Meister entity. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hour` | input | int | 7 | 0..23 | Low word of gm_GameTime.b (the hour). |
| `care_active` | input | bool | 0 |  | An action 0x8d already runs for the Meister's building. |
| `slot_found` | input | bool | 1 |  | gv_FindLowestCostSlot(building, gm_RandomMod(0x40)+0x80) returns a slot: the building is owned by neither nobody (0xffff) nor the city, holds object 0x1f8 (kind 6), and has a slot whose byte +0xc is below the threshold 0x80..0xbf; the slot with the lowest byte wins. |
| `worker_found` | input | bool | 1 |  | An employee of the building with a role, idle or in state 4 or 0x8c, whose third pointer at +0x17c names this building, exists. |
| `sent` | output | bool | 0 |  | 1 when the call sent action 0x8d. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartGrabpflege` | native disassembly | NEAR_MATCHING | GOLDTL `0x004831f0` | [`ai_StartGrabpflege.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartGrabpflege.c) |

## Notes

- GOLD, GOLDTL and GOLDDETL status is NEAR_MATCHING. The transitions were read from the GOLDTL decompile at 0x004831f0, which agrees with ai_StartGrabpflege.c:35..92.
- Despite its name this routine is not a method pick callback. Its only caller is ai_PlanMasterProduction.c:409.

# Meister product reset latch (bit 0x100)

Generated from [`data/ai/ai-meister-building-update-hour-latch.json`](../../data/ai/ai-meister-building-update-hour-latch.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Meister production planning pass](ai-master-production.md) / [Meister production pass, ordinary workshop (ai_UpdateMeisterBuilding)](ai-meister-building-update.md)

Bit 0x100 of the Meister flags at +0x1b4 makes a workshop Meister drop his remembered product (+0x1bc) exactly once when the clock reaches hour 8 and once at hour 13. In all other hours the bit is cleared. ai_StartMeisterProduction and ai_RunWorkshopMaster contain the same code.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-meister-building-update-hour-latch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 | `meister+0x1b4 bit 0x100` |

Reviewed: a second reader compared every transition with the code.

![Meister product reset latch (bit 0x100)](../../svg/ai/ai-meister-building-update-hour-latch.svg)

```mermaid
stateDiagram-v2
    state "Open (bit clear)" as s0
    state "Latched (bit set)" as s1
    [*] --> s0
    s0 --> s1: pass [hour == 8 || hour == 0xd]
    s0 --> s0: pass
    s1 --> s1: pass [hour == 8 || hour == 0xd]
    s1 --> s0: pass
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Open (bit clear) | `0` | initial | The clock is outside hours 8 and 13, or the first pass of such an hour has not happened yet. |  |
| Latched (bit set) | `0x100` | normal | The product was already reset in the current hour 8 or 13. Further passes in that hour keep the new choice. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Open (bit clear) | pass | `hour == 8 \|\| hour == 0xd` | Latched (bit set) | First pass in hour 8 or 13: the remembered product is set to 0 so that the Meister chooses afresh, twice a day. | `reset = 1` |  | `0x0047e270` |
| 1 | Open (bit clear) | pass |  | Open (bit clear) | An ordinary hour: nothing is reset. | `reset = 0` |  | `0x0047e270` |
| 2 | Latched (bit set) | pass | `hour == 8 \|\| hour == 0xd` | Latched (bit set) | Still the same reset hour: the product chosen after the reset is kept if it can be made. | `reset = 0` |  | `0x0047e270` |
| 3 | Latched (bit set) | pass |  | Open (bit clear) | The reset hour is over and the bit is cleared for the next one. | `reset = 0` |  | `0x0047e270` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `pass` | production pass | One call of the production pass for this Meister. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hour` | input | int | 9 | 0..23 | gm_GameTimeHour. |
| `reset` | output | bool | 0 |  | 1 when this pass cleared the remembered product. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_UpdateMeisterBuilding` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0047e270` | [`ai_UpdateMeisterBuilding.c`](../../../../src/Develop/DieGildeAddOn/game/ai_UpdateMeisterBuilding.c) |
| `ai_StartMeisterProduction` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0047ebc0` | [`ai_StartMeisterProduction.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartMeisterProduction.c) |
| `ai_RunWorkshopMaster` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00483f20` | [`ai_RunWorkshopMaster.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunWorkshopMaster.c) |

## Notes

- Read from the GOLDTL decompile: ai_UpdateMeisterBuilding 0x0047e270, ai_StartMeisterProduction 0x0047ebc0, ai_RunWorkshopMaster 0x00483f20. The C sources agree.
- The same bit is used by the graveyard pass, documented by the other part of this slice as ai-plan-master-hour-latch.
- Bit 0x800 of the same flag word is the grave care latch (ai-meister-grabpflege-latch).

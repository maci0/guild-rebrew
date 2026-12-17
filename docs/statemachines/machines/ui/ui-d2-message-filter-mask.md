# Message filter mask bits

Generated from [`data/ui/ui-d2-message-filter-mask.json`](../../data/ui/ui-d2-message-filter-mask.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Nine independent bits in main_MessageFilterMask, one per message type id 0x605 to 0x60d. The message filter dialog writes them and message code tests them to decide whether a message of that type is shown.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-message-filter-mask)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 4 | `main_MessageFilterMask` |

Not yet reviewed by a second reader.

![Message filter mask bits](../../svg/ui/ui-d2-message-filter-mask.svg)

```mermaid
stateDiagram-v2
    state "Mask at rest" as s0
    state "Write one bit" as s1
    [*] --> s0
    s0 --> s1: set
    s1 --> s0: [id ≥ 0x605 && id ≤ 0x60d]
    s1 --> s0
    s0 --> s0: test
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Mask at rest |  | initial | The mask keeps its bits between calls. |  |
| Write one bit |  | choice | The bit for the given id is being set or cleared. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Mask at rest | set |  | Write one bit | The dialog reports one check box state for a message type. |  |  | `d2_ToggleMessageFilterFlag.c:6` |
| 1 | Write one bit | automatic | `id >= 0x605 && id <= 0x60d` | Mask at rest | The id is one of the nine known types: its bit is set when the box is ticked and cleared otherwise. | `mask = on ? (mask \| (1 << (id - 0x605))) : (mask & ~(1 << (id - 0x605)))` |  | `d2_ToggleMessageFilterFlag.c:7` |
| 2 | Write one bit | automatic |  | Mask at rest | The id is none of the nine message types that can be filtered, so no setting changes. |  |  | `d2_ToggleMessageFilterFlag.c:79` |
| 3 | Mask at rest | test |  | Mask at rest | The bit of the id is reported. Ids outside the range report 0. | `ret = (id >= 0x605 && id <= 0x60d) ? ((mask >> (id - 0x605)) & 1) : 0` |  | `d2_TestTutorialFlag.c:8` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `set` | d2_ToggleMessageFilterFlag(id, on) | The filter dialog stores one check box. |
| `test` | d2_TestTutorialFlag(id) | Code asks whether the bit of a message type is set. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `id` | input | int | 1541 | 1541..1549 | Message type id, 0x605 to 0x60d. |
| `on` | input | bool | 1 |  | Requested value of the bit. |
| `mask` | output | int | 0 |  | main_MessageFilterMask. Bit n belongs to id 0x605 + n. |
| `ret` | output | bool | 0 |  | Result of the last test: 1 when the bit of the id is set. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ToggleMessageFilterFlag` | C source | RELOC | GOLDTL `0x0057df50` | [`d2_ToggleMessageFilterFlag.c`](../../../../src/Develop/Units/d2.v1/d2_ToggleMessageFilterFlag.c) |
| `d2_TestTutorialFlag` | C source | RELOC | GOLD `0x00575900` | [`d2_TestTutorialFlag.c`](../../../../src/Develop/Units/d2.v1/d2_TestTutorialFlag.c) |

## Notes

- d2_TestTutorialFlag exists only in the GOLD list (0x00575900) and reads g_6f263c, the GOLD address of the same mask. The name is the project's; the function is the reader of the filter bits.
- The nine message types by their senders in the recovered C (all pass the id to he_MessageBoxQuickjump or a similar message call): 0x605 law changes (he_NotifyLawChange); 0x606 warehouse extension finished (he_RunLagerErweitern), building upgrade (he_RunUpgradeDummy); 0x607 house construction (gm_HandleHausbau, he_RunSetGebUpgrade); 0x608 transport arrival (he_RunTransport, he_TransportStadtStadt, he_StepTransportCart); 0x609 carrier transport steps (he_StepTransportCarrier, he_StepTransportEntry); 0x60a accidents and aging of persons (he_HandleAccidentOutcome, gm_AgeAndUpdateEntity); 0x60b building repair and upgrade messages used instead of 0x5f6 or 0x606 when the building owner has bit 0 of entity byte +0x1b4 set (he_RunGebaeudeReparieren, he_RunSetGebUpgrade, he_RunLagerErweitern, he_RunUpgradeDummy, gm_TryAutoUpgradeBuildingSlots); 0x60c worker hiring (he_RunHireWorkerJob); 0x60d production messages used instead of 0x5f1 under the same owner bit (he_RunProduktion). The check box texts are in ui-d2-message-filter-dialog.

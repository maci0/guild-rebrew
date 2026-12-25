# Message filter mask bits

Generated from [`data/ui/ui-d2-message-filter-mask.json`](../../data/ui/ui-d2-message-filter-mask.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Nine independent bits in main_MessageFilterMask, one per message type id 0x605 to 0x60d. The mask is read from the ini file ([Game] message_filter_mask) at start, the message filter dialog writes single bits, and message code tests them to decide whether a message of that type is shown.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-message-filter-mask)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 7 | `main_MessageFilterMask` |

Reviewed: a second reader compared every transition with the code.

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
    s0 --> s0: load
    s0 --> s0: set-mask
    s0 --> s0: test-mask
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Mask at rest |  | initial | The mask keeps its bits between calls. |  |
| Write one bit |  | choice | The bit for the given id is being set or cleared. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Mask at rest | set |  | Write one bit | The dialog reports one check box state for a message type. |  |  | `d2_ToggleMessageFilterFlag.c:7` |
| 1 | Write one bit | automatic | `id >= 0x605 && id <= 0x60d` | Mask at rest | The id is one of the nine known types: its bit is set when the box is ticked and cleared otherwise. | `mask = on ? (mask \| (1 << (id - 0x605))) : (mask & ~(1 << (id - 0x605)))` |  | `d2_ToggleMessageFilterFlag.c:8` |
| 2 | Write one bit | automatic |  | Mask at rest | The id is none of the nine message types that can be filtered, so no setting changes. |  |  | `d2_ToggleMessageFilterFlag.c:80` |
| 3 | Mask at rest | test |  | Mask at rest | The bit of the id is reported. Ids outside the range report 0. | `ret = (id >= 0x605 && id <= 0x60d) ? ((mask >> (id - 0x605)) & 1) : 0` |  | `d2_IsPrivilegeMessageEnabled.c:9` |
| 4 | Mask at rest | load |  | Mask at rest | The saved filter settings replace the whole mask, 0 (no type set) when the ini has no entry. | `mask = ini_value` |  | `main_LoadMessageFilterMask.c:14` |
| 5 | Mask at rest | set-mask |  | Mask at rest | A raw group of bits is set or cleared without the id mapping. | `mask = on ? (mask \| bits) : (mask & ~bits)` |  | `io_SetMessageFilterMask.c:5` |
| 6 | Mask at rest | test-mask |  | Mask at rest | The masked bits are returned (the model keeps only whether any is set). | `ret = (mask & bits) != 0` |  | `io_TestMessageFilterMask.c:5` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `set` | d2_ToggleMessageFilterFlag(id, on) | The filter dialog stores one check box. |
| `test` | d2_IsPrivilegeMessageEnabled(id) (GOLD: d2_IsPrivilegeMessageEnabled) | Code asks whether the bit of a message type is set. |
| `load` | main_LoadMessageFilterMask(ini_path) | The ini path is stored and the whole mask is read from the ini file. |
| `set-mask` | io_SetMessageFilterMask(bits, on) | Code sets or clears a raw group of bits. |
| `test-mask` | io_TestMessageFilterMask(bits) | Code asks which of a raw group of bits are set. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `id` | input | int | 1541 | 1541..1549 | Message type id, 0x605 to 0x60d. |
| `on` | input | bool | 1 |  | Requested value of the bit. |
| `bits` | input | int | 0 |  | Raw mask argument of io_SetMessageFilterMask and io_TestMessageFilterMask (not an id). |
| `ini_value` | input | int | 0 |  | Integer read from [Game] message_filter_mask of the game ini by GetPrivateProfileIntA, 0 when the key is missing. |
| `mask` | output | int | 0 |  | main_MessageFilterMask. Bit n belongs to id 0x605 + n. |
| `ret` | output | bool | 0 |  | Result of the last test: 1 when the bit of the id is set. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ToggleMessageFilterFlag` | C source | RELOC | GOLDTL `0x0057df50` | [`d2_ToggleMessageFilterFlag.c`](../../../../src/Develop/Units/d2.v1/d2_ToggleMessageFilterFlag.c) |
| `d2_IsPrivilegeMessageEnabled` | C source | RELOC | GOLDTL `0x0057de80` | [`d2_IsPrivilegeMessageEnabled.c`](../../../../src/Develop/Units/d2.v1/d2_IsPrivilegeMessageEnabled.c) |
| `d2_IsPrivilegeMessageEnabled` | C source | RELOC | GOLD `0x00575900` | [`d2_IsPrivilegeMessageEnabled.c`](../../../../src/Develop/Units/d2.v1/d2_IsPrivilegeMessageEnabled.c) |
| `main_LoadMessageFilterMask` | C source | RELOC | GOLDTL `0x0057ddc0` | [`main_LoadMessageFilterMask.c`](../../../../src/Develop/DieGildeAddOn/game/main_LoadMessageFilterMask.c) |
| `io_SetMessageFilterMask` | C source | RELOC | GOLDTL `0x0057de50` | [`io_SetMessageFilterMask.c`](../../../../src/Develop/DieGildeAddOn/game/io_SetMessageFilterMask.c) |
| `io_TestMessageFilterMask` | C source | RELOC | GOLDTL `0x0057de40` | [`io_TestMessageFilterMask.c`](../../../../src/Develop/DieGildeAddOn/game/io_TestMessageFilterMask.c) |

## Notes

- The id reader is d2_IsPrivilegeMessageEnabled in GOLDTL (0x0057de80) and GOLDDETL (0x00563c70); GOLD has the same body as d2_IsPrivilegeMessageEnabled (0x00575900), reading g_6f263c, the GOLD address of the mask. io_SaveMessageFilterMask (GOLDTL 0x0057de00) writes the mask back to the ini file.
- The nine message types by their senders in the recovered C (all pass the id to he_MessageBoxQuickjump or a similar message call): 0x605 law changes (he_NotifyLawChange); 0x606 warehouse extension finished (he_RunLagerErweitern), building upgrade (he_RunUpgradeDummy); 0x607 house construction (gm_HandleHausbau, he_RunSetGebUpgrade); 0x608 transport arrival (he_RunTransport, he_TransportStadtStadt, he_StepTransportCart); 0x609 carrier transport steps (he_StepTransportCarrier, he_StepTransportEntry); 0x60a accidents and aging of persons (he_HandleAccidentOutcome, gm_AgeAndUpdateEntity); 0x60b building repair and upgrade messages used instead of 0x5f6 or 0x606 when the building owner has bit 0 of entity byte +0x1b4 set (he_RunGebaeudeReparieren, he_RunSetGebUpgrade, he_RunLagerErweitern, he_RunUpgradeDummy, gm_TryAutoUpgradeBuildingSlots); 0x60c worker hiring (he_RunHireWorkerJob); 0x60d production messages used instead of 0x5f1 under the same owner bit (he_RunProduktion). The check box texts are in ui-d2-message-filter-dialog.

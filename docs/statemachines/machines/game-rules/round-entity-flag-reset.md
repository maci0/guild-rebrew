# Per round character flag reset

Generated from [`data/game-rules/round-entity-flag-reset.json`](../../data/game-rules/round-entity-flag-reset.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md) / [Round change update](round-update.md)

At each round change gm_RunRoundUpdate masks two flag words of every character. The cleared bits are once per round latches: a privilege or action sets its bit when used and can be used again after the round change.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/round-entity-flag-reset)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 3 (Component) | 2 | 6 | `entity + 0x1c8, entity + 0x1cc` |

Reviewed: a second reader compared every transition with the code.

![Per round character flag reset](../../svg/game-rules/round-entity-flag-reset.svg)

```mermaid
stateDiagram-v2
    state "Latches clear" as s0
    state "Some latch set" as s1
    [*] --> s0
    s0 --> s1: use-verhoer
    s1 --> s1: use-verhoer
    s0 --> s1: use-slot-upgrade
    s1 --> s1: use-slot-upgrade
    s1 --> s0: round-change
    s0 --> s0: round-change
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Latches clear |  | initial | The character has not used any once per round action in this round. |  |
| Some latch set |  | normal | At least one once per round bit is set, so the matching privilege or action refuses a second use this round. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Latches clear | use-verhoer |  | Some latch set | The interrogation privilege is marked as used for this round. | `flags_1cc \|= 0x40000` | `cm_RequestChangeBits` | `gm_HandleVerhoer.c:87` |
| 1 | Some latch set | use-verhoer |  | Some latch set | Another latch was already set; the Verhoer bit is added. | `flags_1cc \|= 0x40000` | `cm_RequestChangeBits` | `gm_HandleVerhoer.c:87` |
| 2 | Latches clear | use-slot-upgrade |  | Some latch set | An AI dynasty bought building slots and may not do so again this round. | `flags_1c8 \|= 8` |  | `gm_TryAutoUpgradeBuildingSlots.c:138` |
| 3 | Some latch set | use-slot-upgrade |  | Some latch set | Another latch was already set; the slot upgrade bit is added. | `flags_1c8 \|= 8` |  | `gm_TryAutoUpgradeBuildingSlots.c:138` |
| 4 | Some latch set | round-change |  | Latches clear | The round change clears every per round bit and keeps the permanent ones. | `flags_1c8 &= 0xe0874703`<br>`flags_1cc &= 0x3d31ffc7` |  | `gm_RunRoundUpdate.c:110` |
| 5 | Latches clear | round-change |  | Latches clear | Nothing was latched; the masks still run. | `flags_1c8 &= 0xe0874703`<br>`flags_1cc &= 0x3d31ffc7` |  | `gm_RunRoundUpdate.c:111` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `use-verhoer` | Verhoer ordered | gm_HandleVerhoer requests mask 0x40000 of +0x1cc after an office holder ordered a Verhoer (interrogation). |
| `use-slot-upgrade` | AI slot upgrade bought | gm_TryAutoUpgradeBuildingSlots sets mask 8 of +0x1c8 after an AI dynasty paid for more building slots. |
| `round-change` | gm_RunRoundUpdate reset loop | The round ends and the reset loop reaches this character. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `flags_1c8` | internal | int | 0 |  | Flag word at character +0x1c8. The round mask keeps 0xe0874703. |
| `flags_1cc` | internal | int | 0 |  | Flag word at character +0x1cc (entity_flags). The round mask keeps 0x3d31ffc7. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_RunRoundUpdate` | C source | RELOC | GOLDTL `0x00543080` | [`gm_RunRoundUpdate.c`](../../../../src/Develop/DieGildeAddOn/game/gm_RunRoundUpdate.c) |
| `gm_HandleVerhoer` | C source | RELOC | GOLDTL `0x005dafd0` | [`gm_HandleVerhoer.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleVerhoer.c) |
| `gm_TryAutoUpgradeBuildingSlots` | C source | RELOC | GOLDTL `0x00487970` | [`gm_TryAutoUpgradeBuildingSlots.c`](../../../../src/Develop/DieGildeAddOn/game/gm_TryAutoUpgradeBuildingSlots.c) |

## Notes

- Bits of +0x1c8 cleared by the mask: 0x1f78b8fc. Bits of +0x1cc cleared: 0xc2ce0038.
- Setters of the cleared bits found as literal cm_RequestChangeBits(id, 0x1c8 or 0x1cc, 4, bit, 0) calls. +0x1c8: 0x8 gm_TryAutoUpgradeBuildingSlots, 0x40 d2_ShowMedicusDialog, 0x80 d2_ShowExpelWorkerDialog, 0x800 he_HandleAccidentOutcome and he_RunDailyRoutine (which also clears 0x1000; GoldTL 0x00567b78, 0x00567d32), 0x1000 gm_SimulatePoliticians, 0x8000 gm_HandleDrainTargetAP, 0x80000 and 0x100000 d2_ShowGesetzDialog (law kind 1 and 2, tested by gm_HandlePrimaryLawPrivilege and gm_HandleSecondaryLawPrivilege), 0x200000 d2_ShowAbsetzenDialog, 0x400000 d2_RunUnterschlagungDialog (tested by gm_HandleUnterschlagungPrivilege), 0x1000000 ai_RunChangeProfession and ai_RunBetriebBauen, 0x2000000 ai_RunStammtisch, 0x4000000 gm_ExecZunftPreismanipulation, 0x8000000 gm_ExecZunftAufruhr and gm_ApplyZunftUprising, 0x10000000 amt_HandleOfficeAction and amt_ExecuteOfficeAction. +0x1cc: 0x8 ai_RunBlutrache, 0x10 ai_RunVerfluchen, 0x20 ai_RunEhrerbietung, 0x20000 d2_ShowSchneidereiPlauschDialog, 0x40000 gm_HandleVerhoer, 0x80000 amt_ApplyOfficeSupportEffect (tested by gm_HandleOfficeSupportPrivilege), 0x400000 gm_ObjSetEntityFlag0x400000, 0x800000 d2_RunSeanceAction, 0x2000000 ai_RunDunkleEcke, 0x40000000 ai_RunAlchemistryItems. No literal setter was found for 0x4, 0x10, 0x20, 0x2000 of +0x1c8 or for 0x80000000 of +0x1cc.
- Bits 0x100 (blackmails somebody) and 0x200 (is being blackmailed) of +0x1c8, tested by the action privileges, and 0x40000 of +0x1c8 survive the mask.

# Used marks of the guild privileges

Generated from [`data/offices/amt-zunft-privilege-used-flags.json`](../../data/offices/amt-zunft-privilege-used-flags.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md) / [Guild master privileges (three tiers)](amt-zunft-privileges.md)

Three bits in the character dword at +0x1c8 record that a guild privilege was used. Each execution function sets its bit through a change bits command and the matching check refuses while the bit is set.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-zunft-privilege-used-flags)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 4 | `entity dword +0x1c8, bits 0x4000000, 0x8000000, 0x10000000` |

Reviewed: a second reader compared every transition with the code.

![Used marks of the guild privileges](../../svg/offices/amt-zunft-privilege-used-flags.svg)

```mermaid
stateDiagram-v2
    state "No privilege used" as s0
    state "At least one privilege used" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: use-tier1
    any_state --> s1: use-tier2
    any_state --> s1: use-tier3
    any_state --> s0: round-change
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No privilege used | `0` | initial | All three privileges pass the used test. |  |
| At least one privilege used |  | normal | The check of each marked tier returns -1 and its menu entry is blocked. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | use-tier1 |  | At least one privilege used | Price manipulation is marked as used for this character. | `bits \|= 0x4000000` | `cm_RequestChangeBits` | `gm_ExecZunftPreismanipulation:111` |
| 1 | any state | use-tier2 |  | At least one privilege used | The unrest privilege is marked as used for this character. | `bits \|= 0x8000000` | `cm_RequestChangeBits` | `gm_ExecZunftAufruhr:51` |
| 2 | any state | use-tier3 |  | At least one privilege used | The office intrigue is marked as used, even when the attempt failed. | `bits \|= 0x10000000` | `cm_RequestChangeBits` | `amt_HandleOfficeAction:43` |
| 3 | any state | round-change |  | No privilege used | The round change ANDs +0x1c8 of every character with 0xe0874703, which clears all three marks, so each privilege can be used once per round (round-entity-flag-reset). | `bits = 0` |  | `gm_RunRoundUpdate:21` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `use-tier1` | gm_ExecZunftPreismanipulation() succeeds | Price manipulation changed at least one market price. |
| `use-tier2` | gm_ExecZunftAufruhr() succeeds | The unrest was paid and carried out. |
| `use-tier3` | amt_HandleOfficeAction() runs | The office intrigue was attempted, with or without success. |
| `round-change` | gm_RunRoundUpdate() | The round change masks the flag words of all 768 characters. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `bits` | internal | int | 0 |  | Bits 0x4000000, 0x8000000 and 0x10000000 of the dword at +0x1c8. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_ExecZunftPreismanipulation` | C source | RELOC | GOLDTL `0x004eb3e0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `gm_ExecZunftAufruhr` | C source | RELOC | GOLDTL `0x004eb780` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_HandleOfficeAction` | C source | RELOC | GOLDTL `0x004eba60` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `gm_CheckZunftPreismanipulation` | C source | EXACT | GOLDTL `0x004eb220` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `gm_RunRoundUpdate` | C source | RELOC | GOLDTL `0x00543080` | [`gm_RunRoundUpdate.c`](../../../../src/Develop/DieGildeAddOn/game/gm_RunRoundUpdate.c) |

## Notes

- The bits are cleared at every round change: gm_RunRoundUpdate ANDs +0x1c8 of all characters with 0xe0874703 (gm_RunRoundUpdate:21, GoldTL 0x005430c3), a mask without 0x4000000, 0x8000000 and 0x10000000. The source search missed it because the mask is written as the kept bits.
- Other bits of +0x1c8 belong to other features (0x40000 marriage, 0x400 duel, 0x4000 citizenship) and are not part of this machine.

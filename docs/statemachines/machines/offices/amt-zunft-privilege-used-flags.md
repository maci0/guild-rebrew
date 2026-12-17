# Used marks of the guild privileges

Generated from [`data/offices/amt-zunft-privilege-used-flags.json`](../../data/offices/amt-zunft-privilege-used-flags.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md) / [Guild master privileges (three tiers)](amt-zunft-privileges.md)

Three bits in the character dword at +0x1c8 record that a guild privilege was used. Each execution function sets its bit through a change bits command and the matching check refuses while the bit is set.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-zunft-privilege-used-flags)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 3 | `entity dword +0x1c8, bits 0x4000000, 0x8000000, 0x10000000` |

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
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No privilege used | `0` | initial | All three privileges pass the used test. |  |
| At least one privilege used |  | normal | The check of each marked tier returns -1 and its menu entry is blocked. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | use-tier1 |  | At least one privilege used | Price manipulation is marked as used for this character. | `bits \|= 0x4000000` | `cm_RequestChangeBits` | `aemter.c:4605` |
| 1 | any state | use-tier2 |  | At least one privilege used | The unrest privilege is marked as used for this character. | `bits \|= 0x8000000` | `cm_RequestChangeBits` | `aemter.c:4683` |
| 2 | any state | use-tier3 |  | At least one privilege used | The office intrigue is marked as used, even when the attempt failed. | `bits \|= 0x10000000` | `cm_RequestChangeBits` | `aemter.c:4764` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `use-tier1` | gm_ExecZunftPreismanipulation() succeeds | Price manipulation changed at least one market price. |
| `use-tier2` | gm_ExecZunftAufruhr() succeeds | The unrest was paid and carried out. |
| `use-tier3` | amt_HandleOfficeAction() runs | The office intrigue was attempted, with or without success. |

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

## Notes

- The code that clears these bits was not found. A search of the sources for a change bits command or mask with these values on +0x1c8 found only the three setters. The reset period is unknown.
- Other bits of +0x1c8 belong to other features (0x40000 marriage, 0x400 duel, 0x4000 citizenship) and are not part of this machine.

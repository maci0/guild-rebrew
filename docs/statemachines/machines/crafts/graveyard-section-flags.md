# Graveyard section activation

Generated from [`data/crafts/graveyard-section-flags.json`](../../data/crafts/graveyard-section-flags.json). Do not edit.

[Atlas](../../README.md) / [crafts](README.md) / [All systems of the game](../app/game-systems.md) / [Crafts overview](crafts-overview.md) / [Graveyard (Friedhof) plot upkeep pass](graveyard-round-update.md) / [Grave plot tenancy and condition](graveyard-plot-lifecycle.md)

A graveyard record has four section active bytes (+0x18 to +0x1b) for plot types 0 to 3. gv_ActivateSection opens sections 1 to 3. A plot command is only accepted when gv_CheckSlotActive finds the section of its plot type allocated and active.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/graveyard-section-flags)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 4 | 12 | `graveyard record +0x19, +0x1a, +0x1b` |

Reviewed: a second reader compared every transition with the code.

![Graveyard section activation](../../svg/crafts/graveyard-section-flags.svg)

```mermaid
stateDiagram-v2
    state "Only section 0" as s0
    state "Section 1 open" as s1
    state "Sections 1 and 2 open" as s2
    state "Sections 1 to 3 open" as s3
    [*] --> s0
    s0 --> s1: activate-1 [f1]
    s0 --> s2: activate-2 [f2 && level ≥ 2]
    s1 --> s2: activate-2 [f2 && level ≥ 2]
    s0 --> s3: activate-3 [f3 && level ≥ 3]
    s1 --> s3: activate-3 [f3 && level ≥ 3]
    s2 --> s3: activate-3 [f3 && level ≥ 3]
    s0 --> s0: activate-1
    s0 --> s0: activate-2
    s1 --> s1: activate-2
    s0 --> s0: activate-3
    s1 --> s1: activate-3
    s2 --> s2: activate-3
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Only section 0 |  | initial | Only the basic plots can be used. |  |
| Section 1 open |  | normal | Plots of type 1 accept commands. |  |
| Sections 1 and 2 open |  | normal | Plots of types 1 and 2 accept commands. |  |
| Sections 1 to 3 open |  | normal | All plot types accept commands. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Only section 0 | activate-1 | `f1` | Section 1 open | The first extra section is opened. Its field must exist. | `s1 = 1`<br>`ret = 0` |  | `gv_ActivateSection:51` |
| 1 | Only section 0 | activate-2 | `f2 && level >= 2` | Sections 1 and 2 open | Opening section 2 also opens section 1. The graveyard must be at level 2 or higher. | `s1 = 1`<br>`s2 = 1`<br>`ret = 0` |  | `gv_ActivateSection:40` |
| 2 | Section 1 open | activate-2 | `f2 && level >= 2` | Sections 1 and 2 open | Section 2 is opened in addition to section 1. | `s1 = 1`<br>`s2 = 1`<br>`ret = 0` |  | `gv_ActivateSection:40` |
| 3 | Only section 0 | activate-3 | `f3 && level >= 3` | Sections 1 to 3 open | Opening section 3 opens all three extra sections. The graveyard must be at level 3. | `s1 = 1`<br>`s2 = 1`<br>`s3 = 1`<br>`ret = 0` |  | `gv_ActivateSection:30` |
| 4 | Section 1 open | activate-3 | `f3 && level >= 3` | Sections 1 to 3 open | Section 3 is opened and section 2 with it. | `s1 = 1`<br>`s2 = 1`<br>`s3 = 1`<br>`ret = 0` |  | `gv_ActivateSection:30` |
| 5 | Sections 1 and 2 open | activate-3 | `f3 && level >= 3` | Sections 1 to 3 open | The last section of the graveyard opens, so plots of every type can be used. | `s1 = 1`<br>`s2 = 1`<br>`s3 = 1`<br>`ret = 0` |  | `gv_ActivateSection:30` |
| 6 | Only section 0 | activate-1 |  | Only section 0 | Section 1 has no field yet, so it cannot be opened. | `ret = -7` |  | `gv_ActivateSection:49` |
| 7 | Only section 0 | activate-2 |  | Only section 0 | Section 2 has no field or the graveyard level is below 2. | `ret = -7` |  | `gv_ActivateSection:45` |
| 8 | Section 1 open | activate-2 |  | Section 1 open | Section 2 has no field or the graveyard level is below 2. | `ret = -7` |  | `gv_ActivateSection:45` |
| 9 | Only section 0 | activate-3 |  | Only section 0 | Section 3 has no field or the graveyard level is below 3. | `ret = -7` |  | `gv_ActivateSection:35` |
| 10 | Section 1 open | activate-3 |  | Section 1 open | Section 3 has no field or the graveyard level is below 3. | `ret = -7` |  | `gv_ActivateSection:35` |
| 11 | Sections 1 and 2 open | activate-3 |  | Sections 1 and 2 open | Section 3 has no field or the graveyard level is below 3. | `ret = -7` |  | `gv_ActivateSection:35` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `activate-1` | gv_ActivateSection(type 1) | The first extra section of the graveyard (plot type 1) is opened. |
| `activate-2` | gv_ActivateSection(type 2) | The second extra section of the graveyard (plot type 2) is opened. |
| `activate-3` | gv_ActivateSection(type 3) | The third extra section of the graveyard (plot type 3) is opened. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `level` | input | int | 3 | 0..3 | Record dword +4, compared with the section number (the graveyard's upgrade level, inferred). |
| `f1` | input | bool | 1 |  | Field of section 1 is allocated (+0xc). |
| `f2` | input | bool | 1 |  | Field of section 2 is allocated (+0x10). |
| `f3` | input | bool | 1 |  | Field of section 3 is allocated (+0x14). |
| `s1` | output | bool | 0 |  | The first extra section of the graveyard (plot type 1) is open; byte +0x19. |
| `s2` | output | bool | 0 |  | The second extra section of the graveyard (plot type 2) is open; byte +0x1a. |
| `s3` | output | bool | 0 |  | The third extra section of the graveyard (plot type 3) is open; byte +0x1b. |
| `ret` | output | int | 0 |  | Result of the command: 0 accepted, -7 refused. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gv_ActivateSection` | C source | RELOC | GOLDTL `0x004f2c00` | [`friedhof_logic.c`](../../../../src/Develop/DieGildeAddOn/game/friedhof_logic.c) |
| `gv_CheckSlotActive` | C source | EXACT | GOLDTL `0x004f15d0` | [`friedhof_logic.c`](../../../../src/Develop/DieGildeAddOn/game/friedhof_logic.c) |

## Notes

- The handler never clears a flag. Repeated activation of an open section writes the same bytes again; those self loops are omitted.
- A type other than 1, 2 or 3 returns -8. The other error codes are those of graveyard-plot-lifecycle.
- gv_AllocGraveyardField (gv_AllocGraveyardField:49, GOLDTL 0x004f1d20, RELOC; SERVER EXACT) sets the section 0 byte (+0x18) to 1 and +0x19..+0x1b to 0 when the graveyard record is allocated, so section 0 is always open. gv_UpgradeField (both copies, SERVER.gv_UpgradeField:159, gv_UpgradeField:127) copies the four bytes into the new record when the graveyard is enlarged.
- Line references point to the client copy of gv_ActivateSection (GOLDTL 0x004f2c00); the SERVER copy precedes it in the file.

# Grave plot tenancy and condition

Generated from [`data/crafts/graveyard-plot-lifecycle.json`](../../data/crafts/graveyard-plot-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [crafts](README.md) / [All systems of the game](../app/game-systems.md) / [Crafts overview](crafts-overview.md) / [Graveyard (Friedhof) plot upkeep pass](graveyard-round-update.md)

A grave plot entry of a graveyard (Friedhof, building category 0x1d) has a holder id (+4, -1 for none), a paid-until time (+0xa) and a condition byte (+0xc, 0 to 255). The three slot command handlers in friedhof_logic.c change them: set holder, extend time and update condition.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/graveyard-plot-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 11 | `plot entry +4 (holder id)` |

Reviewed: a second reader compared every transition with the code.

![Grave plot tenancy and condition](../../svg/crafts/graveyard-plot-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "-1 No holder" as s0
    state "Held" as s1
    [*] --> s0
    s0 --> s1: set-holder [valid]
    s1 --> s1: set-holder [valid]
    s1 --> s0: clear-holder [valid]
    s0 --> s0: clear-holder [valid]
    s1 --> s1: extend [valid]
    s0 --> s0: extend [valid]
    s1 --> s1: condition [valid]
    s0 --> s0: condition [valid]
    s0 --> s1: rent [valid]
    s1 --> s1: bury [valid && same_family]
    s1 --> s1: bury
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| -1 No holder | `-1` | initial | The plot can be rented. |  |
| Held |  | normal | A character or dynasty holds the plot. The upkeep pass checks its rent and condition. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | -1 No holder | set-holder | `valid` | Held | The plot gets a holder. The holder's id and a word copied from the holder's record (+0x50) are stored in the plot. |  |  | `friedhof_logic.c:1458` |
| 1 | Held | set-holder | `valid` | Held | The plot passes to another holder. |  |  | `friedhof_logic.c:1458` |
| 2 | Held | clear-holder | `valid` | -1 No holder | The plot is released: holder id -1 and holder word 0xffff. The upkeep pass does this for abandoned empty plots and for holders who cannot pay. |  |  | `friedhof_logic.c:1458` |
| 3 | -1 No holder | clear-holder | `valid` | -1 No holder | Releasing a free plot changes nothing. |  |  | `friedhof_logic.c:1458` |
| 4 | Held | extend | `valid` | Held | The paid-until time moves forward. When the command carries a price, the character named in the command (not necessarily the holder) pays it in the town's currency and the graveyard owner receives the share gv_GraveOwnerShare[plot type] of it. | `paid_until += duration`<br>`paid = cost` | `gm_SubObjectNoKill` `gm_AddObjekt` | `friedhof_logic.c:1318` |
| 5 | -1 No holder | extend | `valid` | -1 No holder | The handler does not test for a holder; it needs the paying entity named in the command to exist. | `paid_until += duration`<br>`paid = cost` |  | `friedhof_logic.c:1318` |
| 6 | Held | condition | `valid` | Held | The condition changes by the signed amount and is kept within 0 and 255. Negative amounts are the decay from the upkeep pass. | `condition = min(255, max(0, condition + delta))` |  | `friedhof_logic.c:1642` |
| 7 | -1 No holder | condition | `valid` | -1 No holder | An unrented plot also decays or is cared for. | `condition = min(255, max(0, condition + delta))` |  | `friedhof_logic.c:1642` |
| 8 | -1 No holder | rent | `valid` | Held | The first free plot of the section (gv_IsGraveSlotFree) gets the renter's id and word +0x50, a paid-until year of now plus the term, condition 255 and empty burial records. A price above 0 is taken from the renter and the share gv_GraveOwnerShare[plot type] goes to the graveyard owner, who is told when he is a human player and not the renter. Plot types above 3 return -5, no free plot -7. | `paid_until = year + duration`<br>`condition = 255`<br>`paid = cost` | `FindSlotEntryFiltered` `gm_SubObjectNoKill` `gm_AddObjekt` `he_NotifyFriedhofEvent08` | `spiel_client_004f.c:62` |
| 9 | Held | bury | `valid && same_family` | Held | The dead person goes into the first empty burial record of the plot, or replaces the record with the oldest burial year (+0x40) when all are used. The record takes the id, both names, the 5 talent bytes, bytes +0x167, +0xd, +0x164, +9, the field +0x18c and the current year. |  |  | `friedhof_logic.c:1076` |
| 10 | Held | bury |  | Held | The checks fail or the plot belongs to another family (-7): nothing is stored. |  |  | `friedhof_logic.c:1054` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `set-holder` | gv_SetGraveHolder (holder id given) | Somebody rents the grave plot. |
| `clear-holder` | gv_SetGraveHolder (holder -1) | The grave plot is given back and can be rented again. |
| `extend` | gv_ExtendProductionTime | The tenancy of the plot is prolonged. |
| `condition` | gv_UpdateGraveCondition | Decay or care changes the plot's condition. |
| `rent` | gv_RentGravePlot | A character rents a free plot of a section (command from gv_RequestRentGrave). |
| `bury` | gv_BuryInGrave | A dead person is laid in a held plot. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `valid` | input | bool | 1 |  | The command passes the handler checks: graveyard with a private owner, category 0x1d, record present, section of the plot active, plot found. |
| `duration` | input | int | 10 | 0..1000 | Years by which the tenancy is set or prolonged (command word +0x11); plot word +0xa holds a year counter (gm_GameTime first dword, year minus 1400). |
| `cost` | input | int | 0 | 0.. | Price paid for the rent or extension by the character named in the command (command dword +0x13). Nothing is charged when it is 0 or less. |
| `delta` | input | int | -5 | -255..255 | Signed condition change of the update command. |
| `year` | input | int | 0 | 0.. | Current year counter (first dword of gm_GameTime, year minus 1400). |
| `same_family` | input | bool | 1 |  | The plot's word +8 (copied from the renter's record +0x50) equals word +0x50 of the person to be buried. |
| `paid_until` | output | int | 0 |  | Date up to which the rent of the plot is paid (plot word +0xa). |
| `condition` | output | int | 255 | 0..255 | How well kept the plot is, 0 to 255 (plot byte +0xc). |
| `paid` | output | int | 0 |  | Money taken from the holder by the last extend. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gv_SetGraveHolder` | C source | RELOC | GOLDTL `0x004f2a80` | [`friedhof_logic.c`](../../../../src/Develop/DieGildeAddOn/game/friedhof_logic.c) |
| `gv_ExtendProductionTime` | C source | RELOC | GOLDTL `0x004f2880` | [`friedhof_logic.c`](../../../../src/Develop/DieGildeAddOn/game/friedhof_logic.c) |
| `gv_UpdateGraveCondition` | C source | RELOC | GOLDTL `0x004f2d90` | [`friedhof_logic.c`](../../../../src/Develop/DieGildeAddOn/game/friedhof_logic.c) |
| `gv_CheckSlotActive` | C source | EXACT | GOLDTL `0x004f15d0` | [`friedhof_logic.c`](../../../../src/Develop/DieGildeAddOn/game/friedhof_logic.c) |
| `gv_UpdateGraveyardPlots` | native disassembly | NEAR_MATCHING | GOLDTL `0x004f3ef0` | [`gv_UpdateGraveyardPlots.c`](../../../../src/Develop/DieGildeAddOn/game/gv_UpdateGraveyardPlots.c) |

## Sub-machines

- [Graveyard section activation](graveyard-section-flags.md): A graveyard record has four section active bytes (+0x18 to +0x1b) for plot types 0 to 3. gv_ActivateSection opens sections 1 to 3. A plot command is only accepted when gv_CheckSlotActive finds the section of its plot type allocated and active.

## Notes

- Failed checks return -1 (no graveyard or city owned), -2 (not category 0x1d), -3 (no record), -4 (section inactive), -6 (entity in the command not found) or -7 (no such plot) and change nothing. The simulator ignores commands with valid == 0.
- friedhof_logic.c holds a SERVER and a client copy of gv_SetGraveHolder. The line references point to the client copy (GOLDTL 0x004f2a80).
- Renting and burial were read. gv_RentGravePlot (spiel_client_004f.c, GOLDTL 0x004f25a0, RELOC) is the rent event. gv_BuryInGrave is RELOC in all four clients; its GOLDTL native (0x004f2350..0x004f2536) was read and matches gv_BuryInGrave.c: the same return codes (0x004f23ca -2, 0x004f23dc -3, 0x004f23f8 -4, 0x004f2420 -6, 0x004f2526 -7, 0x004f2531 -1), the comparison of plot word +8 with the person's word +0x50 (0x004f2445), the pick of an empty or the oldest record (0x004f2463..0x004f2488) and the copies into it (0x004f248b..0x004f251c).

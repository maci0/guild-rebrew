# Grave plot tenancy and condition

Generated from [`data/crafts/graveyard-plot-lifecycle.json`](../../data/crafts/graveyard-plot-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [crafts](README.md) / [All systems of the game](../app/game-systems.md) / [Crafts overview](crafts-overview.md) / [Graveyard (Friedhof) plot upkeep pass](graveyard-round-update.md)

A grave plot entry of a graveyard (Friedhof, building category 0x1d) has a holder id (+4, -1 for none), a paid-until time (+0xa) and a condition byte (+0xc, 0 to 255). The three slot command handlers in friedhof_logic.c change them: set holder, extend time and update condition.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/graveyard-plot-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 8 | `plot entry +4 (holder id)` |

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
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| -1 No holder | `-1` | initial | The plot can be rented. |  |
| Held |  | normal | A character or dynasty holds the plot. The upkeep pass checks its rent and condition. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | -1 No holder | set-holder | `valid` | Held | The plot gets a holder. The holder's id and a word copied from the holder's record (+0x50) are stored in the plot. |  |  | `friedhof_logic.c:1363` |
| 1 | Held | set-holder | `valid` | Held | The plot passes to another holder. |  |  | `friedhof_logic.c:1363` |
| 2 | Held | clear-holder | `valid` | -1 No holder | The plot is released: holder id -1 and holder word 0xffff. The upkeep pass does this for abandoned empty plots and for holders who cannot pay. |  |  | `friedhof_logic.c:1363` |
| 3 | -1 No holder | clear-holder | `valid` | -1 No holder | Releasing a free plot changes nothing. |  |  | `friedhof_logic.c:1363` |
| 4 | Held | extend | `valid` | Held | The paid-until time moves forward. When the command carries a price the holder pays it in the town's currency and the graveyard owner receives the share gv_GraveOwnerShare[plot type] of it. | `paid_until += duration`<br>`paid = cost` | `gm_SubObjectNoKill` `gm_AddObjekt` | `friedhof_logic.c:1224` |
| 5 | -1 No holder | extend | `valid` | -1 No holder | The handler does not test for a holder; it needs the paying entity named in the command to exist. | `paid_until += duration`<br>`paid = cost` |  | `friedhof_logic.c:1224` |
| 6 | Held | condition | `valid` | Held | The condition changes by the signed amount and is kept within 0 and 255. Negative amounts are the decay from the upkeep pass. | `condition = min(255, max(0, condition + delta))` |  | `friedhof_logic.c:1545` |
| 7 | -1 No holder | condition | `valid` | -1 No holder | An unrented plot also decays or is cared for. | `condition = min(255, max(0, condition + delta))` |  | `friedhof_logic.c:1545` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `set-holder` | gv_SetGraveHolder (holder id given) | Somebody rents the grave plot. |
| `clear-holder` | gv_SetGraveHolder (holder -1) | The grave plot is given back and can be rented again. |
| `extend` | gv_ExtendProductionTime | The tenancy of the plot is prolonged. |
| `condition` | gv_UpdateGraveCondition | Decay or care changes the plot's condition. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `valid` | input | bool | 1 |  | The command passes the handler checks: graveyard with a private owner, category 0x1d, record present, section of the plot active, plot found. |
| `duration` | input | int | 10 | 0..1000 | Time by which the tenancy is prolonged. The unit was not established. |
| `cost` | input | int | 0 | 0.. | Price the tenant pays for the extension. |
| `delta` | input | int | -5 | -255..255 | Signed condition change of the update command. |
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
- How a plot is first rented (gv_RentGravePlot in spiel_client_004f.c) and how bodies are placed (gv_BuryInGrave, SIZE_MISMATCH) were not read.

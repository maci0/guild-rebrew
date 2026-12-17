# Guild level 2 action start

Generated from [`data/ui/ui-d2-zunft-level2-start.json`](../../data/ui/ui-d2-zunft-level2-start.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Public places and guild houses](map-ui-places.md)

Entry point of a Zunft (guild) action that needs a target building. amt_CanUpgradeBuildingTier2 decides whether the player may use it. If so the city map opens as a picker and the pick goes to d2_RunZunftLevel2Dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-zunft-level2-start)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 3 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Guild level 2 action start](../../svg/ui/ui-d2-zunft-level2-start.svg)

```mermaid
stateDiagram-v2
    state "Not started" as s0
    state "Permission check" as s1
    state "City map picker" as s2
    [*] --> s0
    s0 --> s1: start
    s1 --> s2: [can == 1]
    s1 --> s0: [can == -1]
    s1 --> s0
    s2 --> s0: picker-closed
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not started |  | initial | No picker is open. |  |
| Permission check |  | choice | The guild rule is evaluated. |  |
| City map picker |  | normal | The city map shows buildings owned by someone else (request kind 6, any size) whose category is in mask 0x007d4190 plus extra word 1; the title is the text at g_14aac9c. | [City scroll map dialog](ui-d2-city-scroll-map-dialog.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not started | start |  | Permission check | The action button was pressed. |  | `amt_CanUpgradeBuildingTier2` | `d2_StartZunftLevel2Action.c:31` |
| 1 | Permission check | automatic | `can == 1` | City map picker | The player may use the action, so the map picker opens. |  | `d2_RunCityScrollMapDialog` `d2_RunZunftLevel2Dialog` | `d2_StartZunftLevel2Action.c:67` |
| 2 | Permission check | automatic | `can == -1` | Not started | The check failed outright: the generic 'action failed' message is shown. |  | `d2_ShowModalMessageBox` | `d2_StartZunftLevel2Action.c:34` |
| 3 | Permission check | automatic |  | Not started | Another blocker applies. d2_CheckActionBlocker(player, 5) shows the matching message. |  | `d2_CheckActionBlocker` | `d2_StartZunftLevel2Action.c:37` |
| 4 | City map picker | picker-closed |  | Not started | Control returns to the caller. This entry point does not restore the HUD itself. |  |  | `d2_StartZunftLevel2Action.c:67` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | d2_StartZunftLevel2Action() | The player presses the guild action button. |
| `picker-closed` | city map returns | The map picker has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `can` | input | int | 1 | -1..1 | Result of amt_CanUpgradeBuildingTier2 for the local player: 1 allowed, -1 failed, other values blocked. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_StartZunftLevel2Action` | C source | RELOC | GOLDTL `0x005aa390` | [`d2_StartZunftLevel2Action.c`](../../../../src/Develop/Units/d2.v1/d2_StartZunftLevel2Action.c) |

## Findings

Native code differs from the recovered C source here.

- d2_StartZunftLevel2Action.c:64 stores the address of g_7d4190 at request +8; native code in all three editions (GOLDTL 0x005aa456) stores the immediate 0x7d4190, which gm_IsActionAllowedForEntity reads as a category mask. The C only matches while the symbol is placed at that address.

## Notes

- The follow up dialog is documented in ui-d2-zunft-level2-dialog.
- The request word +8 is the immediate 0x007d4190 in GOLDTL (0x005aa456), GOLDDETL (0x0058ef66) and GOLD (0x005a1126), a building category mask, not the address of a filter table. Read with the rule in ui-d2-target-select-launch (bit n = category n, +0xc = 1 adds category 0x20) it selects categories 4, 7, 8, 0xe, 0x10, 0x12, 0x13, 0x14, 0x15, 0x16 and 0x20.

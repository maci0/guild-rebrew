# World HUD chimney smoke phase

Generated from [`data/ui/ui-d2-world-hud-smoke-phase.json`](../../data/ui/ui-d2-world-hud-smoke-phase.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md) / [World HUD loop (town view)](ui-d2-world-hud-loop.md)

Local phase counter of the town view loop that switches building smoke scripts off outside opening hours and on inside them. It only advances; after one full day cycle it stays in phase 3.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-world-hud-smoke-phase)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 3 | `state (local of d2_RunWorldHudLoop)` |

Reviewed: a second reader compared every transition with the code.

![World HUD chimney smoke phase](../../svg/ui/ui-d2-world-hud-smoke-phase.svg)

```mermaid
stateDiagram-v2
    state "0 Initial" as s0
    state "1 Smoke stopped, waiting for opening" as s1
    state "2 Smoke running, waiting for closing" as s2
    state "3 Smoke stopped, final" as s3
    [*] --> s0
    s0 --> s1: frame [!open]
    s1 --> s2: frame [open]
    s2 --> s3: frame [!open]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Initial | `0` | initial | The town view was just entered; chimneys keep whatever smoke they had. |  |
| 1 Smoke stopped, waiting for opening | `1` | normal | It is outside opening hours: every building smoke script has been stopped and the loop waits for the opening hour. |  |
| 2 Smoke running, waiting for closing | `2` | normal | It is within opening hours: buildings smoke. |  |
| 3 Smoke stopped, final | `3` | normal | No branch handles 3; smoke is not restarted until the HUD loop is entered again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Initial | frame | `!open` | 1 Smoke stopped, waiting for opening | The hour is outside opening hours, so the smoke script of every building that has one is ended and its id cleared to -1. | `smoke = 0` | `gm_StartFilteredEntitySearch` `evt_FindScriptById` `evt_RequestScriptExit` | `d2_RunWorldHudLoop.c:126` |
| 1 | 1 Smoke stopped, waiting for opening | frame | `open` | 2 Smoke running, waiting for closing | Opening time has come, so gm_UpdateBuildingSmokeEffect runs for every building without a smoke script. | `smoke = 1` | `gm_StartFilteredEntitySearch` `gm_UpdateBuildingSmokeEffect` | `d2_RunWorldHudLoop.c:143` |
| 2 | 2 Smoke running, waiting for closing | frame | `!open` | 3 Smoke stopped, final | Closing time has come again and the smoke is switched off for good in this visit. | `smoke = 0` | `gm_StartFilteredEntitySearch` `evt_FindScriptById` `evt_RequestScriptExit` | `d2_RunWorldHudLoop.c:156` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | HUD frame | One frame of the town view. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `open` | input | bool | 0 |  | Game hour is at or after gm_BuildingOpenHours[season] and before gm_BuildingCloseHours[season]. The season is read once when the loop starts. |
| `smoke` | output | bool | 1 |  | Building smoke scripts are running. The searches use gm_StartFilteredEntitySearch(1, 6), filter tag 6 (any record), so every building record is visited, not one building type. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunWorldHudLoop` | C source | RELOC | GOLDTL `0x0059a340` | [`d2_RunWorldHudLoop.c`](../../../../src/Develop/Units/d2.v1/d2_RunWorldHudLoop.c) |

## Notes

- If the loop is entered during opening hours the counter stays at 0 until the first closing time, so the sequence seen is 0, 1, 2, 3.

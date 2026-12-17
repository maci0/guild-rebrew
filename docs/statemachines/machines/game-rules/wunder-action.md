# Wunder (miracle) action

Generated from [`data/game-rules/wunder-action.json`](../../data/game-rules/wunder-action.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Crimes, privileges and laws](map-game-rules-law.md) / [Privileg handler dispatch](privilege-dispatch.md) / [Office privilege handler with per round use flag](privilege-action-handler.md)

gm_HandleWunder lets a church office holder work a Wunder (miracle): it costs 4 action points (entity value +0x194) and applies one of six random miracle effects. AI persons do it at once, the local player confirms in a dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/wunder-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 4 | 10 |  |

![Wunder (miracle) action](../../svg/game-rules/wunder-action.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Who acts?" as s1
    state "Miracle dialog open" as s2
    state "Returned" as s3
    [*] --> s0
    s0 --> s1: run
    s3 --> s1: run
    s1 --> s3: [kind != 6 && kind != 7 && x194 ＜ 4]
    s1 --> s3: [kind != 6 && kind != 7]
    s1 --> s2: [kind == 6]
    s1 --> s3
    s2 --> s3: click-ok [blocker_ok]
    s2 --> s2: click-ok
    s2 --> s3: click-cancel
    s2 --> s3: right-click
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No miracle is being worked. |  |
| Who acts? |  | choice | AI persons act immediately; the local player gets a confirmation dialog; other human players are handled on their own machine. |  |
| Miracle dialog open |  | normal | The form privillegien\wunder is on screen and names the cost of 4 points. The game loop keeps running underneath it. |  |
| Returned |  | normal | The action ended with or without a miracle. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | run |  | Who acts? | The office holder invokes the miracle privilege. | `effect = -1`<br>`ret = 0` |  | `gm_HandleWunder.c:66` |
| 1 | Returned | run |  | Who acts? | The miracle privilege is invoked again. | `effect = -1`<br>`ret = 0` |  | `gm_HandleWunder.c:66` |
| 2 | Who acts? | automatic | `kind != 6 && kind != 7 && x194 < 4` | Returned | An AI person with fewer than 4 points cannot afford the miracle; 0x20 tells the AI planner it failed. | `ret = 0x20`<br>returns `0x20` |  | `gm_HandleWunder.c:73` |
| 3 | Who acts? | automatic | `kind != 6 && kind != 7` | Returned | An AI person pays 4 points and a random miracle effect is applied; 0x10 reports the action as carried out. | `x194 -= 4`<br>`effect = roll`<br>`ret = 0x10`<br>returns `0x10` | `cm_RequestModifyHealth` `gm_ApplyMiracleEffect` | `gm_HandleWunder.c:77` |
| 4 | Who acts? | automatic | `kind == 6` | Miracle dialog open | The local player is shown the miracle dialog with its cost. |  | `d2_LoadForm` `d2_SetForm` `io_AppendText` | `gm_HandleWunder.c:34` |
| 5 | Who acts? | automatic |  | Returned | For a remote human player (state 7) nothing happens on this machine. | `ret = 0`<br>returns `0` |  | `gm_HandleWunder.c:108` |
| 6 | Miracle dialog open | click-ok | `blocker_ok` | Returned | The player confirms and can afford it: 4 points are spent, a random miracle happens and the dialog closes. | `x194 -= 4`<br>`effect = roll`<br>`ret = 1`<br>returns `1` | `d2_CheckActionBlocker` `cm_RequestModifyHealth` `gm_ApplyMiracleEffect` `d2_DestroyForm` | `gm_HandleWunder.c:93` |
| 7 | Miracle dialog open | click-ok |  | Miracle dialog open | The player confirms but the action blocker refuses (not enough points); the dialog stays open. |  |  | `gm_HandleWunder.c:90` |
| 8 | Miracle dialog open | click-cancel |  | Returned | The player cancels; no points are spent. | `ret = 0`<br>returns `0` | `d2_DestroyForm` | `gm_HandleWunder.c:97` |
| 9 | Miracle dialog open | right-click |  | Returned | A right click dismisses the dialog without a miracle. | `ret = 0`<br>returns `0` | `d2_DestroyForm` | `gm_HandleWunder.c:101` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | gm_HandleWunder(entity) | The miracle privilege is activated. |
| `click-ok` | Dialog button 2 (0 in GOLD) | The player confirms the miracle. |
| `click-cancel` | Dialog button 1 | The player backs out of the miracle dialog. |
| `right-click` | Right mouse button released | The usual shortcut that closes a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 6 | 6 = local player, 7 = other human player | Entity state byte +2: who controls the person. |
| `x194` | internal | int | 8 | 0..64 | Action points of the character (+0x194). |
| `blocker_ok` | input | bool | 1 |  | d2_CheckActionBlocker(entity, 4) allows the action (the player can afford 4 points). |
| `roll` | input | int | 0 | 0..5 | gm_RandomMod(6): which of the six miracle effects happens. |
| `effect` | output | int | -1 |  | Effect index passed to gm_ApplyMiracleEffect, -1 if no miracle happened. |
| `ret` | output | int | 0 | 0 = nothing done, 1 = player confirmed, 16 = 0x10 AI done, 32 = 0x20 not enough points | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandleWunder` | C source | RELOC | GOLDTL `0x005d96d0` | [`gm_HandleWunder.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleWunder.c) |

## Notes

- The file holds two bodies. GOLD confirms on d2_DialogButtonAction 0, GoldTL and GOLDDETL on 2. Line references point at the non GOLD body.
- The source names the cost call cm_RequestModifyHealth, but the command changes the action points at +0x194, the same field the AI branch tests against 4.
- What the six miracle effects are is decided in gm_ApplyMiracleEffect, which was not read here.

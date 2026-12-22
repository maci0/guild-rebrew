# World HUD button dispatch

Generated from [`data/app/app-hud-button-dispatch.json`](../../data/app/app-hud-button-dispatch.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Frame loop body (main_RunFrameLoop)](app-frame-loop.md)

When a HUD control was activated (d2_DialogButtonAction != -1) the frame loop compares d2_CurrentElementId with the seven HUD button ids and opens the matching dialog. A player whose character is dead gets a status banner instead.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-hud-button-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 9 | 16 |  |

Reviewed: a second reader compared every transition with the code.

![World HUD button dispatch](../../svg/app/app-hud-button-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Waiting" as s0
    state "Privilegien (privileges)" as s1
    state "Player ranking" as s2
    state "Inventory" as s3
    state "Player statistics" as s4
    state "Message filter" as s5
    state "Stadtstatistik (town statistics)" as s6
    state "Stammbaum (family tree)" as s7
    state "Status banner 0x89 'You are about to die...'" as s8
    [*] --> s0
    s0 --> s1: button-action [alive && button == 1]
    s0 --> s2: button-action [alive && button == 2]
    s0 --> s3: button-action [alive && button == 3]
    s0 --> s4: button-action [alive && button == 4]
    s0 --> s5: button-action [alive && button == 5]
    s0 --> s6: button-action [alive && button == 6]
    s0 --> s7: button-action [alive && button == 7]
    s0 --> s8: button-action [!alive && button != 0 && button != 5]
    s1 --> s0: done
    s2 --> s0: done
    s3 --> s0: done
    s4 --> s0: done
    s5 --> s0: done
    s6 --> s0: done
    s7 --> s0: done
    s8 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting |  | initial | No HUD button is being handled. |  |
| Privilegien (privileges) |  | normal | d2_ShowPrivilegien |  |
| Player ranking |  | normal | d2_RunPlayerRankingDialog |  |
| Inventory |  | normal | d2_ShowInventoryDialog |  |
| Player statistics |  | normal | d2_OpenPlayerStats |  |
| Message filter |  | normal | d2_RunMessageFilterDialog |  |
| Stadtstatistik (town statistics) |  | normal | d2_RunStadtStatistikDialog |  |
| Stammbaum (family tree) |  | normal | d2_RunStammbaumDialog(player id, ..., 0, 0x657c7) |  |
| Status banner 0x89 'You are about to die...' |  | normal | A short status line tells the player that the character is dying, and no dialog opens. g_14a5544 is txt_TextEntries[0x89], 'You are about to die...' in the game's text data (key _ABOUT_TO_DIE). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting | button-action | `alive && button == 1` | Privilegien (privileges) | The player clicked the title button and sees the privileges of the current title. |  | `d2_ShowPrivilegien` | `main_RunFrameLoop.c:666` |
| 1 | Waiting | button-action | `alive && button == 2` | Player ranking | The player clicked the ranking button and sees how the dynasties compare. |  | `d2_RunPlayerRankingDialog` | `main_RunFrameLoop.c:686` |
| 2 | Waiting | button-action | `alive && button == 3` | Inventory | The player clicked the inventory button and sees the carried items. |  | `d2_ShowInventoryDialog` | `main_RunFrameLoop.c:689` |
| 3 | Waiting | button-action | `alive && button == 4` | Player statistics | The player clicked the statistics button and sees the own character's values. |  | `d2_OpenPlayerStats` | `main_RunFrameLoop.c:692` |
| 4 | Waiting | button-action | `alive && button == 5` | Message filter | The player clicked the filter button and chooses which messages are shown. |  | `d2_RunMessageFilterDialog` | `main_RunFrameLoop.c:695` |
| 5 | Waiting | button-action | `alive && button == 6` | Stadtstatistik (town statistics) | The player clicked the town button and sees the town statistics. |  | `d2_RunStadtStatistikDialog` | `main_RunFrameLoop.c:698` |
| 6 | Waiting | button-action | `alive && button == 7` | Stammbaum (family tree) | The player clicked the family tree button and sees the dynasty's ancestors and children. |  | `d2_RunStammbaumDialog` | `main_RunFrameLoop.c:702` |
| 7 | Waiting | button-action | `!alive && button != 0 && button != 5` | Status banner 0x89 'You are about to die...' | There is no local player slot (0xffff) or the player's character is dead or dying (byte +8 is 0), and one of the six other HUD buttons was clicked, so the banner appears. The message filter button is not in that list, so it does nothing. |  | `d2_ShowStatusBanner` | `main_RunFrameLoop.c:714` |
| 8 | Privilegien (privileges) | done |  | Waiting | The privileges dialog was closed. |  |  | `main_RunFrameLoop.c:667` |
| 9 | Player ranking | done |  | Waiting | The ranking dialog was closed. |  |  | `main_RunFrameLoop.c:687` |
| 10 | Inventory | done |  | Waiting | The inventory dialog was closed. |  |  | `main_RunFrameLoop.c:690` |
| 11 | Player statistics | done |  | Waiting | The statistics dialog was closed. |  |  | `main_RunFrameLoop.c:693` |
| 12 | Message filter | done |  | Waiting | The message filter dialog was closed. |  |  | `main_RunFrameLoop.c:696` |
| 13 | Stadtstatistik (town statistics) | done |  | Waiting | The town statistics dialog was closed. |  |  | `main_RunFrameLoop.c:699` |
| 14 | Stammbaum (family tree) | done |  | Waiting | The family tree dialog was closed. |  |  | `main_RunFrameLoop.c:703` |
| 15 | Status banner 0x89 'You are about to die...' | done |  | Waiting | The banner was shown; the frame continues. |  |  | `main_RunFrameLoop.c:717` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `button-action` | HUD control activated | The player clicked a control of the world HUD; its action number selects what opens. |
| `done` | Dialog returns | The dialog or action started by the button has returned to the HUD. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `button` | input | int | 1 | 0 = none, 1 = d2_HudPlayerTitleButtonId, 2 = d2_HudRankingButtonId, 3 = d2_HudInventoryButtonId, 4 = d2_HudPlayerStatsButtonId, 5 = d2_HudMsgFilterBtnId, 6 = d2_HudCityStatsButtonId, 7 = d2_HudFamilyTreeButtonId | Which HUD button id equals d2_CurrentElementId. |
| `alive` | input | bool | 1 |  | The local player slot is valid and its byte +8 is greater than 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_RunFrameLoop` | C source | RELOC | GOLDTL `0x005373e0` | [`main_RunFrameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunFrameLoop.c) |

## Notes

- The block runs only with flag 0x2000, without flag 0x100000, with a HUD theme loaded and at the base frame loop depth (line 526).

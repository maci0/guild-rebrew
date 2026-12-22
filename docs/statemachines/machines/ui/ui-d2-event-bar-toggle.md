# Event bar expand toggle

Generated from [`data/ui/ui-d2-event-bar-toggle.json`](../../data/ui/ui-d2-event-bar-toggle.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

The town HUD shows the action popup icons in a bar at the bottom right. With more than three icons a toggle button appears that expands the bar to the left so every icon is visible. d2_RefreshTownView keeps the expanded flag, relays the bar out when the icon count changes or the toggle is clicked, and draws an arrow sprite while expanded.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-event-bar-toggle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 6 | `d2_EventBarExpanded` |

Reviewed: a second reader compared every transition with the code.

![Event bar expand toggle](../../svg/ui/ui-d2-event-bar-toggle.svg)

```mermaid
stateDiagram-v2
    state "Collapsed" as s0
    state "Expanded" as s1
    [*] --> s0
    s0 --> s1: refresh [selected ≥ 0 && toggle_clicked]
    s1 --> s0: refresh [selected ≥ 0 && count ＞ 3 && toggle_clicked]
    s1 --> s0: refresh [selected ≥ 0 && count ≤ 3 && !toggle_clicked]
    s1 --> s1: refresh [selected ≥ 0 && count ≤ 3 && toggle_clicked]
    s1 --> s1: refresh [selected ≥ 0 && count ＞ 3 && !toggle_clicked]
    s0 --> s0: refresh [selected ≥ 0 && !toggle_clicked]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Collapsed | `0` | initial | The bar form sits at viewport width - 0x7d and the toggle button at width - 0xad; only the rightmost icons fit. |  |
| Expanded | `1` | normal | The bar form moves to width - count * 0x20 - 0x1d and the toggle button to width - count * 0x20 - 0x4d. Each refresh draws sprite 3 of the HUD theme set next to the bar. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Collapsed | refresh | `selected >= 0 && toggle_clicked` | Expanded | A click on the toggle flips the flag and relays the bar out to the left. | `last_count = count` | `d2_SetForm` `d2_PositionControl` `d2_SetClipRect` `d2_GetResourceData` `d2_DrawSpriteFromSet` | `0x00528e38` |
| 1 | Expanded | refresh | `selected >= 0 && count > 3 && toggle_clicked` | Collapsed | A second click collapses the bar back to its default position. | `last_count = count` | `d2_SetForm` `d2_PositionControl` | `0x00528e38` |
| 2 | Expanded | refresh | `selected >= 0 && count <= 3 && !toggle_clicked` | Collapsed | With three icons or fewer the toggle button is hidden and the flag is cleared. | `last_count = count` | `d2_SetSlotVisibility` | `0x00528e07` |
| 3 | Expanded | refresh | `selected >= 0 && count <= 3 && toggle_clicked` | Expanded | The flag is cleared for the small bar and then flipped back to 1 because the toggle click test runs afterwards, so a click in the same frame leaves the bar expanded. | `last_count = count` | `d2_SetClipRect` `d2_GetResourceData` `d2_DrawSpriteFromSet` | `0x00528e38` |
| 4 | Expanded | refresh | `selected >= 0 && count > 3 && !toggle_clicked` | Expanded | The bar stays expanded; the expanded layout is recomputed only when the icon count differs from last_count. | `last_count = count` | `d2_SetForm` `d2_PositionControl` `d2_SetClipRect` `d2_GetResourceData` `d2_DrawSpriteFromSet` | `0x00528e46` |
| 5 | Collapsed | refresh | `selected >= 0 && !toggle_clicked` | Collapsed | Without a click the bar stays collapsed; the toggle button is shown or hidden by count > 3 and the collapsed layout is reapplied only when the count changed. | `last_count = count` |  | `0x00528de8` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `refresh` | d2_RefreshTownView() | Per-frame refresh of the town HUD while the local player's slot kind is 6. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `selected` | input | int | 0 |  | d2_ActionPopupSelectedIndex; below 0 the whole event bar block is skipped for this frame. |
| `count` | input | int | 0 | 0.. | d2_ActionPopupCount: number of icons in the action popup bar. |
| `toggle_clicked` | input | bool | 0 |  | d2_DialogButtonAction != -1 and d2_CurrentElementId is d2_EventBarToggleButtonId: the toggle button was pressed this frame. |
| `last_count` | internal | int | 0 |  | d2_EventBarLastCount: icon count at the last refresh; a change forces a relayout. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RefreshTownView` | native disassembly | RELOC | GOLDTL `0x00527f60` | [`d2_RefreshTownView.c`](../../../../src/Develop/Units/d2.v1/d2_RefreshTownView.c) |

## Notes

- When selected < 0 the function returns before the event bar block (0x00528de2, d2_RefreshTownView.c:420), so neither the flag nor last_count changes.
- No other function reads or writes d2_EventBarExpanded or d2_EventBarLastCount.
- d2_RefreshTownView was SIZE_MISMATCH when this was read, so the transitions were read from native GOLDTL 0x00528ddb-0x00528fb8 (count limit 3 in edi from 0x0052802f). The C at d2_RefreshTownView.c:420-459 has the same logic; native stores last_count only on the relayout path (0x00528f41), where the C stores it on both paths, which gives the same value because the skip path requires an unchanged count.

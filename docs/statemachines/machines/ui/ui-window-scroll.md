# Window smooth scroll step

Generated from [`data/ui/ui-window-scroll.json`](../../data/ui/ui-window-scroll.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Each window has a pending scroll distance per axis. Every call moves the scroll offset by the window's step size toward the target, reduces the pending distance, clamps the vertical offset to 0..limit, and repositions the window's child controls by the offset change. Called from d2_DrawWindow and from list builders after they queue a scroll.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-window-scroll)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 14 | `d2_Windows[win].vx (window +0x260), d2_Windows[win].vy (window +0x264)` |

Reviewed: a second reader compared every transition with the code.

![Window smooth scroll step](../../svg/ui/ui-window-scroll.svg)

```mermaid
stateDiagram-v2
    state "At rest" as s0
    state "Scrolling" as s1
    state "Vertical axis" as s2
    state "Horizontal axis" as s3
    state "Move children" as s4
    state "Return" as s5
    [*] --> s0
    s0 --> s5: queue-scroll
    s1 --> s5: queue-scroll
    s0 --> s2: frame
    s1 --> s2: frame
    s2 --> s3: [pending ＜ 0]
    s2 --> s3: [pending ＞ 0]
    s2 --> s3
    s3 --> s4: [pendingH ＜ 0]
    s3 --> s4: [pendingH ＞ 0]
    s3 --> s4
    s4 --> s5: [off != prev || offH != prevH]
    s4 --> s5
    s5 --> s1: [pending != 0 || pendingH != 0]
    s5 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| At rest |  | initial | Both pending distances are 0. |  |
| Scrolling |  | normal | At least one pending distance is nonzero. |  |
| Vertical axis |  | choice | Sign test of the vertical pending distance at 0x0046c330. |  |
| Horizontal axis |  | choice | Sign test of the horizontal pending distance at 0x0046c3c0. |  |
| Move children |  | choice | Compare the offsets with the previous call at 0x0046c41c. |  |
| Return |  | choice | End of the call: pick the resting state from the pending distances. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | At rest | queue-scroll |  | Return | The player scrolls a list that stood still. | `pending += request`<br>`pendingH += requestH` |  | `0x0046ed00` |
| 1 | Scrolling | queue-scroll |  | Return | The player scrolls on while the list is still moving, so the distance adds up. | `pending += request`<br>`pendingH += requestH` |  | `0x0046ed00` |
| 2 | At rest | frame |  | Vertical axis | The window is updated while nothing scrolls. |  |  | `0x0046c310` |
| 3 | Scrolling | frame |  | Vertical axis | The window is updated while its content is on the move. |  |  | `0x0046c310` |
| 4 | Vertical axis | automatic | `pending < 0` | Horizontal axis | The content moves one step toward the start of the list and stops exactly at the target or at the first line. | `off -= step`<br>`pending += step`<br>`off += max(pending, 0)`<br>`pending = min(pending, 0)`<br>`pending = off < 0 ? 0 : pending`<br>`off = max(off, 0)` |  | `0x0046c334` |
| 5 | Vertical axis | automatic | `pending > 0` | Horizontal axis | The content moves one step toward the end of the list and stops exactly at the target or at the last line. | `off += step`<br>`pending -= step`<br>`off += min(pending, 0)`<br>`pending = max(pending, 0)`<br>`pending = off > limit ? 0 : pending`<br>`off = min(off, limit)` |  | `0x0046c376` |
| 6 | Vertical axis | automatic |  | Horizontal axis | The content does not move up or down. |  |  | `0x0046c374` |
| 7 | Horizontal axis | automatic | `pendingH < 0` | Move children | The content moves one step back sideways and stops at the target. | `offH -= step`<br>`pendingH += step`<br>`offH += max(pendingH, 0)`<br>`pendingH = min(pendingH, 0)` |  | `0x0046c3ca` |
| 8 | Horizontal axis | automatic | `pendingH > 0` | Move children | The content moves one step forward sideways. It can overshoot the target by less than one step and come back on the next call. | `offH += step`<br>`pendingH -= step` |  | `0x0046c3fe` |
| 9 | Horizontal axis | automatic |  | Move children | The content does not move sideways. |  |  | `0x0046c3fc` |
| 10 | Move children | automatic | `off != prev \|\| offH != prevH` | Return | The content moved, so every scrolling control of the window is shifted along. Frame and scroll buttons stay in place. Each moved control of kind 0x11 also gets +0x88 = 2 (redraw). | `relayouts++`<br>`prev = off`<br>`prevH = offH` | `d2_PositionControl` | `0x0046c43c` |
| 11 | Move children | automatic |  | Return | The content did not move, so no control is touched. | `prev = off`<br>`prevH = offH` |  | `0x0046c4b8` |
| 12 | Return | automatic | `pending != 0 \|\| pendingH != 0` | Scrolling | The target is not reached yet and the animation goes on. |  |  | `0x0046c4d3` |
| 13 | Return | automatic |  | At rest | The target is reached and the list stands still. |  |  | `0x0046c4d3` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `queue-scroll` | Caller queues a scroll | Code outside this function adds to the pending distances (wheel, scroll bar, list code). |
| `frame` | d2_UpdateWindowScroll(win) | The window is drawn or its list was rebuilt, so the scroll animation advances by one step. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `request` | input | int | 40 |  | Signed distance a caller adds to the pending vertical scroll (window +0x260). The writers are outside this function. |
| `requestH` | input | int | 0 |  | Signed distance a caller adds to the pending horizontal scroll (window +0x264). |
| `step` | input | int | 16 | 0..255 | Step size per call, unsigned byte at window +0x270. |
| `limit` | input | int | 200 |  | Largest vertical offset, window +0x254. |
| `pending` | internal | int | 0 |  | Window +0x260: vertical distance still to scroll. |
| `pendingH` | internal | int | 0 |  | Window +0x264: horizontal distance still to scroll. |
| `prev` | internal | int | 0 |  | Window +0x25c: vertical offset after the previous call. |
| `prevH` | internal | int | 0 |  | Window +0x26c: horizontal offset after the previous call. |
| `off` | output | int | 0 |  | Window +0x258: vertical scroll offset. Child controls are drawn at y - off. |
| `offH` | output | int | 0 |  | Window +0x268: horizontal scroll offset. |
| `relayouts` | output | int | 0 |  | Number of calls that moved the child controls. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateWindowScroll` | native disassembly | NEAR_MATCHING | GOLDTL `0x0046c310` | [`d2_UpdateWindowScroll.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateWindowScroll.c) |

## Notes

- The C body is NEAR_MATCHING in GOLDTL and GOLDDETL and SIZE_MISMATCH in GOLD. The transitions were read from the GOLDTL bytes at 0x0046c310 and agree with the C text. The C names the +0x258 pair x and the +0x268 pair y. The model names them by use: d2_PositionControl receives +0x268 as the X delta and +0x258 as the Y delta.
- With a positive horizontal distance that is not a multiple of the step, the pending value goes negative on the last step and the next call corrects it on the negative branch.
- Writers in GOLDTL (all RELOC): d2_ScrollWindow (0x0046ed00) adds the clamped step to +0x260 and the delta argument to +0x264. The limit +0x254 is set to the height by d2_CreateWindow for flag 0x200, raised by d2_AddWindowChild (0x00465eb0) to the bottom of a new child + 4, and reset to 0 with +0x258 by d2_ClearWindowChildren (0x0046f2c0). Only direct field stores in the sources were searched.
- GOLD (0x0046f830) adds a scroll bar sync before the relayout, checked in the GOLD listing at 0x0046f941 to 0x0046f9f5: when the bar control id at window +0x3b8 is not -1 it reads the bar value with d2_GetControlValue, sets the offset +0x248 to (limit - height) * (100 - value) * 0.01 when bit 0 of the bar's +0x88 byte is set, disables the bar with d2_ApplyElementEnabled(bar, 0) when limit < height, otherwise enables it when the window control's +0x38 is 0, and clamps the offset to 0. This matches the GOLD C text.

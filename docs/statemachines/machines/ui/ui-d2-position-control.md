# Control move by kind

Generated from [`data/ui/ui-d2-position-control.json`](../../data/ui/ui-d2-position-control.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Moves one UI control to a new position and clips it to the screen. What else must move depends on the control kind: an animation follows its control, a window drags all its children along, an input field record gets the new position.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-position-control)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 6 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Control move by kind](../../svg/ui/ui-d2-position-control.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "At rest" as s0
    state "Position and clip set" as s1
    state "Animation follows" as s2
    state "Window and children moved" as s3
    state "Input field follows" as s4
    state "Only the control moved" as s5
    [*] --> s0
    s0 --> s1: move
    s1 --> s2: [kind == 4]
    s1 --> s3: [kind == 0x40]
    s1 --> s4: [kind == 0x41]
    s1 --> s5
    s2 --> [*]
    s3 --> [*]
    s4 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| At rest |  | initial | The control sits at its old position. |  |
| Position and clip set |  | choice | The control has its new x and y. A window (kind 0x40) clips to its own rectangle, every other kind to the whole screen; when the control has a parent rectangle the clip is then cut to it and to the screen edges. |  |
| Animation follows |  | final | Kind 4: the animation slot of the control gets the same screen position, so the moving picture stays on its control. |  |
| Window and children moved |  | final | Kind 0x40: the window record moves and every child control is moved by the same offset through a recursive call. |  |
| Input field follows |  | final | Kind 0x41: the input field record gets the new x and the control's y. |  |
| Only the control moved |  | final | Other kinds have no attached record that needs a position. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | At rest | move |  | Position and clip set | The control gets its new position and its clip rectangle is recomputed from its kind and its parent rectangle. |  |  | `d2_PositionControl.c:68` |
| 1 | Position and clip set | automatic | `kind == 4` | Animation follows | The control shows an animation, so the animation slot is told where to draw. |  |  | `d2_PositionControl.c:69` |
| 2 | Position and clip set | automatic | `kind == 0x40` | Window and children moved | The control is a window frame. All controls inside it keep their place relative to the frame. |  | `d2_PositionControl` | `d2_PositionControl.c:73` |
| 3 | Position and clip set | automatic | `kind == 0x41` | Input field follows | The control is an edit field. Its field record is moved so text entry and drawing agree. |  |  | `d2_PositionControl.c:94` |
| 4 | Position and clip set | automatic |  | Only the control moved | A simple control such as a picture or label. Nothing else needs to move. |  |  | `d2_PositionControl.c:98` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `move` | d2_PositionControl(x, y, id) | A form is centered, scrolled or dragged and its controls must follow. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 1 | 4 = animation, 64 = 0x40 window, 65 = 0x41 input field | Control kind of the moved control. It decides what else has to move. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_PositionControl` | C source | RELOC | GOLDTL `0x00469c40` | [`d2_PositionControl.c`](../../../../src/Develop/Units/d2.v1/d2_PositionControl.c) |

## Notes

- d2_PositionControl: GOLD 0x0046cd90, GOLDDE 0x0046cda0, GOLDTL 0x00469c40 and GOLDDETL 0x0045d560.

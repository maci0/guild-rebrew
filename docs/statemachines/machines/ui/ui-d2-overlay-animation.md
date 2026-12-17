# Mouse overlay animation slot

Generated from [`data/ui/ui-d2-overlay-animation.json`](../../data/ui/ui-d2-overlay-animation.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Owns the single animation slot that follows the mouse. A nonzero resource id replaces the current overlay; 0 frees it and resets the cursor state id to 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-overlay-animation)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 6 | `d2_OverlayAnimSlotId` |

Reviewed: a second reader compared every transition with the code.

![Mouse overlay animation slot](../../svg/ui/ui-d2-overlay-animation.svg)

```mermaid
stateDiagram-v2
    state "No overlay (slot id -1)" as s0
    state "Overlay slot allocated" as s1
    [*] --> s0
    s0 --> s1: set
    s1 --> s1: set
    s1 --> s0: clear
    s0 --> s0: clear
    s0 --> s0: cursor
    s1 --> s1: cursor
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No overlay (slot id -1) | `-1` | initial | Nothing is attached to the mouse pointer. |  |
| Overlay slot allocated |  | normal | An animation slot created at the mouse position holds the resource picture. Every call found in the recovered C passes resource 0, so no caller that sets an overlay is known. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No overlay (slot id -1) | set |  | Overlay slot allocated | Game code attaches an animation to the mouse pointer. |  | `d2_GetResourceData` `d2_AllocAnimationSlot` | `d2_SetOverlayAnimation.c:18` |
| 1 | Overlay slot allocated | set |  | Overlay slot allocated | The old slot is cleared first. |  | `d2_ClearAnimationSlot` `d2_AllocAnimationSlot` | `d2_SetOverlayAnimation.c:14` |
| 2 | Overlay slot allocated | clear |  | No overlay (slot id -1) | The pointer animation is removed and the pointer returns to the normal cursor. | `cursor = 0` | `d2_ClearAnimationSlot` | `d2_SetOverlayAnimation.c:21` |
| 3 | No overlay (slot id -1) | clear |  | No overlay (slot id -1) | There was nothing to remove; the cursor is still reset to the normal one. | `cursor = 0` |  | `d2_SetOverlayAnimation.c:25` |
| 4 | No overlay (slot id -1) | cursor |  | No overlay (slot id -1) | Game code selects a different mouse cursor shape. | `cursor = newCursor` |  | `d2_SetMouseCursor.c:5` |
| 5 | Overlay slot allocated | cursor |  | Overlay slot allocated | Game code selects a different mouse cursor shape while the overlay stays. | `cursor = newCursor` |  | `d2_SetMouseCursor.c:5` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `set` | d2_SetOverlayAnimation(x, resource != 0) | A caller asks for an overlay animation with a given resource. |
| `clear` | d2_SetOverlayAnimation(x, 0) | A caller asks to remove the overlay, as most dialogs do when they open. |
| `cursor` | d2_SetMouseCursor(id) | A caller sets the cursor shape id. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cursor` | output | int | 0 |  | d2_CursorStateId. |
| `newCursor` | input | int | 1 | 0..64 | Argument of d2_SetMouseCursor. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_SetOverlayAnimation` | C source | RELOC | GOLDTL `0x00473a90` | [`d2_SetOverlayAnimation.c`](../../../../src/Develop/Units/d2.v1/d2_SetOverlayAnimation.c) |
| `d2_SetMouseCursor` | C source | RELOC | GOLDTL `0x00473680` | [`d2_SetMouseCursor.c`](../../../../src/Develop/Units/d2.v1/d2_SetMouseCursor.c) |

## Notes

- Most dialogs in this slice call d2_SetOverlayAnimation(0, 0) when they open, which drops any drag overlay and resets the cursor.
- d2_AllocAnimationSlot can itself return -1; that case would leave the machine in the no overlay state and is not modelled.

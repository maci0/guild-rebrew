# Slider control input

Generated from [`data/ui/ui-d2-slider-input.json`](../../data/ui/ui-d2-slider-input.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Per frame input for the slider control (kind 0x45) under the mouse. While the left button is held on the bar the value follows the mouse position. A click on one of the two arrow ends steps the value by one. The value is clamped to the slider range and to an optional upper limit.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-slider-input)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Slider control input](../../svg/ui/ui-d2-slider-input.svg)

```mermaid
stateDiagram-v2
    state "Not touching a slider" as s0
    state "Dragging the bar" as s1
    state "Stepped by an arrow" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: frame [!on_slider]
    any_state --> s1: frame [held && on_bar]
    any_state --> s2: frame [pressed && arrow == 1]
    any_state --> s2: frame [pressed && arrow == 2]
    any_state --> s0: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not touching a slider |  | initial | The mouse is not on an enabled slider or no button is down. The value keeps its last position. |  |
| Dragging the bar |  | normal | The player holds the button on the bar. The handle follows the mouse and the slider is redrawn. |  |
| Stepped by an arrow |  | normal | The player clicked an arrow end. The value moved by one unit. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | frame | `!on_slider` | Not touching a slider | No enabled slider is under the mouse, so nothing happens. |  |  | `d2_HandleSliderInput.c:124` |
| 1 | any state | frame | `held && on_bar` | Dragging the bar | The value is computed from the mouse position along the bar (horizontal with flag 2, vertical with flag 1) and clamped. | `x = mouse_value`<br>`value = x < lo ? lo : ((has_limit && x > limit) ? limit : (x > hi ? hi : x))` |  | `d2_HandleSliderInput.c:159` |
| 2 | any state | frame | `pressed && arrow == 1` | Stepped by an arrow | A click on the first arrow lowers the value by one. | `x = value - 1`<br>`value = x < lo ? lo : ((has_limit && x > limit) ? limit : (x > hi ? hi : x))` |  | `d2_HandleSliderInput.c:200` |
| 3 | any state | frame | `pressed && arrow == 2` | Stepped by an arrow | A click on the second arrow raises the value by one. | `x = value + 1`<br>`value = x < lo ? lo : ((has_limit && x > limit) ? limit : (x > hi ? hi : x))` |  | `d2_HandleSliderInput.c:212` |
| 4 | any state | frame |  | Not touching a slider | The mouse is on the slider but neither drags nor clicks an arrow. |  |  | `d2_HandleSliderInput.c:194` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d2_HandleSliderInput() | The control update runs once per frame and looks at the control under the mouse. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `on_slider` | input | bool | 1 |  | d2_CurrentElementId is a kind 0x45 control without flag 0x40 (disabled). |
| `held` | input | bool | 0 |  | io_LeftButtonHeld. |
| `pressed` | input | bool | 0 |  | io_LeftButtonPressed, or a double click on a slider whose maximum is at least 100. |
| `on_bar` | input | bool | 1 |  | Slider flags 8 and 0x40 are clear and the mouse x is between the two arrow ends (add-on test; GOLD tests the range per orientation). |
| `mouse_value` | input | int | 50 |  | Value that corresponds to the mouse position on the bar. |
| `arrow` | input | int | 0 | 0 = none, 1 = decrease arrow, 2 = increase arrow | Arrow end under the mouse. |
| `lo` | input | int | 0 |  | Minimum (+0x90). |
| `hi` | input | int | 100 |  | Maximum (+0x94). |
| `has_limit` | input | bool | 0 |  | Flag 0x10: an extra upper limit applies. |
| `limit` | input | int | 100 |  | Upper limit (+0xa0). |
| `x` | internal | int | 0 |  | Candidate value before clamping. |
| `value` | output | int | 0 |  | Slider value (+0x8c). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_HandleSliderInput` | C source | RELOC | GOLDTL `0x00474040` | [`d2_HandleSliderInput.c`](../../../../src/Develop/Units/d2.v1/d2_HandleSliderInput.c) |

## Notes

- RELOC in GOLDTL and GOLDDETL (694 bytes). GOLD (0x00477b90, 807 bytes, SIZE_MISMATCH) was read from the binary. It has the same tests, clamps and arrow steps as the GOLD branch of the C body: the capture global 0x5febcc (0x00477ba0 to 0x00477bb9, set at 0x00477cb9), the drag tests for flags 2 and 1, the clamp to min, limit (flag 0x10) and max, and the reversed arrow direction for horizontal sliders (0x00477e46 to 0x00477e6d). The vertical drag position (0x00477d62) does not subtract the bar height.
- In the code a drag and an arrow step can both run in the same call. The model takes the drag first.
- The arrow step clamps with the flags word and the limit that only the drag block loads (d2_HandleSliderInput.c:150 and 154; native stack slots esp+8 and esp+0x20 read at 0x004742b4 and 0x004742bb). In a call where the button counts as pressed or double clicked but not held, the flag 0x10 limit test reads whatever those stack slots hold. Whether io_LeftButtonPressed can be set without io_LeftButtonHeld was not checked.
- Per the GOLD branch of the C body, GOLD keeps the dragged slider captured in a global at 0x5febcc while the button is held and reverses the arrow direction for horizontal sliders. The add-on editions have no capture.
- When the slider's window is itself being dragged (owner +0x198), the stored capture coordinates replace the live mouse position.

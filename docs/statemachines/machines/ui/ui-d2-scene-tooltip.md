# Scene and element tooltip

Generated from [`data/ui/ui-d2-scene-tooltip.json`](../../data/ui/ui-d2-scene-tooltip.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

The single hover tooltip form. Called once per frame from main_RunFrameLoop. A latched element hover or a scene object under the cursor with the right button held opens a tooltip for an Objekt (item), a Gebaeude (building), a contact or a person. Leaving the hover or releasing the button destroys it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-scene-tooltip)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 7 | 13 | `d2_SceneTooltipFormId` |

Reviewed: a second reader compared every transition with the code.

![Scene and element tooltip](../../svg/ui/ui-d2-scene-tooltip.svg)

```mermaid
stateDiagram-v2
    state "-1 No tooltip" as s0
    state "Tooltip form open" as s1
    state "Close test" as s2
    state "Scene object test" as s3
    state "Element hover test" as s4
    state "Open tooltip" as s5
    state "Overlay flag" as s6
    [*] --> s0
    s0 --> s2: frame
    s1 --> s2: frame
    s2 --> s3: [(hover == -1 && last_hover != -1) || (scene_lat…]
    s2 --> s3
    s3 --> s4: [scene_obj != 0 && scene_latch != scene_obj && m…]
    s3 --> s4
    s4 --> s5: [hover != -1 && hover != last_hover]
    s4 --> s5
    s5 --> s6: [target != 0 && create_ok]
    s5 --> s6: [target != 0]
    s5 --> s6
    s6 --> s1: [form_open]
    s6 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| -1 No tooltip | `-1` | initial | d2_SceneTooltipFormId is -1. Overlay suppression set by this function is released. |  |
| Tooltip form open |  | normal | Brought to front every frame. Global 0x6a99f0 holds the form's first window. |  |
| Close test |  | choice | Transient: test whether the open tooltip must be closed. |  |
| Scene object test |  | choice | Transient: test for a new scene object under the cursor with the button held. |  |
| Element hover test |  | choice | Transient: test for a newly latched element hover. |  |
| Open tooltip |  | choice | Transient: open the tooltip for the chosen target, if any. |  |
| Overlay flag |  | choice | Transient: set or release the overlay suppression. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | -1 No tooltip | frame |  | Close test | Start of the frame: no target chosen yet. | `target = 0` |  | `0x00590687` |
| 1 | Tooltip form open | frame |  | Close test | Start of the frame: no target chosen yet. | `target = 0` |  | `0x00590687` |
| 2 | Close test | automatic | `(hover == -1 && last_hover != -1) \|\| (scene_latch != 0 && !mid && form_open)` | Scene object test | Hover ended or the button was released: destroy the form and put the cursor back to d2_MouseX, d2_MouseY. | `form_open = 0`<br>`last_hover = -1`<br>`scene_latch = 0`<br>`cursor_bypass = 1` | `d2_DestroyForm` `io_SetMouseCursorPos` | `0x005906b7` |
| 3 | Close test | automatic |  | Scene object test | Nothing to close this frame. |  |  | `0x00590703` |
| 4 | Scene object test | automatic | `scene_obj != 0 && scene_latch != scene_obj && mid` | Element hover test | New scene object with the button held: pick its item or contact tooltip and latch the object. | `target = scene_item ? 1 : 3`<br>`scene_latch = scene_obj`<br>`last_hover = -1` |  | `0x00590733` |
| 5 | Scene object test | automatic |  | Element hover test | No new scene object this frame. |  |  | `0x00590743` |
| 6 | Element hover test | automatic | `hover != -1 && hover != last_hover` | Open tooltip | Resolve the element under the cursor. | `target = target == 0 ? elem_target : (elem_target == 0 ? target : min(target, elem_target))`<br>`scene_latch = 0` |  | `0x00590887` |
| 7 | Element hover test | automatic |  | Open tooltip | The hover is unchanged or absent. |  |  | `0x00590891` |
| 8 | Open tooltip | automatic | `target != 0 && create_ok` | Overlay flag | An open form is destroyed first (0x005908b3), then the constructor for the target kind runs. | `form_open = 1`<br>`last_hover = hover`<br>`cursor_bypass = mid ? 0 : cursor_bypass` | `d2_DestroyForm` `d2_OpenObjektUpgradeTooltip` `d2_ShowObjectTooltip` `d2_CreateGebaeudeTooltip` `d2_ShowContactTooltip` `d2_ShowPersonTooltip` | `0x00590952` |
| 9 | Open tooltip | automatic | `target != 0` | Overlay flag | The constructor returned -1. | `form_open = 0`<br>`last_hover = -1`<br>`scene_latch = 0` | `d2_DestroyForm` | `0x005909a5` |
| 10 | Open tooltip | automatic |  | Overlay flag | No target this frame: the form is kept as it is. |  |  | `0x0059097e` |
| 11 | Overlay flag | automatic | `form_open` | Tooltip form open | A form is open: suppress the overlay and bring the form to the front. | `suppress_overlay = 1`<br>`overlay_flag = 1` | `d2_BringFormToFront` | `0x00590989` |
| 12 | Overlay flag | automatic |  | -1 No tooltip | No form: release the overlay suppression if this function had set it. | `suppress_overlay = overlay_flag ? 0 : suppress_overlay`<br>`overlay_flag = 0` |  | `0x005909bc` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d2_UpdateSceneTooltip() | One call per frame. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hover` | input | int | -1 | -1..2000 | d2_HoverLatchedFlag (0x100f888): id latched by the hover code, -1 for none. Ids 0xdf to 0x426 name an item, 0x427 to 0x47e a building prototype. |
| `elem_target` | input | int | 0 | 0 = nothing, 1 = Objekt (item), 2 = Gebaeude (building), 4 = person | What the hovered element resolves to (its associated object pointer, or the id range). |
| `scene_obj` | input | int | 0 | 0..3 | d2_HoveredSceneObject (0x7746a4), 0 for none. |
| `scene_item` | input | bool | 0 |  | sv_HoveredObjekt is set and its type word is nonzero. Otherwise the scene object is shown as a contact. |
| `mid` | input | bool | 0 |  | The player is holding the right mouse button (code name io_MiddleButtonHeld, 0x14ce8e8). |
| `create_ok` | input | bool | 1 |  | The tooltip constructor returned a form id other than -1. |
| `last_hover` | internal | int | -1 | -1..2000 | Global 0x6a99ec: hover id the open tooltip belongs to. |
| `scene_latch` | internal | int | 0 | 0..3 | Global 0x774a24: scene object the open tooltip belongs to. |
| `target` | internal | int | 0 | 0 = none, 1 = Objekt, 2 = Gebaeude, 3 = contact, 4 = person | Tooltip kind chosen this frame, lowest nonzero value wins. |
| `form_open` | internal | bool | 0 |  | d2_SceneTooltipFormId != -1. |
| `cursor_bypass` | output | bool | 1 |  | CursorOsBypass (0x6772c4). |
| `suppress_overlay` | output | bool | 0 |  | d2_SuppressOverlay (0x7725c8). |
| `overlay_flag` | internal | bool | 0 |  | Global 0x774a28: this function set d2_SuppressOverlay. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateSceneTooltip` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00590670` | [`d2_UpdateSceneTooltip.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateSceneTooltip.c) |

## Notes

- The C body is SIZE_MISMATCH on GOLDTL, GOLDDETL and GOLD. The whole function (862 bytes) was read from the GOLDTL bytes; it agrees with the C.
- Element resolution (0x0059075e to 0x00590883): the control's associated object pointer (+0x2f0) is classified by address range: 0x7f4ca0 to 0x85a09f person (dropped when its first word is 0xffff), the Gebaeude instance block (0xa900 bytes, type byte below 0x58), the Gebaeude prototype block (0xca78 bytes, index = offset / 0x24d), the Objekt instance block (0x14f218 bytes, type word below 0x2dc) and the Objekt prototype block (0xb9dc bytes, index = offset / 0x41). Without a pointer the hover id range decides.
- Item tooltips: prototype kind bytes 0x20, 0x17, 0x25 and 0x27 use d2_ShowObjectTooltip, all others d2_OpenObjektUpgradeTooltip (0x005908e7).
- The close path at 0x005906b7 calls d2_DestroyForm even when the form id is already -1 (hover ended while no form was open but 0x6a99ec was still set).
- d2_HoverLatchedFlag is written by the mouse hover code (d2_UpdateMouseHoverAndScroll and others), which is outside this file.
- GOLD calls d2_CreatePersonTooltip instead of d2_ShowPersonTooltip and uses a 684 byte form stride (700 on GOLDTL and GOLDDETL).
- The code name io_MiddleButtonHeld is misleading: io_UpdateMouseClickState sets it when the right button stays down for more than 0xf ticks or moves more than 3 pixels.

# Windows and controls

Generated from [`data/ui/map-ui-widgets.json`](../../data/ui/map-ui-widgets.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md)

Windows and controls: the 25 machines of this part of the game and what activates them. The player uses the mouse or keyboard on a control, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-ui-widgets)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 26 | 50 |  |

![Windows and controls](../../svg/ui/map-ui-widgets.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "View shown" as s0
    state "2D animation slot playback" as s1
    state "Control animation run flag" as s2
    state "Control move by kind" as s3
    state "Countdown progress bar" as s4
    state "Form slot" as s5
    state "GUI element destroy by control kind" as s6
    state "GUI window slot lifecycle" as s7
    state "Held right button hover latch" as s8
    state "Hide and restore the controls of open" as s9
    state "Input field creation" as s10
    state "Message filter mask bits" as s11
    state "Modal dialog run loop" as s12
    state "Mouse overlay animation slot" as s13
    state "Per frame mouse click dispatch" as s14
    state "Person relation gauge widget" as s15
    state "Radio group selection update" as s16
    state "Scroll arrows and mouse wheel" as s17
    state "Selected field control" as s18
    state "Set element value dispatcher" as s19
    state "Shared texture surface reference count" as s20
    state "Slider control input" as s21
    state "Text markup commands" as s22
    state "Text placeholder expansion" as s23
    state "Window content drag with the right mouse" as s24
    state "Window smooth scroll step" as s25
    [*] --> s0
    s0 --> s1: to-ui-d2-animation-slot
    s1 --> s0: done
    s0 --> s2: to-ui-d2-control-animation-state
    s2 --> s0: done
    s0 --> s3: to-ui-d2-position-control
    s3 --> s0: done
    s0 --> s4: to-ui-progress-bar-countdown
    s4 --> s0: done
    s0 --> s5: to-ui-d2-form-slot
    s5 --> s0: done
    s0 --> s6: to-ui-element-destroy
    s6 --> s0: done
    s0 --> s7: to-ui-window-lifecycle
    s7 --> s0: done
    s0 --> s8: to-ui-d2-hover-latch
    s8 --> s0: done
    s0 --> s9: to-ui-d2-dialog-controls-mark
    s9 --> s0: done
    s0 --> s10: to-ui-d2-input-field-open
    s10 --> s0: done
    s0 --> s11: to-ui-d2-message-filter-mask
    s11 --> s0: done
    s0 --> s12: to-ui-dialog-loop
    s12 --> s0: done
    s0 --> s13: to-ui-d2-overlay-animation
    s13 --> s0: done
    s0 --> s14: to-ui-d2-mouse-click-dispatch
    s14 --> s0: done
    s0 --> s15: to-ui-relation-gauge
    s15 --> s0: done
    s0 --> s16: to-ui-radio-group-update
    s16 --> s0: done
    s0 --> s17: to-ui-d2-window-scroll-input
    s17 --> s0: done
    s0 --> s18: to-ui-selected-control
    s18 --> s0: done
    s0 --> s19: to-ui-d2-set-element-value
    s19 --> s0: done
    s0 --> s20: to-ui-d2-texture-surface-refcount
    s20 --> s0: done
    s0 --> s21: to-ui-d2-slider-input
    s21 --> s0: done
    s0 --> s22: to-ui-d2-markup-text-escapes
    s22 --> s0: done
    s0 --> s23: to-ui-d2-placeholder-markup-dispatch
    s23 --> s0: done
    s0 --> s24: to-ui-window-drag
    s24 --> s0: done
    s0 --> s25: to-ui-window-scroll
    s25 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| View shown |  | initial | The current view is on screen and the player does nothing. |  |
| 2D animation slot playback |  | normal | Advances the 48 animation slots of the 2D UI (animated buttons, cursors, overlays). A slot steps one frame every two animation ticks, forward or backward, and at the end of the strip loops, stops or frees itself depending on the animation's end mode. | [2D animation slot playback](ui-d2-animation-slot.md) |
| Control animation run flag |  | normal | Per animation slot run flag of a control of kind 4. Mode 0 rewinds and stops the animation, mode 1 jumps to the last frame and marks it running. | [Control animation run flag](ui-d2-control-animation-state.md) |
| Control move by kind |  | normal | Moves one UI control to a new position and clips it to the screen. What else must move depends on the control kind: an animation follows its control, a window drags all its children along, an input field record gets the new position. | [Control move by kind](ui-d2-position-control.md) |
| Countdown progress bar |  | normal | One shared countdown used by timed prompts (court choices, council vote, duel turns, session dialog, auction bids, office candidate election). A reset call stores the start tick and the duration and fills the bar. | [Countdown progress bar](ui-progress-bar-countdown.md) |
| Form slot |  | normal | Every dialog is built from a .form file into one of the 0x30 records of d2_Forms (0x2bc bytes each). d2_LoadForm reads the file, claims the first slot from 1 up whose window count is 0, creates the form's windows and controls, marks the slot used and makes it the current form. d2_DestroyForm (GOLD: d2_FreeWindowSlot) closes the windows from last to first, releases the two page surfaces and zeroes the record. d2_LoadFormDirect sets a one-shot flag so the next load takes the name as a full path instead of a name under the forms directory. | [Form slot](ui-d2-form-slot.md) |
| GUI element destroy by control kind |  | normal | Releases one GUI control slot. | [GUI element destroy by control kind](ui-element-destroy.md) |
| GUI window slot lifecycle |  | normal | A window is one of 96 records in d2_Windows plus one control of kind 0x40 that represents it. d2_CreateWindow claims the first unused record, allocates the surfaces the flags ask for and makes the window current. d2_CloseWindow destroys the representing control, which releases the record. | [GUI window slot lifecycle](ui-window-lifecycle.md) |
| Held right button hover latch |  | normal | Holding the right mouse button over a control asks for information about it. The control is latched while the button stays down and the cursor stays within 5 pixels. Tooltips read the latch to decide what to explain. | [Held right button hover latch](ui-d2-hover-latch.md) |
| Hide and restore the controls of open |  | normal | d2_MarkDialogFormControls(1) hides every control that belongs to a used form with +0x1a0 set and is not hidden yet, and remembers those control ids in d2_MarkedDialogControlIds. d2_MarkDialogFormControls(0) shows exactly the remembered controls again. | [Hide and restore the controls of open forms](ui-d2-dialog-controls-mark.md) |
| Input field creation |  | normal | Creates an edit field: finds a free slot in the 128 entry field table, fills in defaults and binds a control of kind 0x41 to it. The flags decide whether it is a number field sized to its digits, a short text field, or starts inactive. | [Input field creation](ui-d2-input-field-open.md) |
| Message filter mask bits |  | normal | Nine independent bits in main_MessageFilterMask, one per message type id 0x605 to 0x60d. | [Message filter mask bits](ui-d2-message-filter-mask.md) |
| Modal dialog run loop |  | normal | Shared run loop of every modal 2D dialog (d2_Run*, d2_Open*, cut_Run*). The dialog loads a form, then calls main_RunFrameLoop(handler, flags) once per frame. | [Modal dialog run loop](ui-dialog-loop.md) |
| Mouse overlay animation slot |  | normal | Owns the single animation slot that follows the mouse. A nonzero resource id replaces the current overlay; 0 frees it and resets the cursor state id to 0. | [Mouse overlay animation slot](ui-d2-overlay-animation.md) |
| Per frame mouse click dispatch |  | normal | Once per frame the UI turns the mouse state into the values every dialog loop reads. A left click on a clickable control publishes that control's action code in d2_DialogButtonAction, flips toggle controls and switches radio groups. | [Per frame mouse click dispatch](ui-d2-mouse-click-dispatch.md) |
| Person relation gauge widget |  | normal | A small widget record (0x5c bytes) that shows one person: portrait frame, name label, a status text and a relation bar. d2_CreateGauge builds the empty frame and labels. d2_UpdateGauge binds a person to it, picks the status text from the person's role in the Gebaeude (building) prototype, and sets the bar from the relation value toward the local player. d2_ClearGauge removes the portrait, the bar and the id arrays again. | [Person relation gauge widget](ui-relation-gauge.md) |
| Radio group selection update |  | normal | Per frame update of one radio group (a list of up to 32 control ids with one selected index). The selection follows the hovered control while the mouse moves, steps with the arrow keys or the mouse wheel, and Enter presses the selected control. | [Radio group selection update](ui-radio-group-update.md) |
| Scroll arrows and mouse wheel |  | normal | Turns the two scroll arrow buttons of a list window and the mouse wheel into scroll steps of one line. | [Scroll arrows and mouse wheel](ui-d2-window-scroll-input.md) |
| Selected field control |  | normal | Tracks which field control (control kind 0x41) owns the input. A left button press on a field selects it, a right button release deselects it. | [Selected field control (text input, spin value, cycle field)](ui-selected-control.md) |
| Set element value dispatcher |  | normal | Routes a variadic value write by control kind and edit flags: text edit, numeric edit with optional step rounding, number control (kind 0x45) or a plain two state element. | [Set element value dispatcher](ui-d2-set-element-value.md) |
| Shared texture surface reference count |  | normal | Shape banks for hardware drawing pack their frames into texture surfaces that several shape nodes can share. d2_AppendShapeNode raises the +0x48 count of every surface a node uses when the node joins a bank; d2_ReleaseSurfaceGroup lowers it and releases the surface, its bytes and its slot in the global totals when no node uses it any more. | [Shared texture surface reference count](ui-d2-texture-surface-refcount.md) |
| Slider control input |  | normal | Per frame input for the slider control (kind 0x45) under the mouse. While the left button is held on the bar the value follows the mouse position. A click on one of the two arrow ends steps the value by one. | [Slider control input](ui-d2-slider-input.md) |
| Text markup commands |  | normal | All longer UI texts go through one layout routine. Plain characters are written as they come. A $ followed by a letter is a command: line breaks, alignment, tab stops, indents, font and color changes, and inline pictures, buttons and edit fields. | [Text markup commands ($ escapes)](ui-d2-markup-text-escapes.md) |
| Text placeholder expansion |  | normal | Appends a text to the current window and expands its directives first. A directive is a percent sign, dollar sign or opening brace, an optional digit and a letter. | [Text placeholder expansion](ui-d2-placeholder-markup-dispatch.md) |
| Window content drag with the right mouse |  | normal | Pans a window's scroll offsets while the right mouse button is held. On the press it records the cursor and the window offsets and narrows the mouse bounds so the offsets cannot leave the map. Each held frame writes start offset plus cursor delta. | [Window content drag with the right mouse button](ui-window-drag.md) |
| Window smooth scroll step |  | normal | Each window has a pending scroll distance per axis. | [Window smooth scroll step](ui-window-scroll.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | View shown | to-ui-d2-animation-slot |  | 2D animation slot playback | The player uses the mouse or keyboard on a control. |  |  |  |
| 1 | 2D animation slot playback | done |  | View shown | 2D animation slot playback has finished its step and control returns to the caller. |  |  |  |
| 2 | View shown | to-ui-d2-control-animation-state |  | Control animation run flag | The player uses the mouse or keyboard on a control. |  |  |  |
| 3 | Control animation run flag | done |  | View shown | Control animation run flag has finished its step and control returns to the caller. |  |  |  |
| 4 | View shown | to-ui-d2-position-control |  | Control move by kind | The player uses the mouse or keyboard on a control. |  |  |  |
| 5 | Control move by kind | done |  | View shown | Control move by kind has finished its step and control returns to the caller. |  |  |  |
| 6 | View shown | to-ui-progress-bar-countdown |  | Countdown progress bar | The player uses the mouse or keyboard on a control. |  |  |  |
| 7 | Countdown progress bar | done |  | View shown | Countdown progress bar has finished its step and control returns to the caller. |  |  |  |
| 8 | View shown | to-ui-d2-form-slot |  | Form slot | The player uses the mouse or keyboard on a control. |  |  |  |
| 9 | Form slot | done |  | View shown | Form slot has finished its step and control returns to the caller. |  |  |  |
| 10 | View shown | to-ui-element-destroy |  | GUI element destroy by control kind | The player uses the mouse or keyboard on a control. |  |  |  |
| 11 | GUI element destroy by control kind | done |  | View shown | GUI element destroy by control kind has finished its step and control returns to the caller. |  |  |  |
| 12 | View shown | to-ui-window-lifecycle |  | GUI window slot lifecycle | The player uses the mouse or keyboard on a control. |  |  |  |
| 13 | GUI window slot lifecycle | done |  | View shown | GUI window slot lifecycle has finished its step and control returns to the caller. |  |  |  |
| 14 | View shown | to-ui-d2-hover-latch |  | Held right button hover latch | The player uses the mouse or keyboard on a control. |  |  |  |
| 15 | Held right button hover latch | done |  | View shown | Held right button hover latch has finished its step and control returns to the caller. |  |  |  |
| 16 | View shown | to-ui-d2-dialog-controls-mark |  | Hide and restore the controls of open | The player uses the mouse or keyboard on a control. |  |  |  |
| 17 | Hide and restore the controls of open | done |  | View shown | Hide and restore the controls of open has finished its step and control returns to the caller. |  |  |  |
| 18 | View shown | to-ui-d2-input-field-open |  | Input field creation | The player uses the mouse or keyboard on a control. |  |  |  |
| 19 | Input field creation | done |  | View shown | Input field creation has finished its step and control returns to the caller. |  |  |  |
| 20 | View shown | to-ui-d2-message-filter-mask |  | Message filter mask bits | The player uses the mouse or keyboard on a control. |  |  |  |
| 21 | Message filter mask bits | done |  | View shown | Message filter mask bits has finished its step and control returns to the caller. |  |  |  |
| 22 | View shown | to-ui-dialog-loop |  | Modal dialog run loop | The player uses the mouse or keyboard on a control. |  |  |  |
| 23 | Modal dialog run loop | done |  | View shown | Modal dialog run loop has finished its step and control returns to the caller. |  |  |  |
| 24 | View shown | to-ui-d2-overlay-animation |  | Mouse overlay animation slot | The player uses the mouse or keyboard on a control. |  |  |  |
| 25 | Mouse overlay animation slot | done |  | View shown | Mouse overlay animation slot has finished its step and control returns to the caller. |  |  |  |
| 26 | View shown | to-ui-d2-mouse-click-dispatch |  | Per frame mouse click dispatch | The player uses the mouse or keyboard on a control. |  |  |  |
| 27 | Per frame mouse click dispatch | done |  | View shown | Per frame mouse click dispatch has finished its step and control returns to the caller. |  |  |  |
| 28 | View shown | to-ui-relation-gauge |  | Person relation gauge widget | The player uses the mouse or keyboard on a control. |  |  |  |
| 29 | Person relation gauge widget | done |  | View shown | Person relation gauge widget has finished its step and control returns to the caller. |  |  |  |
| 30 | View shown | to-ui-radio-group-update |  | Radio group selection update | The player uses the mouse or keyboard on a control. |  |  |  |
| 31 | Radio group selection update | done |  | View shown | Radio group selection update has finished its step and control returns to the caller. |  |  |  |
| 32 | View shown | to-ui-d2-window-scroll-input |  | Scroll arrows and mouse wheel | The player uses the mouse or keyboard on a control. |  |  |  |
| 33 | Scroll arrows and mouse wheel | done |  | View shown | Scroll arrows and mouse wheel has finished its step and control returns to the caller. |  |  |  |
| 34 | View shown | to-ui-selected-control |  | Selected field control | The player uses the mouse or keyboard on a control. |  |  |  |
| 35 | Selected field control | done |  | View shown | Selected field control has finished its step and control returns to the caller. |  |  |  |
| 36 | View shown | to-ui-d2-set-element-value |  | Set element value dispatcher | The player uses the mouse or keyboard on a control. |  |  |  |
| 37 | Set element value dispatcher | done |  | View shown | Set element value dispatcher has finished its step and control returns to the caller. |  |  |  |
| 38 | View shown | to-ui-d2-texture-surface-refcount |  | Shared texture surface reference count | The player uses the mouse or keyboard on a control. |  |  |  |
| 39 | Shared texture surface reference count | done |  | View shown | Shared texture surface reference count has finished its step and control returns to the caller. |  |  |  |
| 40 | View shown | to-ui-d2-slider-input |  | Slider control input | The player uses the mouse or keyboard on a control. |  |  |  |
| 41 | Slider control input | done |  | View shown | Slider control input has finished its step and control returns to the caller. |  |  |  |
| 42 | View shown | to-ui-d2-markup-text-escapes |  | Text markup commands | The player uses the mouse or keyboard on a control. |  |  |  |
| 43 | Text markup commands | done |  | View shown | Text markup commands has finished its step and control returns to the caller. |  |  |  |
| 44 | View shown | to-ui-d2-placeholder-markup-dispatch |  | Text placeholder expansion | The player uses the mouse or keyboard on a control. |  |  |  |
| 45 | Text placeholder expansion | done |  | View shown | Text placeholder expansion has finished its step and control returns to the caller. |  |  |  |
| 46 | View shown | to-ui-window-drag |  | Window content drag with the right mouse | The player uses the mouse or keyboard on a control. |  |  |  |
| 47 | Window content drag with the right mouse | done |  | View shown | Window content drag with the right mouse has finished its step and control returns to the caller. |  |  |  |
| 48 | View shown | to-ui-window-scroll |  | Window smooth scroll step | The player uses the mouse or keyboard on a control. |  |  |  |
| 49 | Window smooth scroll step | done |  | View shown | Window smooth scroll step has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-ui-d2-animation-slot` | 2D animation slot playback | The player uses the mouse or keyboard on a control: 2D animation slot playback. |
| `to-ui-d2-control-animation-state` | Control animation run flag | The player uses the mouse or keyboard on a control: Control animation run flag. |
| `to-ui-d2-position-control` | Control move by kind | The player uses the mouse or keyboard on a control: Control move by kind. |
| `to-ui-progress-bar-countdown` | Countdown progress bar | The player uses the mouse or keyboard on a control: Countdown progress bar. |
| `to-ui-d2-form-slot` | Form slot | The player uses the mouse or keyboard on a control: Form slot. |
| `to-ui-element-destroy` | GUI element destroy by control kind | The player uses the mouse or keyboard on a control: GUI element destroy by control kind. |
| `to-ui-window-lifecycle` | GUI window slot lifecycle | The player uses the mouse or keyboard on a control: GUI window slot lifecycle. |
| `to-ui-d2-hover-latch` | Held right button hover latch | The player uses the mouse or keyboard on a control: Held right button hover latch. |
| `to-ui-d2-dialog-controls-mark` | Hide and restore the controls of open | The player uses the mouse or keyboard on a control: Hide and restore the controls of open forms. |
| `to-ui-d2-input-field-open` | Input field creation | The player uses the mouse or keyboard on a control: Input field creation. |
| `to-ui-d2-message-filter-mask` | Message filter mask bits | The player uses the mouse or keyboard on a control: Message filter mask bits. |
| `to-ui-dialog-loop` | Modal dialog run loop | The player uses the mouse or keyboard on a control: Modal dialog run loop. |
| `to-ui-d2-overlay-animation` | Mouse overlay animation slot | The player uses the mouse or keyboard on a control: Mouse overlay animation slot. |
| `to-ui-d2-mouse-click-dispatch` | Per frame mouse click dispatch | The player uses the mouse or keyboard on a control: Per frame mouse click dispatch. |
| `to-ui-relation-gauge` | Person relation gauge widget | The player uses the mouse or keyboard on a control: Person relation gauge widget. |
| `to-ui-radio-group-update` | Radio group selection update | The player uses the mouse or keyboard on a control: Radio group selection update. |
| `to-ui-d2-window-scroll-input` | Scroll arrows and mouse wheel | The player uses the mouse or keyboard on a control: Scroll arrows and mouse wheel. |
| `to-ui-selected-control` | Selected field control | The player uses the mouse or keyboard on a control: Selected field control (text input, spin value, cycle field). |
| `to-ui-d2-set-element-value` | Set element value dispatcher | The player uses the mouse or keyboard on a control: Set element value dispatcher. |
| `to-ui-d2-texture-surface-refcount` | Shared texture surface reference count | The player uses the mouse or keyboard on a control: Shared texture surface reference count. |
| `to-ui-d2-slider-input` | Slider control input | The player uses the mouse or keyboard on a control: Slider control input. |
| `to-ui-d2-markup-text-escapes` | Text markup commands | The player uses the mouse or keyboard on a control: Text markup commands ($ escapes). |
| `to-ui-d2-placeholder-markup-dispatch` | Text placeholder expansion | The player uses the mouse or keyboard on a control: Text placeholder expansion. |
| `to-ui-window-drag` | Window content drag with the right mouse | The player uses the mouse or keyboard on a control: Window content drag with the right mouse button. |
| `to-ui-window-scroll` | Window smooth scroll step | The player uses the mouse or keyboard on a control: Window smooth scroll step. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateAnimations` | C source | RELOC | GOLDTL `0x0047a090` | [`d2_UpdateAnimations.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateAnimations.c) |
| `d2_SetControlAnimationState` | C source | RELOC | GOLDTL `0x00473030` | [`d2_SetControlAnimationState.c`](../../../../src/Develop/Units/d2.v1/d2_SetControlAnimationState.c) |
| `d2_PositionControl` | C source | RELOC | GOLDTL `0x00469c40` | [`d2_PositionControl.c`](../../../../src/Develop/Units/d2.v1/d2_PositionControl.c) |
| `d2_UpdateProgressBar` | C source | RELOC | GOLDTL `0x004e6e20` | [`d2_group.c`](../../../../src/Develop/Units/d2.v1/d2_group.c) |
| `d2_LoadForm` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00470820` | [`d2_LoadForm.c`](../../../../src/Develop/Units/d2.v1/d2_LoadForm.c) |
| `d2_DestroyElement` | C source | RELOC | GOLDTL `0x0046b2b0` | [`d2_DestroyElement.c`](../../../../src/Develop/Units/m_alloc/d2_DestroyElement.c) |
| `d2_CreateWindow` | native disassembly | NEAR_MATCHING | GOLDTL `0x0046e940` | [`d2_CreateWindow.c`](../../../../src/Develop/Units/d2.v1/d2_CreateWindow.c) |
| `d2_UpdateMouseHoverAndScroll` | C source | RELOC | GOLDTL `0x00473b10` | [`d2_UpdateMouseHoverAndScroll.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateMouseHoverAndScroll.c) |
| `d2_MarkDialogFormControls` | C source | RELOC | GOLDTL `0x00533cf0` | [`d2_MarkDialogFormControls.c`](../../../../src/Develop/Units/d2.v1/d2_MarkDialogFormControls.c) |
| `d2_OpenInputIcon` | C source | RELOC | GOLDTL `0x00467240` | [`d2_OpenInputIcon.c`](../../../../src/Develop/Units/d2.v1/d2_OpenInputIcon.c) |
| `d2_ToggleMessageFilterFlag` | C source | RELOC | GOLDTL `0x0057df50` | [`d2_ToggleMessageFilterFlag.c`](../../../../src/Develop/Units/d2.v1/d2_ToggleMessageFilterFlag.c) |
| `main_RunFrameLoop` | C source | RELOC | GOLDTL `0x005373e0` | [`main_RunFrameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunFrameLoop.c) |
| `d2_SetOverlayAnimation` | C source | RELOC | GOLDTL `0x00473a90` | [`d2_SetOverlayAnimation.c`](../../../../src/Develop/Units/d2.v1/d2_SetOverlayAnimation.c) |
| `d2_ProcessMouseInput` | native disassembly | RELOC | GOLDTL `0x00474e80` | [`d2_ProcessMouseInput.c`](../../../../src/Develop/Units/d2.v1/d2_ProcessMouseInput.c) |
| `d2_CreateGauge` | C source | RELOC | GOLDTL `0x005b58a0` | [`d2_gauge_controls.c`](../../../../src/Develop/Units/d2.v1/d2_gauge_controls.c) |
| `d2_UpdateRadioGroup` | native disassembly | RELOC | GOLDTL `0x00469630` | [`d2_UpdateRadioGroup.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateRadioGroup.c) |
| `d2_UpdateSelectedControl` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004748b0` | [`d2_UpdateSelectedControl.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateSelectedControl.c) |
| `d2_SetElementValue` | C source | RELOC | GOLDTL `0x00472380` | [`d2_SetElementValue.c`](../../../../src/Develop/Units/d2.v1/d2_SetElementValue.c) |
| `d2_AppendShapeNode` | C source | EXACT | GOLDTL `0x0047ac20` | [`d2_AppendShapeNode.c`](../../../../src/Develop/Units/d2.v1/d2_AppendShapeNode.c) |
| `d2_HandleSliderInput` | C source | RELOC | GOLDTL `0x00474040` | [`d2_HandleSliderInput.c`](../../../../src/Develop/Units/d2.v1/d2_HandleSliderInput.c) |
| `d2_RenderMarkupText` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0046c5a0` | [`d2_RenderMarkupText.c`](../../../../src/Develop/Units/d2.v1/d2_RenderMarkupText.c) |
| `d2_AppendPlaceholderMarkup` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0051c840` | [`d2_AppendPlaceholderMarkup.c`](../../../../src/Develop/Units/d2.v1/d2_AppendPlaceholderMarkup.c) |
| `d2_UpdateWindowDrag` | C source | RELOC | GOLDTL `0x005b0f00` | [`d2_UpdateWindowDrag.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateWindowDrag.c) |
| `d2_UpdateWindowScroll` | native disassembly | NEAR_MATCHING | GOLDTL `0x0046c310` | [`d2_UpdateWindowScroll.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateWindowScroll.c) |

## Sub-machines

- [2D animation slot playback](ui-d2-animation-slot.md): Advances the 48 animation slots of the 2D UI (animated buttons, cursors, overlays). A slot steps one frame every two animation ticks, forward or backward, and at the end of the strip loops, stops or frees itself depending on the animation's end mode.
- [Control animation run flag](ui-d2-control-animation-state.md): Per animation slot run flag of a control of kind 4. Mode 0 rewinds and stops the animation, mode 1 jumps to the last frame and marks it running.
- [Control move by kind](ui-d2-position-control.md): Moves one UI control to a new position and clips it to the screen. What else must move depends on the control kind: an animation follows its control, a window drags all its children along, an input field record gets the new position.
- [Countdown progress bar](ui-progress-bar-countdown.md): One shared countdown used by timed prompts (court choices, council vote, duel turns, session dialog, auction bids, office candidate election). A reset call stores the start tick and the duration and fills the bar. Every later call returns the remaining share in percent and callers close their prompt when it returns 0.
- [Form slot](ui-d2-form-slot.md): Every dialog is built from a .form file into one of the 0x30 records of d2_Forms (0x2bc bytes each). d2_LoadForm reads the file, claims the first slot from 1 up whose window count is 0, creates the form's windows and controls, marks the slot used and makes it the current form. d2_DestroyForm (GOLD: d2_FreeWindowSlot) closes the windows from last to first, releases the two page surfaces and zeroes the record. d2_LoadFormDirect sets a one-shot flag so the next load takes the name as a full path instead of a name under the forms directory.
- [GUI element destroy by control kind](ui-element-destroy.md): Releases one GUI control slot. The control kind selects a kind specific teardown, then the common part drops the resource reference, removes the id from its parent window's child list, marks the screen area dirty, removes the control from the Z order stack and clears the 0x2f4 byte slot.
- [GUI window slot lifecycle](ui-window-lifecycle.md): A window is one of 96 records in d2_Windows plus one control of kind 0x40 that represents it. d2_CreateWindow claims the first unused record, allocates the surfaces the flags ask for and makes the window current. d2_CloseWindow destroys the representing control, which releases the record.
- [Held right button hover latch](ui-d2-hover-latch.md): Holding the right mouse button over a control asks for information about it. The control is latched while the button stays down and the cursor stays within 5 pixels. Tooltips read the latch to decide what to explain.
- [Hide and restore the controls of open forms](ui-d2-dialog-controls-mark.md): d2_MarkDialogFormControls(1) hides every control that belongs to a used form with +0x1a0 set and is not hidden yet, and remembers those control ids in d2_MarkedDialogControlIds. d2_MarkDialogFormControls(0) shows exactly the remembered controls again. The progress overlay, the town view fade and the pause screen use it to clear open dialogs off the screen and bring them back.
- [Input field creation](ui-d2-input-field-open.md): Creates an edit field: finds a free slot in the 128 entry field table, fills in defaults and binds a control of kind 0x41 to it. The flags decide whether it is a number field sized to its digits, a short text field, or starts inactive.
- [Message filter mask bits](ui-d2-message-filter-mask.md): Nine independent bits in main_MessageFilterMask, one per message type id 0x605 to 0x60d. The mask is read from the ini file ([Game] message_filter_mask) at start, the message filter dialog writes single bits, and message code tests them to decide whether a message of that type is shown.
- [Modal dialog run loop](ui-dialog-loop.md): Shared run loop of every modal 2D dialog (d2_Run*, d2_Open*, cut_Run*). The dialog loads a form, then calls main_RunFrameLoop(handler, flags) once per frame. The first call pushes the handler on main_FrameHandlerStack, later calls return 1 while the handler is on top. The dialog body reads d2_DialogButtonAction and d2_CurrentElementId, and ends the loop by writing d2_DialogCloseRequested. The next call pops the handler and returns 0, after which the dialog destroys its form.
- [Mouse overlay animation slot](ui-d2-overlay-animation.md): Owns the single animation slot that follows the mouse. A nonzero resource id replaces the current overlay; 0 frees it and resets the cursor state id to 0.
- [Per frame mouse click dispatch](ui-d2-mouse-click-dispatch.md): Once per frame the UI turns the mouse state into the values every dialog loop reads. A left click on a clickable control publishes that control's action code in d2_DialogButtonAction, flips toggle controls and switches radio groups. A frame without a click resets the action to -1.
- [Person relation gauge widget](ui-relation-gauge.md): A small widget record (0x5c bytes) that shows one person: portrait frame, name label, a status text and a relation bar. d2_CreateGauge builds the empty frame and labels. d2_UpdateGauge binds a person to it, picks the status text from the person's role in the Gebaeude (building) prototype, and sets the bar from the relation value toward the local player. d2_ClearGauge removes the portrait, the bar and the id arrays again.
- [Radio group selection update](ui-radio-group-update.md): Per frame update of one radio group (a list of up to 32 control ids with one selected index). The selection follows the hovered control while the mouse moves, steps with the arrow keys or the mouse wheel, and Enter presses the selected control. A static flag remembers whether the mouse or the keyboard moved the selection last.
- [Scroll arrows and mouse wheel](ui-d2-window-scroll-input.md): Turns the two scroll arrow buttons of a list window and the mouse wheel into scroll steps of one line.
- [Selected field control (text input, spin value, cycle field)](ui-selected-control.md): Tracks which field control (control kind 0x41) owns the input. A left button press on a field selects it, a right button release deselects it. While a field is selected the function runs text input, the spin drag, hold-to-repeat value stepping and click-to-cycle. Called once per frame from d2_ProcessMouseInput.
- [Set element value dispatcher](ui-d2-set-element-value.md): Routes a variadic value write by control kind and edit flags: text edit, numeric edit with optional step rounding, number control (kind 0x45) or a plain two state element.
- [Shared texture surface reference count](ui-d2-texture-surface-refcount.md): Shape banks for hardware drawing pack their frames into texture surfaces that several shape nodes can share. d2_AppendShapeNode raises the +0x48 count of every surface a node uses when the node joins a bank; d2_ReleaseSurfaceGroup lowers it and releases the surface, its bytes and its slot in the global totals when no node uses it any more.
- [Slider control input](ui-d2-slider-input.md): Per frame input for the slider control (kind 0x45) under the mouse. While the left button is held on the bar the value follows the mouse position. A click on one of the two arrow ends steps the value by one. The value is clamped to the slider range and to an optional upper limit.
- [Text markup commands ($ escapes)](ui-d2-markup-text-escapes.md): All longer UI texts go through one layout routine. Plain characters are written as they come. A $ followed by a letter is a command: line breaks, alignment, tab stops, indents, font and color changes, and inline pictures, buttons and edit fields.
- [Text placeholder expansion](ui-d2-placeholder-markup-dispatch.md): Appends a text to the current window and expands its directives first. A directive is a percent sign, dollar sign or opening brace, an optional digit and a letter. Letters either substitute game values, reserve icon slots, clear the window text, or are left for the text drawer.
- [Window content drag with the right mouse button](ui-window-drag.md): Pans a window's scroll offsets while the right mouse button is held. On the press it records the cursor and the window offsets and narrows the mouse bounds so the offsets cannot leave the map. Each held frame writes start offset plus cursor delta. On release it restores the bounds and puts the cursor back. Used by the city scroll map and two debug windows.
- [Window smooth scroll step](ui-window-scroll.md): Each window has a pending scroll distance per axis. Every call moves the scroll offset by the window's step size toward the target, reduces the pending distance, clamps the vertical offset to 0..limit, and repositions the window's child controls by the offset change. Called from d2_DrawWindow and from list builders after they queue a scroll.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

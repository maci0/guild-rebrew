# GUI control slot lifecycle by kind

Generated from [`data/ui/ui-element-lifecycle.json`](../../data/ui/ui-element-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [GUI window slot lifecycle](ui-window-lifecycle.md)

Controls live in the d2_Controls table. Creation resolves a resource id to its data and kind and fills kind specific fields. Destruction releases what the kind owns, removes the control from its parent list and from the z order, marks its rectangle dirty and clears the slot.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-element-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 4 | 18 | `d2_Controls[i].used` |

![GUI control slot lifecycle by kind](../../svg/ui/ui-element-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "Slot unused" as s0
    state "Initialise by kind" as s1
    state "Control in use" as s2
    state "Release by kind" as s3
    [*] --> s0
    s0 --> s0: create [!resource_valid || !slot_ok]
    s0 --> s1: create
    s1 --> s2: [kind == 1]
    s1 --> s2: [kind == 4]
    s1 --> s2: [kind == 5 || kind == 8]
    s1 --> s2: [kind == 17]
    s1 --> s2
    s2 --> s2: set-font
    s2 --> s3: destroy
    s0 --> s0: destroy
    s3 --> s0: [kind == 0x43]
    s3 --> s0: [kind == 4]
    s3 --> s0: [kind == 0x40]
    s3 --> s0: [kind == 0x41]
    s3 --> s0: [kind == 0x45]
    s3 --> s0: [kind == 9]
    s3 --> s0: [kind == 0x47]
    s3 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Slot unused |  | initial | The control slot holds only its own index. Nothing is drawn. |  |
| Initialise by kind |  | choice | The resource kind decides how size and extra fields are filled. |  |
| Control in use |  | normal | The control is drawn and hit tested each frame until it is destroyed. |  |
| Release by kind |  | choice | The control kind decides which owned resource is released first. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Slot unused | create | `!resource_valid \|\| !slot_ok` | Slot unused | Unknown resource or no free slot: the caller gets -1. | `ret = -1` | `d2_AllocateElement` | `0x004699e3` |
| 1 | Slot unused | create |  | Initialise by kind | Position, clip rectangle and default font are stored and the resource reference count is raised. Kind 8 controls are marked clickable. | `ret = 1`<br>`released = 0` | `d2_ResolveResourceEntry` `d2_AddRefcount` | `0x00469a0e` |
| 2 | Initialise by kind | automatic | `kind == 1` | Control in use | A picture takes its width and height from the resource header. |  |  | `0x00469ad0` |
| 3 | Initialise by kind | automatic | `kind == 4` | Control in use | An animation gets a playback slot and takes its size from the resource header. |  | `d2_AllocAnimationSlot` | `0x00469af3` |
| 4 | Initialise by kind | automatic | `kind == 5 \|\| kind == 8` | Control in use | A shape bank control starts at frame d2_ResourceOffset and takes its size from that frame. Its hover fields are reset. |  | `d2_GetBankEntry` | `0x00469b7e` |
| 5 | Initialise by kind | automatic | `kind == 17` | Control in use | Kind 17 takes its size from the resource at +0xc and +0xe. What kind 17 displays was not established. |  |  | `0x00469b45` |
| 6 | Initialise by kind | automatic |  | Control in use | Other kinds need no extra setup here. |  |  | `0x00469bf2` |
| 7 | Control in use | set-font |  | Control in use | The font is stored in the control and, for a window (0x40) or an input field (0x41), also in the window or field record it stands for. |  |  | `d2_AssignElementFont.c:15` |
| 8 | Control in use | destroy |  | Release by kind | A used control is being removed from the screen. |  |  | `d2_DestroyGuiElement.c:65` |
| 9 | Slot unused | destroy |  | Slot unused | Destroying an unused slot does nothing. |  |  | `d2_DestroyGuiElement.c:62` |
| 10 | Release by kind | automatic | `kind == 0x43` | Slot unused | Kind 0x43 owns a heap block in its data field, which is freed. | `released = kind` | `m_FreeTracked` | `d2_DestroyGuiElement.c:66` |
| 11 | Release by kind | automatic | `kind == 4` | Slot unused | The animation playback slot is given back. | `released = kind` | `d2_FreeAnimationSlot` `d2_DecrementRefcount` | `d2_DestroyGuiElement.c:71` |
| 12 | Release by kind | automatic | `kind == 0x40` | Slot unused | The window record this control stands for is released. | `released = kind` | `d2_DestroyElementWindow` | `d2_DestroyGuiElement.c:74` |
| 13 | Release by kind | automatic | `kind == 0x41` | Slot unused | The input field record is cleared. If it had the keyboard focus the focus is dropped. | `released = kind` | `d2_DecrementRefcount` | `d2_DestroyGuiElement.c:77` |
| 14 | Release by kind | automatic | `kind == 0x45` | Slot unused | The slider's own surface is destroyed. | `released = kind` | `d2_DestroySurface` | `d2_DestroyGuiElement.c:88` |
| 15 | Release by kind | automatic | `kind == 9` | Slot unused | Kind 9 clears the back pointer its parent keeps to it. | `released = kind` | `d2_DecrementRefcount` | `d2_DestroyGuiElement.c:91` |
| 16 | Release by kind | automatic | `kind == 0x47` | Slot unused | Kind 0x47 owns a buffer, which is freed. | `released = kind` | `m_FreeTracked` | `d2_DestroyGuiElement.c:96` |
| 17 | Release by kind | automatic |  | Slot unused | Common tail for every kind: kinds below 0x40 drop their resource reference, the control leaves its parent's child list and the z order, and its screen area is marked for redraw. |  | `d2_DecrementRefcount` `d2_QueueDirtyRect` `d2_AddDirtyRect` | `d2_DestroyGuiElement.c:103` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | d2_CreateElementCore(x, y, resource) | A screen adds a picture, button, animation or other control from a resource. |
| `set-font` | d2_AssignElementFont(id, font) | A screen changes the font of a text carrying control. |
| `destroy` | d2_DestroyGuiElement(slot) | A screen removes one control, or a window being closed removes its controls. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `resource_valid` | input | bool | 1 |  | The resource id is not above d2_ResourceCount. |
| `slot_ok` | input | bool | 1 |  | d2_AllocateElement returned an index below the table limit (0x400, 0x300 in GOLDDETL and GOLD). |
| `kind` | input | int | 5 | 1 = 1 picture, 4 = 4 animation, 5 = 5 shape bank, 8 = 8 shape bank button, 9 = 9, 17 = 17, 64 = 0x40 window, 65 = 0x41 input field, 67 = 0x43, 69 = 0x45 slider, 71 = 0x47 | Control kind. |
| `released` | output | int | 0 |  | Kind specific release path taken on destroy (the kind value, 0 for none). |
| `ret` | output | int | 0 |  | Return value of the create call (1 stands for a slot index). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_CreateElementCore` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004699c0` | [`d2_CreateElementCore.c`](../../../../src/Develop/Units/d2.v1/d2_CreateElementCore.c) |
| `d2_DestroyGuiElement` | C source | RELOC | GOLD `0x0046e700` | [`d2_DestroyGuiElement.c`](../../../../src/Develop/Units/d2.v1/d2_DestroyGuiElement.c) |
| `d2_AssignElementFont` | C source | RELOC | GOLD `0x004760a0` | [`d2_AssignElementFont.c`](../../../../src/Develop/Units/d2.v1/d2_AssignElementFont.c) |

## Notes

- d2_CreateElementCore is SIZE_MISMATCH in GOLDTL and GOLDDETL. The kind switch was read from the GOLDTL jump table at 0x00469bfc: kind 1 to 0x469ad0, 4 to 0x469af3, 5 and 8 to 0x469b7e, 17 to 0x469b45, all others to 0x469bf2. Field writes inside each case were taken from the C body.
- GOLD twin of the create path is d2_CreateGuiElement (0x0046cb10, status STUB, 608 bytes). Its C body shows the same kind switch with 0x2ec byte controls; it was not checked against the GOLD binary.
- In d2_DestroyGuiElement every kind case continues into the common tail (lines 103 to 148). The model shows the tail only on the default row.
- d2_DestroyGuiElement is the GOLD destructor (RELOC). The add-on editions call d2_DestroyElement, which was not read in this part.

# GUI control slot lifecycle by kind

Generated from [`data/ui/ui-element-lifecycle.json`](../../data/ui/ui-element-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [GUI window slot lifecycle](ui-window-lifecycle.md)

Controls live in the d2_Controls table. Creation resolves a resource id to its data and kind and fills kind specific fields. Destruction releases what the kind owns, removes the control from its parent list and from the z order, marks its rectangle dirty and clears the slot.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-element-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 4 | 18 | `d2_Controls[i].used` |

Reviewed: a second reader compared every transition with the code.

![GUI control slot lifecycle by kind](../../svg/ui/ui-element-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "Slot unused" as s0
    state "Initialise by kind" as s1
    state "Control in use" as s2
    state "Release by kind" as s3
    [*] --> s0
    s0 --> s0: create [!resource_valid]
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
| 0 | Slot unused | create | `!resource_valid` | Slot unused | Unknown resource: the caller gets -1 before any slot is taken. | `ret = -1` |  | `0x004699e3` |
| 1 | Slot unused | create |  | Initialise by kind | A slot is taken, then position, clip rectangle and default font are stored and the resource reference count is raised. Kind 8 controls are marked clickable. The slot limit test never fails, see notes. | `ret = 1`<br>`released = 0` | `d2_AllocateElement` `d2_ResolveResourceEntry` `d2_AddRefcount` | `0x00469a0e` |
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
| `kind` | input | int | 5 | 1 = 1 picture, 4 = 4 animation, 5 = 5 shape bank, 8 = 8 shape bank button, 9 = 9, 17 = 17, 64 = 0x40 window, 65 = 0x41 input field, 67 = 0x43, 69 = 0x45 slider, 71 = 0x47 | Control kind. |
| `released` | output | int | 0 |  | Kind specific release path taken on destroy (the kind value, 0 for none). |
| `ret` | output | int | 0 |  | Return value of the create call (1 stands for a slot index). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_CreateElementCore` | native disassembly | NEAR_MATCHING | GOLDTL `0x004699c0` | [`d2_CreateElementCore.c`](../../../../src/Develop/Units/d2.v1/d2_CreateElementCore.c) |
| `d2_DestroyGuiElement` | C source | RELOC | GOLD `0x0046e700` | [`d2_DestroyGuiElement.c`](../../../../src/Develop/Units/d2.v1/d2_DestroyGuiElement.c) |
| `d2_AssignElementFont` | C source | RELOC | GOLD `0x004760a0` | [`d2_AssignElementFont.c`](../../../../src/Develop/Units/d2.v1/d2_AssignElementFont.c) |

## Sub-machines

- [2D resource reference count](ui-d2-resource-refcount.md): Each 0x54-byte entry of d2_FileObjTable (one interface image or sprite resource) counts how many GUI controls use it at +0x40 and stores the game tick of the last new use at +0x48. Creating a control, field, text button, form item or backdrop raises the count; d2_DecrementRefcount lowers it. A sub-image entry (kind 5 or 8 with offset 0) counts on its parent entry (+0x4c) instead.

## Notes

- The slot limit test cannot reject. d2_FindFreeElementSlot scans slots 0 to 0x3fe and returns -1 when all are used (GOLDTL 0x0046593e); d2_AllocateElement passes the -1 on (0x0046989a). d2_CreateElementCore then compares the index with 0x400 signed (cmp and jl at 0x004699fa), so -1 passes and the control is written to index -1, the 0x2f4 bytes before d2_Controls, and the call returns -1. With a full table the caller still gets -1, but memory before the table is overwritten.
- d2_CreateElementCore is SIZE_MISMATCH in GOLDTL and GOLDDETL. The kind switch was read from the GOLDTL jump table at 0x00469bfc: kind 1 to 0x469ad0, 4 to 0x469af3, 5 and 8 to 0x469b7e, 17 to 0x469b45, all others to 0x469bf2. The field writes were checked in the GOLDTL listing and match the C body: the common part 0x00469a1e to 0x00469ab5 (+8, +0xc, kind +0x20, position, clip +0x28 to +0x34, +0x24 = 2, font +0x84, +0x5c = 1 for kind 8, +0x1e4 = -1, +0x1e8 = +0x1ec = 0), kind 1 and 4 size from header +6 and +8 (4 also gets d2_AllocAnimationSlot(x, y, data, 0) in +0x88), kind 17 size from signed +0xc and +0xe and +0x88 = 2, kind 5 and 8 +0x88 = d2_ResourceOffset, size from the bank entry +2 and +6, +0x1dc = +0x1e0 = -1, +0x1d4 and +0x1d8 from header +6 and +8, bytes +0x7c and +0x7d = 8.
- GOLD twin of the create path is d2_CreateGuiElement (0x0046cb10, status STUB, 608 bytes). The GOLD listing has the same guards and kind switch (jump table 0x0046cd40, same kind map) with 0x2ec byte controls and a slot limit of 0x300. The fields differ in layout: 16 bit x, y, width and height at +0x10 to +0x16, clip words +0x1e to +0x24, kind at +0x18, mode +0x1c = 2, clickable +0x4c for kind 8, payload at +0x78; picture and animation sizes come from header +0x2c and +0x2e, the shape bank size from entry +6 and +0xa.
- In GOLD the d2_AddDirtyRect that d2_DestroyGuiElement calls for a control without an active window (0x0046e899) is the per page repair list adder at GOLD 0x00468ea0 (machine ui-d2-gold-dirty-rect-pages; C bodies d2_AddSlotDirtyRect.c and GOLD.d2_AddDirtyRect.c, which agree), not the owner list function of the add-on editions. The GOLD body of GOLD.d2_AddDirtyRect.c was compared with the native code: same 0x300 capacity test, clipping, even left edge and skip of the area 0x00fb9060..0x00fb906c.
- In d2_DestroyGuiElement every kind case continues into the common tail (lines 103 to 148). The model shows the tail only on the default row.
- d2_DestroyGuiElement is the GOLD destructor (RELOC). The add-on editions call d2_DestroyElement (GOLDTL 0x0046b2b0, RELOC), modelled in ui-element-destroy; it has the same kind switch except that it has no teardown for kind 0x45 and releases a surface at +0x8c for kind 0x47.

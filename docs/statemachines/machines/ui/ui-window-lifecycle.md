# GUI window slot lifecycle

Generated from [`data/ui/ui-window-lifecycle.json`](../../data/ui/ui-window-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

A window is one of 96 records in d2_Windows plus one control of kind 0x40 that represents it. d2_CreateWindow claims the first unused record, allocates the surfaces the flags ask for and makes the window current. d2_CloseWindow destroys the representing control, which releases the record.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-window-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 3 | 8 | `d2_Windows[i].used (+0x290)` |

![GUI window slot lifecycle](../../svg/ui/ui-window-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "Record unused" as s0
    state "Claim record and resources" as s1
    state "Window in use" as s2
    [*] --> s0
    s0 --> s1: create
    s1 --> s0: [!slot_free]
    s1 --> s0: [(flags & 0x11000) && !surface_ok]
    s1 --> s2
    s2 --> s0: close
    s0 --> s0: close
    s2 --> s0: close-all
    s0 --> s0: close-all
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record unused | `0` | initial | The window record is available. Nothing is drawn for it. |  |
| Claim record and resources |  | choice | The create call looks for a free record and allocates optional surfaces. |  |
| Window in use | `1` | normal | The window is drawn every frame and can hold child controls and text. It is the current window right after creation. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record unused | create |  | Claim record and resources | Some dialog or HUD part asks for a new window. A running counter of created windows is advanced. | `open_counter = open_counter >= 0x60 ? 1 : open_counter + 1` |  | `d2_CreateWindow.c:103` |
| 1 | Claim record and resources | automatic | `!slot_free` | Record unused | All 96 window records are taken. The caller gets -1 and no window appears. | `ret = -1` |  | `d2_CreateWindow.c:113` |
| 2 | Claim record and resources | automatic | `(flags & 0x11000) && !surface_ok` | Record unused | A background, overlay or effect surface could not be created. The call gives up and returns 0; the record keeps the fields already written but is not marked used. | `ret = 0` | `d2_CreateSurface` | `0x0046ea58` |
| 3 | Claim record and resources | automatic |  | Window in use | The record is filled, a kind 0x40 control is allocated for it, child storage is reserved and optional icons (flag 8, flag 0x20) and text storage (flag 0x10) are added. The return value is the id of that control. | `ret = 1` | `d2_AllocateElement` `m_alloc` `d2_AddElementToWindow` | `0x0046eb0d` |
| 4 | Window in use | close |  | Record unused | The window is closed by destroying its control. The kind 0x40 branch of the control destructor releases the window record (d2_DestroyGuiElement.c:74 in GOLD). | `ret = 1` | `d2_DestroyElement` `d2_DestroyElementWindow` | `d2_CloseWindow.c:32` |
| 5 | Record unused | close |  | Record unused | Closing a window that is not in use does nothing and reports 0. | `ret = 0` |  | `d2_CloseWindow.c:36` |
| 6 | Window in use | close-all |  | Record unused | Every used record is closed in index order, for example when a whole screen is torn down. |  | `d2_CloseWindow` | `d2_CloseAllWindows.c:14` |
| 7 | Record unused | close-all |  | Record unused | All windows are being closed and this record is not in use, so it is skipped. |  |  | `d2_CloseAllWindows.c:13` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | d2_CreateWindow(x, y, w, h, flags) | A dialog, panel or HUD part needs a new window to put controls and text into. |
| `close` | d2_CloseWindow(index) | The owner of a window is done with it. |
| `close-all` | d2_CloseAllWindows() | A whole screen is torn down and every window goes with it. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slot_free` | input | bool | 1 |  | One of the 96 records has used == 0. |
| `flags` | input | int | 4116 |  | Window flags argument. |
| `surface_ok` | input | bool | 1 |  | d2_CreateSurface returned a surface. |
| `open_counter` | internal | int | 0 | 0..96 | d2_OpenWindowCount, wraps from 0x60 to 1. |
| `ret` | output | int | 0 |  | Return value of the last call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_CreateWindow` | native disassembly | NEAR_MATCHING | GOLDTL `0x0046e940` | [`d2_CreateWindow.c`](../../../../src/Develop/Units/d2.v1/d2_CreateWindow.c) |
| `d2_CloseWindow` | C source | RELOC | GOLDTL `0x0046f280` | [`d2_CloseWindow.c`](../../../../src/Develop/Units/d2.v1/d2_CloseWindow.c) |
| `d2_CloseAllWindows` | C source | RELOC | GOLDTL `0x0046f490` | [`d2_CloseAllWindows.c`](../../../../src/Develop/Units/d2.v1/d2_CloseAllWindows.c) |
| `d2_DestroyGuiElement` | C source | RELOC | GOLD `0x0046e700` | [`d2_DestroyGuiElement.c`](../../../../src/Develop/Units/d2.v1/d2_DestroyGuiElement.c) |

## Sub-machines

- [GUI control slot lifecycle by kind](ui-element-lifecycle.md): Controls live in the d2_Controls table. Creation resolves a resource id to its data and kind and fills kind specific fields. Destruction releases what the kind owns, removes the control from its parent list and from the z order, marks its rectangle dirty and clears the slot.

## Notes

- d2_CreateWindow is NEAR_MATCHING in GOLDTL and GOLDDETL. The call order (three d2_CreateSurface calls, d2_ClearSurface, d2_AllocateElement, m_alloc, three d2_AddElementToWindow calls, m_alloc) was confirmed in the GOLDTL listing. Flag tests and field writes were taken from the C body.
- Flags seen in the body: 1 translucent (alpha 0.65, plus overlay surface with 0x1000), 4 border resource, 8 icon at the top left, 0x10 text storage, 0x20 two scroll icons at the right edge, 0x200 scrolling content, 0x1000 own background surface, 0x10000 effect surface.
- Small owners that only close their window and reset the stored id to -1: d2_CloseInventoryPanel (d2_CloseWindow), d2_CloseExpelWorkersWindow (GOLD, through d2_FreeWindowSlot) and d2_CloseAllEntityStatusPopups (32 ids, d2_CloseWindow).
- d2_CreateWindow returns the control id while d2_CloseWindow takes an index into the window table. How callers convert between the two was not traced.
- GOLD uses 0x3c4 byte records (d2_CloseWindow GOLD 0x00472cd0), the add-on editions 0x3cc bytes.

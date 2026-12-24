# GUI element destroy by control kind

Generated from [`data/ui/ui-element-destroy.json`](../../data/ui/ui-element-destroy.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Releases one GUI control slot. The control kind selects a kind specific teardown, then the common part drops the resource reference, removes the id from its parent window's child list, marks the screen area dirty, removes the control from the Z order stack and clears the 0x2f4 byte slot.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-element-destroy)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 11 | `d2_Controls[id].kind (control +0x20), d2_Controls[id].value_004 (in use)` |

Reviewed: a second reader compared every transition with the code.

![GUI element destroy by control kind](../../svg/ui/ui-element-destroy.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "0 Slot free" as s0
    state "Slot in use" as s1
    state "switch (kind)" as s2
    state "Common release" as s3
    [*] --> s0
    s0 --> s1: create
    s0 --> s0: destroy
    s1 --> s2: destroy
    s2 --> s3: [kind == 0x43]
    s2 --> s3: [kind == 4]
    s2 --> s3: [kind == 0x40]
    s2 --> s3: [kind == 0x41]
    s2 --> s3: [kind == 9]
    s2 --> s3: [kind == 0x47]
    s2 --> s3
    s3 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Slot free | `0` | initial | Control +0x04 is 0. The slot holds only its own id at +0x00. |  |
| Slot in use |  | normal | Control +0x04 is nonzero. |  |
| switch (kind) |  | choice | Kind specific teardown selected by control +0x20. |  |
| Common release |  | choice | Steps that run for every kind after the switch. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Slot free | create |  | Slot in use | A dialog or HUD part created a control in this slot. That happens outside this function. | `teardown = 0`<br>`resourceReleased = 0`<br>`selectionCleared = 0` |  | `d2_DestroyElement.c:186` |
| 1 | 0 Slot free | destroy |  | 0 Slot free | The slot holds no control, so there is nothing to destroy. |  |  | `d2_DestroyElement.c:186` |
| 2 | Slot in use | destroy |  | switch (kind) | Slot in use: read the kind and enter the switch. | `teardown = 0`<br>`resourceReleased = 0`<br>`selectionCleared = 0` |  | `d2_DestroyElement.c:189` |
| 3 | switch (kind) | automatic | `kind == 0x43` | Common release | Text control: free the buffer at +0x88 when present. | `teardown = 1` | `m_FreeTracked` | `d2_DestroyElement.c:191` |
| 4 | switch (kind) | automatic | `kind == 4` | Common release | Animation control: release the animation slot in +0x88. | `teardown = 2` | `d2_ClearAnimationSlot` | `d2_DestroyElement.c:196` |
| 5 | switch (kind) | automatic | `kind == 0x40` | Common release | Window control: destroy the window with index +0x88. | `teardown = 3` | `d2_DestroyWindow` | `d2_DestroyElement.c:199` |
| 6 | switch (kind) | automatic | `kind == 0x41` | Common release | An input field is removed, and the player can no longer type into it. If its record d2_UiFields[+0x88] is the selected control, the selection is cleared. The record's definition reference is dropped unless it is -1, and the record is zeroed. | `teardown = 4`<br>`selectionCleared = isSelectedField` | `d2_SubRefcount` | `d2_DestroyElement.c:202` |
| 7 | switch (kind) | automatic | `kind == 9` | Common release | Text button: field +0x3c4 of the parent window is set to 0. | `teardown = 5` |  | `d2_DestroyElement.c:213` |
| 8 | switch (kind) | automatic | `kind == 0x47` | Common release | Bitmap element: release the surface at +0x8c when present. | `teardown = 6` | `d2_ReleaseSurface` | `d2_DestroyElement.c:219` |
| 9 | switch (kind) | automatic |  | Common release | Any other kind has no special teardown. |  |  | `d2_DestroyElement.c:224` |
| 10 | Common release | automatic |  | 0 Slot free | Kinds below 0x40 drop the resource reference at +0x08. With a parent window the id is removed from the child id list (+0x28, count +0x2c) and the count is decremented. When the owner at +0x50 has a nonzero field +0x198 the control rectangle is added as a dirty rect. The control is removed from d2_ZOrderStack. If the id was the highest allocated id that counter drops by one. The slot is zeroed and its id written back. | `resourceReleased = kind < 0x40`<br>`destroyed++` | `d2_SubRefcount` `d2_AddDirtyRect` | `d2_DestroyElement.c:227` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | A create function fills the slot | Outside this function. Sets control +0x04 nonzero. |
| `destroy` | d2_DestroyElement(id) | A screen or widget removes one of its controls, for example when a dialog closes. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 9 | 4 = 4 animation, 9 = 9 text button, 64 = 0x40 window, 65 = 0x41 field, 67 = 0x43 text, 71 = 0x47 bitmap element | Control kind at +0x20. |
| `isSelectedField` | input | bool | 0 |  | For kind 0x41: tp_d2_SelectedControl points to this control's field record. |
| `teardown` | output | int | 0 | 0 = none, 1 = free text buffer, 2 = clear animation slot, 3 = destroy window, 4 = release field record, 5 = clear parent button link, 6 = release surface | Kind specific step taken. |
| `resourceReleased` | output | bool | 0 |  | d2_SubRefcount was called on the control's resource (+0x08). |
| `selectionCleared` | output | bool | 0 |  | tp_d2_SelectedControl was reset to 0. |
| `destroyed` | output | int | 0 |  | Number of slots cleared. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_DestroyElement` | C source | RELOC | GOLDTL `0x0046b2b0` | [`d2_DestroyElement.c`](../../../../src/Develop/Units/d2.v1/d2_DestroyElement.c) |

## Notes

- The Z order loop scans indices 0 to capacity - 2, so the test for the last index inside the loop can never be true.
- The child list search never fails safely: when the id is not in the parent's list the loop ends with i = n, the decrement makes it n - 1, and the code removes the last child id and decrements the count anyway (lines 80 to 88). When the id is found, the memmove copies (n - i) entries, one more than remain after it.
- The names of kinds 4 and 0x41 are inferred from the teardown calls. control_kinds.h names only 9, 0x40, 0x43, 0x46 and 0x47.
- Same code in GOLDDETL (0x0045e930). GOLD uses d2_DestroyElement (0x0046e700, RELOC, so its C body is proven), which has the same switch with three differences: kind 0x45 also has a teardown (d2_ReleaseSurface of the surface at +0x98), kind 0x47 frees a buffer at +0x7c with m_FreeTracked and clears it instead of releasing a surface at +0x8c, and the Z order stack holds 0x300 entries (last index 0x2ff, which the loop also cannot reach). The common part (resource reference for kinds below 0x40, child list removal, dirty rectangle, highest id update, slot clear) is the same.

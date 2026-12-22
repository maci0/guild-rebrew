# Form slot

Generated from [`data/ui/ui-d2-form-slot.json`](../../data/ui/ui-d2-form-slot.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Every dialog is built from a .form file into one of the 0x30 records of d2_Forms (0x2bc bytes each). d2_LoadForm reads the file, claims the first slot from 1 up whose window count is 0, creates the form's windows and controls, marks the slot used and makes it the current form. d2_DestroyForm (GOLD: d2_FreeWindowSlot) closes the windows from last to first, releases the two page surfaces and zeroes the record. d2_LoadFormDirect sets a one-shot flag so the next load takes the name as a full path instead of a name under the forms directory.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-form-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 8 | `d2_Forms[slot].used` |

Reviewed: a second reader compared every transition with the code.

![Form slot](../../svg/ui/ui-d2-form-slot.svg)

```mermaid
stateDiagram-v2
    state "Free" as s0
    state "In use" as s1
    [*] --> s0
    s0 --> s1: load [file_ok && slot_free]
    s0 --> s1: load-direct [file_ok && slot_free]
    s0 --> s0: load [!file_ok]
    s0 --> s0: load [file_ok && !slot_free]
    s0 --> s0: load-direct [!file_ok]
    s0 --> s0: load-direct [file_ok && !slot_free]
    s1 --> s0: destroy
    s0 --> s0: destroy
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Free | `0` | initial | The record is zero. |  |
| In use | `1` | normal | The slot holds a loaded form with its windows and controls, its name at +0x234 and its own index at +0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Free | load | `file_ok && slot_free` | In use | The file (version 2 with 0x101c byte records, or the older 0xed4 byte layout) is read, one window per record is created and counted, the slot is marked used, d2_CurrentFormIndex is set to it and the form is moved back inside the viewport when it sticks out on the right. | `used = 1`<br>`windows = file_windows`<br>`direct = 0` | `vfs_Tfopen` `vfs_ReadData` `CloseVfsStream` `d2_PositionControl` | `d2_LoadForm.c:668` |
| 1 | Free | load-direct | `file_ok && slot_free` | In use | The flag is set, the load opens the name as a path and clears the flag again. | `direct = 1`<br>`used = 1`<br>`windows = file_windows`<br>`direct = 0` |  | `d2_LoadFormDirect.c:8` |
| 2 | Free | load | `!file_ok` | Free | The file is missing: an error text is formatted into a local buffer and -1 is returned. The direct flag stays as it was. |  |  | `d2_LoadForm.c:402` |
| 3 | Free | load | `file_ok && !slot_free` | Free | All slots up to 0x2f have windows: -1 is returned after the file was already read into the record buffer. |  |  | `d2_LoadForm.c:431` |
| 4 | Free | load-direct | `!file_ok` | Free | The raw path is missing: -1 is returned and the direct flag stays set, so the next ordinary load also opens its name as a raw path. The only clear of the flag is on success (0x00471098). | `direct = 1` |  | `0x004708f7` |
| 5 | Free | load-direct | `file_ok && !slot_free` | Free | All slots up to 0x2f have windows: -1 is returned and the direct flag stays set, with the same effect on the next ordinary load. | `direct = 1` |  | `0x004709c4` |
| 6 | In use | destroy |  | Free | Windows are closed from last to first, the two page surface pairs are released and the 700 byte record is zeroed. | `used = 0`<br>`windows = 0` | `d2_CloseWindow` `d2_ReleaseSurface` | `d2_DestroyForm.c:27` |
| 7 | Free | destroy |  | Free | The slot is not in use and nothing happens. |  |  | `d2_DestroyForm.c:22` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `load` | d2_LoadForm(x, y, name) | A dialog opens its form. Returns the slot index or -1. |
| `load-direct` | d2_LoadFormDirect(x, y, path) | Same as load with a full path. |
| `destroy` | d2_DestroyForm(slot) | The dialog closes its form (GOLD: d2_FreeWindowSlot). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `used` | internal | bool | 0 |  | Slot +0x190. Set by the load together with +0x19c and +0x1a0; tested by d2_DestroyForm, d2_SetFormTextures and d2_MarkDialogFormControls. |
| `windows` | internal | int | 0 | 0..96 | Slot +0x184, the number of windows the form created. The slot scan treats a slot with 0 windows as free. |
| `direct` | internal | bool | 0 |  | d2_LoadFormDirectFlag (0x772560). When set the form name is opened as given; otherwise the forms directory prefix and .form are added. |
| `file_ok` | input | bool | 1 |  | vfs_Tfopen found the form file. |
| `slot_free` | input | bool | 1 |  | The scan from slot 1 found a slot with window count 0 below 0x30. |
| `file_windows` | input | int | 1 | 0.. | Number of window records in the form file. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_LoadForm` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00470820` | [`d2_LoadForm.c`](../../../../src/Develop/Units/d2.v1/d2_LoadForm.c) |
| `d2_LoadFormDirect` | C source | RELOC | GOLDTL `0x00471160` | [`d2_LoadFormDirect.c`](../../../../src/Develop/Units/d2.v1/d2_LoadFormDirect.c) |
| `d2_DestroyForm` | C source | RELOC | GOLDTL `0x00471e30` | [`d2_DestroyForm.c`](../../../../src/Develop/Units/d2.v1/d2_DestroyForm.c) |
| `d2_FreeWindowSlot` | C source | RELOC | GOLD `0x004758e0` | [`d2_FreeWindowSlot.c`](../../../../src/Develop/Units/d2.v1/d2_FreeWindowSlot.c) |

## Notes

- Native check of GOLDTL 0x470820 (SIZE_MISMATCH): the scan reads [0x1038580] (slot 1 +0x184) and steps by 0x2bc while the next slot's dword is not 0, giving up at 0x1040604 or when the index reaches 0x30; afterwards +0x190, +0x19c and +0x1a0 of the slot are set to 1 (0x471071), d2_CurrentFormIndex 0x772534 gets the slot (0x471092) and 0x772560 is cleared (0x471098).
- Slot 0 is never handed out by the load.
- The scan tests the window count at +0x184, not the used flag at +0x190. A form file with no window records would leave its slot looking free to the next load while it is marked used.
- The range checks in d2_DestroyForm (index > 0x30 and then index < 1) and d2_FreeWindowSlot (index > 0x30 && index < 1) can never reject an index, so a negative or too large index reaches the record access.
- GOLD d2_LoadForm (0x4741e0) is a STUB and was not used for this description.

# Display mode teardown (Gold)

Generated from [`data/engine3d/dd-display-mode-release.json`](../../data/engine3d/dd-display-mode-release.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Display device and options](map-engine3d-device.md)

Gold only: the display layer keeps a mode number at 0x14635ac. dd_ReleaseDisplayResources first steps an active mode down to its released base mode (4 to 3, 2 to 1) and then frees what that base mode owns: COM objects for the DirectDraw based modes 3 and 1, a GDI object for mode 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/dd-display-mode-release)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 5 | 10 | `int at 0x14635ac (Gold)` |

Reviewed: a second reader compared every transition with the code.

![Display mode teardown (Gold)](../../svg/engine3d/dd-display-mode-release.svg)

```mermaid
stateDiagram-v2
    state "Mode 4 active" as s0
    state "Mode 3 released" as s1
    state "Mode 2 active" as s2
    state "Mode 1 released" as s3
    state "Mode 0" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: release
    s1 --> s1: release
    s2 --> s3: release
    s3 --> s3: release
    s4 --> s4: release
    any_state --> s0: enter-mode-4
    any_state --> s2: enter-mode-2
    any_state --> s4: enter-mode-0
    any_state --> s1: enter-mode-3
    any_state --> s3: enter-mode-1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Mode 4 active | `4` | initial | Exclusive fullscreen with a software drawn memory picture (setup sets mem_picture for modes 2 and 4, and its caller forces software drawing for 0, 2 and 4). Release first steps it down to mode 3. |  |
| Mode 3 released | `3` | normal | Exclusive fullscreen. Release frees the object at 0x631210, sets the cooperative level of the DirectDraw object at 0x631204 back to normal (method 20 with flag 8), releases it and the object at 0x631200 and frees the buffer at 0x1463584. |  |
| Mode 2 active | `2` | normal | A DirectDraw window with a software drawn memory picture. Release first steps it down to mode 1. |  |
| Mode 1 released | `1` | normal | A DirectDraw window. Release frees the five COM objects at 0x631214, 0x631210, 0x631208, 0x631204 and 0x631200 and the buffer at 0x1463584. |  |
| Mode 0 | `0` | normal | A GDI window whose picture is a DIB section in memory. Release only deletes that GDI object. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Mode 4 active | release |  | Mode 3 released | The objects at 0x631210, 0x631204 and 0x631200 are released. Before its release, method 20 of the object at 0x631204 is called with the object at 0x1463574 and 8, and a failure is logged. | `mode = 3` | `Release` `m_FreeTracked` `d3d_LogResultError` | `dd_RestoreAllSurfacesIfActive.c:31` |
| 1 | Mode 3 released | release |  | Mode 3 released | Releasing again is harmless: every pointer is tested before use. |  | `Release` `m_FreeTracked` | `dd_RestoreAllSurfacesIfActive.c:40` |
| 2 | Mode 2 active | release |  | Mode 1 released | The objects at 0x631214, 0x631210, 0x631208, 0x631204 and 0x631200 are released in that order and the tracked buffer at 0x1463584 freed. | `mode = 1` | `Release` `m_FreeTracked` | `dd_RestoreAllSurfacesIfActive.c:35` |
| 3 | Mode 1 released | release |  | Mode 1 released | Releasing again is harmless: every pointer is tested before use. |  | `Release` `m_FreeTracked` | `dd_RestoreAllSurfacesIfActive.c:67` |
| 4 | Mode 0 | release |  | Mode 0 | The GDI object at 0x14650e0 is deleted. |  | `DeleteObject` | `dd_RestoreAllSurfacesIfActive.c:98` |
| 5 | any state | enter-mode-4 |  | Mode 4 active | dd-gold-display-mode-setup stores mode 4 at the start of the setup. This machine only releases it. | `mode = 4` |  | `0x0041d30c` |
| 6 | any state | enter-mode-2 |  | Mode 2 active | dd-gold-display-mode-setup stores mode 2 at the start of the setup. This machine only releases it. | `mode = 2` |  | `0x0041d30c` |
| 7 | any state | enter-mode-0 |  | Mode 0 | dd-gold-display-mode-setup stores mode 0 at the start of the setup. This machine only releases it. | `mode = 0` |  | `0x0041d30c` |
| 8 | any state | enter-mode-3 |  | Mode 3 released | dd-gold-display-mode-setup stores mode 3 at the start of the setup. This machine only releases it. | `mode = 3` |  | `0x0041d30c` |
| 9 | any state | enter-mode-1 |  | Mode 1 released | dd-gold-display-mode-setup stores mode 1 at the start of the setup. This machine only releases it. | `mode = 1` |  | `0x0041d30c` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `release` | dd_ReleaseDisplayResources() | The display is shut down or about to be set up again. |
| `enter-mode-4` | mode 4 set up | The display setup GOLD 0x0041d2e0 (dd-gold-display-mode-setup) stores its fourth argument 4 as the mode at 0x0041d30c. |
| `enter-mode-2` | mode 2 set up | The display setup GOLD 0x0041d2e0 (dd-gold-display-mode-setup) stores its fourth argument 2 as the mode at 0x0041d30c. |
| `enter-mode-3` | mode 3 set up | The display setup GOLD 0x0041d2e0 stores its fourth argument 3 as the mode at 0x0041d30c. |
| `enter-mode-1` | mode 1 set up | The display setup GOLD 0x0041d2e0 stores its fourth argument 1 as the mode at 0x0041d30c. |
| `enter-mode-0` | mode 0 set up | The display setup GOLD 0x0041d2e0 (dd-gold-display-mode-setup) stores its fourth argument 0 as the mode at 0x0041d30c. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | internal | int | 4 | 0..4 | Display mode number at 0x14635ac. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `dd_ReleaseDisplayResources` | C source | RELOC | GOLD `0x0041be00` | [`dd_RestoreAllSurfacesIfActive.c`](../../../../src/Develop/Units/d3/dd_RestoreAllSurfacesIfActive.c) |
| `dd_RestoreAllSurfacesIfActive` | C source | EXACT | GOLD `0x0041bdd0` | [`dd_RestoreAllSurfacesIfActive.c`](../../../../src/Develop/Units/d3/dd_RestoreAllSurfacesIfActive.c) |

## Notes

- Every release also clears the int at 0x1463590 and the bytes 0x631222 and 0x631223 (lines 28 to 30).
- The C comment says the native diagnostic names the original file Dd_vesa.c.
- dd_RestoreAllSurfacesIfActive (line 9) returns 1 when the mode is 0 or no object exists at 0x631204. Otherwise it calls method 0x64 / 4 = 25 of that object and returns whether it succeeded. It does not change the mode.
- The mode has two writers in the GOLD image: the display setup GOLD 0x0041d2e0 stores its fourth argument at 0x0041d30c, and this release stores the step down at 0x0041be31; all other references only read it. The meaning of the numbers comes from the setup (dd-gold-display-mode-setup): 0 GDI DIB section, 1 and 2 DirectDraw window, 3 and 4 exclusive fullscreen, with 2 and 4 drawing in software to a memory picture. The method 20 call with flag 8 in mode 3 is SetCooperativeLevel(hwnd, DDSCL_NORMAL) on the DirectDraw object.

# Display mode teardown (Gold)

Generated from [`data/engine3d/dd-display-mode-release.json`](../../data/engine3d/dd-display-mode-release.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Display device and options](map-engine3d-device.md)

Gold only: the display layer keeps a mode number at 0x14635ac. dd_ReleaseDisplayResources first steps an active mode down to its released base mode (4 to 3, 2 to 1) and then frees what that base mode owns: COM objects for the DirectDraw based modes 3 and 1, a GDI object for mode 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/dd-display-mode-release)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 5 | 8 | `int at 0x14635ac (Gold)` |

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
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Mode 4 active | `4` | initial | The active form of mode 3. It releases three COM objects and detaches an object from the main surface, which fits a Direct3D display, but the names are not in the code. |  |
| Mode 3 released | `3` | normal | Mode 3 with its objects released and pointers cleared. |  |
| Mode 2 active | `2` | normal | The active form of mode 1. It owns five COM objects, which fits a plain DirectDraw display with several surfaces. The names are not in the code. |  |
| Mode 1 released | `1` | normal | Mode 1 with its objects released and pointers cleared. |  |
| Mode 0 | `0` | normal | A display without DirectDraw objects. Release only deletes one GDI object, so this is likely a GDI window mode. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Mode 4 active | release |  | Mode 3 released | The objects at 0x631210, 0x631204 and 0x631200 are released. Before its release, method 20 of the object at 0x631204 is called with the object at 0x1463574 and 8, and a failure is logged. | `mode = 3` | `Release` `m_FreeTracked` `d3d_LogResultError` | `dd_RestoreAllSurfacesIfActive.c:31` |
| 1 | Mode 3 released | release |  | Mode 3 released | Releasing again is harmless: every pointer is tested before use. |  | `Release` `m_FreeTracked` | `dd_RestoreAllSurfacesIfActive.c:40` |
| 2 | Mode 2 active | release |  | Mode 1 released | The objects at 0x631214, 0x631210, 0x631208, 0x631204 and 0x631200 are released in that order and the tracked buffer at 0x1463584 freed. | `mode = 1` | `Release` `m_FreeTracked` | `dd_RestoreAllSurfacesIfActive.c:35` |
| 3 | Mode 1 released | release |  | Mode 1 released | Releasing again is harmless: every pointer is tested before use. |  | `Release` `m_FreeTracked` | `dd_RestoreAllSurfacesIfActive.c:67` |
| 4 | Mode 0 | release |  | Mode 0 | The GDI object at 0x14650e0 is deleted. |  | `DeleteObject` | `dd_RestoreAllSurfacesIfActive.c:98` |
| 5 | any state | enter-mode-4 |  | Mode 4 active | dd-gold-display-mode-setup has set up display mode 4. This machine only releases it. | `mode = 4` |  | `dd_RestoreAllSurfacesIfActive.c:31` |
| 6 | any state | enter-mode-2 |  | Mode 2 active | dd-gold-display-mode-setup has set up display mode 2. This machine only releases it. | `mode = 2` |  | `dd_RestoreAllSurfacesIfActive.c:35` |
| 7 | any state | enter-mode-0 |  | Mode 0 | dd-gold-display-mode-setup has set up display mode 0. This machine only releases it. | `mode = 0` |  | `dd_RestoreAllSurfacesIfActive.c:98` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `release` | dd_ReleaseDisplayResources() | The display is shut down or about to be set up again. |
| `enter-mode-4` | mode 4 set up | Display setup code not covered by this machine activates mode 4. |
| `enter-mode-2` | mode 2 set up | Display setup code not covered by this machine activates mode 2. |
| `enter-mode-0` | mode 0 set up | Display setup code not covered by this machine selects mode 0. |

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
- Unknown: the writers of modes 0, 2 and 4, and the official meaning of each number. The state docs give what the released objects suggest.

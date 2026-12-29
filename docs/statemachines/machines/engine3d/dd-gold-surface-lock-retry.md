# Surface lock with lost surface recovery (GOLD)

Generated from [`data/engine3d/dd-gold-surface-lock-retry.json`](../../data/engine3d/dd-gold-surface-lock-retry.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md) / [Drawing buffer lock (GOLD)](dd-gold-drawing-buffer.md)

dd_LockSurfaceFlags locks a DirectDraw surface and, when DirectDraw reports the surface memory as lost (for example after Alt+Tab), restores the surface and tries again.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/dd-gold-surface-lock-retry)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 4 (Micro) | 4 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Surface lock with lost surface recovery (GOLD)](../../svg/engine3d/dd-gold-surface-lock-retry.svg)

```mermaid
stateDiagram-v2
    state "Lock requested" as s0
    state "Restoring a lost surface" as s1
    state "Locked" as s2
    state "Failed" as s3
    [*] --> s0
    s0 --> s2: lock-result [hr == 0]
    s0 --> s1: lock-result [hr == 1]
    s0 --> s3: lock-result
    s1 --> s0: restore-result [restore_ok]
    s1 --> s3: restore-result
    s2 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Lock requested |  | initial | Lock is called with flags 0x801 added to the caller's flags and a 0x7c byte surface description. |  |
| Restoring a lost surface |  | normal | Windows took the video memory away; the surface is asked to reallocate it. |  |
| Locked |  | final | The pixel pointer is returned and bit depth, bytes per pixel, pitch and row step globals describe the surface. |  |
| Failed |  | final | The function returns 0 and the caller cannot draw on this surface now. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Lock requested | lock-result | `hr == 0` | Locked | The picture memory is open and the game can draw into it. |  |  | `dd_LockSurfaceFlags:12` |
| 1 | Lock requested | lock-result | `hr == 1` | Restoring a lost surface | Result 0x887601c2 means the surface was lost, which can be repaired. |  |  | `dd_LockSurfaceFlags:15` |
| 2 | Lock requested | lock-result |  | Failed | Any other error ends the attempt. |  |  | `dd_LockSurfaceFlags:16` |
| 3 | Restoring a lost surface | restore-result | `restore_ok` | Lock requested | The surface has memory again, so the lock is repeated. |  |  | `dd_LockSurfaceFlags:15` |
| 4 | Restoring a lost surface | restore-result |  | Failed | The surface cannot be restored yet, typically while the game is still in the background. |  |  | `dd_LockSurfaceFlags:16` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `lock-result` | Lock returns | DirectDraw answered one Lock call. |
| `restore-result` | Restore returns | DirectDraw answered the Restore call for a lost surface. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hr` | input | int | 0 | 0 = ok, 1 = 0x887601c2 surface lost, 2 = any other error | Result of IDirectDrawSurface::Lock. |
| `restore_ok` | input | bool | 1 |  | Restore (vtable +0x6c) returned 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `dd_LockSurfaceFlags` | C source | RELOC | GOLD `0x0041de30` | [`Dd_vesa.c`](../../../../src/Develop/Units/dd_vesa/Dd_vesa.c) |

## Notes

- In the DirectDraw headers 0x887601c2 is DDERR_SURFACELOST, and flags 0x801 are DDLOCK_WAIT with DDLOCK_NOSYSLOCK. The source does not name them.
- dd_ClearSurface in the same file uses the same loop around Blt (flags 0x1000400) but ignores the Restore result.

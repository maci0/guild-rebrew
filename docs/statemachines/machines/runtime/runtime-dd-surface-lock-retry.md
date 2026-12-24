# GOLD primary surface lock with restore

Generated from [`data/runtime/runtime-dd-surface-lock-retry.json`](../../data/runtime/runtime-dd-surface-lock-retry.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md)

GOLD edition only. dd_LockPrimarySurface locks a DirectDraw surface for direct pixel access. When DirectDraw answers that the surface memory was lost (0x887601c2, which happens after the player switches away from the full screen game), the surface is restored and the lock is tried again.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-dd-surface-lock-retry)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 2 (Feature) | 4 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![GOLD primary surface lock with restore](../../svg/runtime/runtime-dd-surface-lock-retry.svg)

```mermaid
stateDiagram-v2
    state "Not locked" as s0
    state "Lock requested" as s1
    state "Surface locked" as s2
    state "Lock failed" as s3
    [*] --> s0
    s0 --> s1: lock
    s1 --> s2: lock-ok
    s1 --> s1: lock-lost [restore_ok]
    s1 --> s3: lock-lost
    s1 --> s3: lock-error
    s2 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not locked |  | initial | No lock request is running. |  |
| Lock requested |  | normal | The Lock call was made with the wait flag and its answer decides the next step. |  |
| Surface locked |  | final | The caller holds the pixel pointer. Pitch and pixel depth were stored in globals for the drawing routines. |  |
| Lock failed |  | final | The caller gets a null pointer and must skip its drawing. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not locked | lock |  | Lock requested | The surface description size is set to 124 bytes and Lock is called. | `retries = 0`<br>`ret = 0` |  | `dd_LockPrimarySurface:11` |
| 1 | Lock requested | lock-ok |  | Surface locked | The lock succeeded. Pixel depth in bits and bytes, the pitch in bytes and the pitch divided by a global unit are stored for the pixel routines. | `ret = 1` |  | `dd_LockPrimarySurface:20` |
| 2 | Lock requested | lock-lost | `restore_ok` | Lock requested | The surface memory was lost and could be restored, so the lock is asked for again. | `retries++` |  | `dd_LockPrimarySurface:17` |
| 3 | Lock requested | lock-lost |  | Lock failed | The surface was lost and cannot be restored yet, for example because the game is still in the background. |  |  | `dd_LockPrimarySurface:18` |
| 4 | Lock requested | lock-error |  | Lock failed | Any other error ends the attempt at once. |  |  | `dd_LockPrimarySurface:18` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `lock` | dd_LockPrimarySurface(surface) | Drawing code wants to write pixels into the surface. |
| `lock-ok` | Lock returns 0 | DirectDraw granted the lock. |
| `lock-lost` | Lock returns 0x887601c2 | DirectDraw reports that the surface was lost. |
| `lock-error` | Lock returns another error | Any other failure of the lock call. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `restore_ok` | input | bool | 1 |  | Restore() on the surface returns 0. |
| `retries` | internal | int | 0 |  | Lock attempts repeated after a restore. |
| `ret` | output | int | 0 |  | 1 when the pixel pointer was returned, 0 for a null result. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `dd_LockPrimarySurface` | C source | RELOC | GOLD `0x0041ddb0` | [`Dd_vesa.c`](../../../../src/Develop/Units/dd_vesa/Dd_vesa.c) |

## Notes

- The loop has no retry limit. It ends when Lock succeeds, when Restore fails or when Lock fails for another reason.
- Lock and Restore are virtual calls through slots 25 and 27 of the surface interface (dd_LockPrimarySurface:13, dd_LockPrimarySurface:17).
- Only GOLD and GOLDDE have a row for the function. It is called by the software viewport clear and the surface lock (dd_PresentDrawingBuffer:24, dd_LockDrawingBuffer:27).

# UI surface lock state

Generated from [`data/ui/ui-d2-surface-lock.json`](../../data/ui/ui-d2-surface-lock.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

Every 2D surface must be locked before its pixels are read or written and unlocked afterwards. The ready flag in the surface record remembers the lock, so nested lock calls are harmless and an unlock without a lock is refused.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-surface-lock)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 8 | `surface->ready` |

Reviewed: a second reader compared every transition with the code.

![UI surface lock state](../../svg/ui/ui-d2-surface-lock.svg)

```mermaid
stateDiagram-v2
    state "Unlocked" as s0
    state "Locked" as s1
    [*] --> s0
    s0 --> s0: lock [!open]
    s0 --> s1: lock [has_texture]
    s0 --> s0: lock [has_plain_surface && !lock_ok]
    s0 --> s1: lock
    s1 --> s1: lock [!open]
    s1 --> s1: lock
    s1 --> s0: unlock
    s0 --> s0: unlock
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Unlocked | `0` | initial | The pixel pointer is not valid. The graphics device owns the memory. |  |
| Locked | `1` | normal | The surface record holds the pixel pointer, the byte length and the pixel count. Code may read and write pixels. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Unlocked | lock | `!open` | Unlocked | The surface does not exist or was never created. The caller must not draw. | `ret = 0` |  | `d2_LockSurface.c:122` |
| 1 | Unlocked | lock | `has_texture` | Locked | A texture backed surface is locked and its pixel pointer and size are stored. | `ret = 1` |  | `d2_LockSurface.c:128` |
| 2 | Unlocked | lock | `has_plain_surface && !lock_ok` | Unlocked | The device refuses the lock of a plain surface, for example because it is lost. The caller must not draw. | `ret = 0` |  | `d2_LockSurface.c:135` |
| 3 | Unlocked | lock |  | Locked | A plain surface is locked, or the surface has no device object at all and is only marked ready. | `ret = 1` |  | `d2_LockSurface.c:141` |
| 4 | Locked | lock | `!open` | Locked | The open test comes before the ready test, so a locked surface whose open field was cleared also refuses the call. | `ret = 0` |  | `d2_LockSurface.c:121` |
| 5 | Locked | lock |  | Locked | The surface is already locked. The call succeeds without locking twice, so one unlock is enough. | `ret = 1` |  | `d2_LockSurface.c:125` |
| 6 | Locked | unlock |  | Unlocked | The device object is unlocked and the pixel pointer and sizes are cleared. | `ret = 1` |  | `d2_UnlockSurface.c:44` |
| 7 | Unlocked | unlock |  | Unlocked | Nothing is locked, so there is nothing to release. | `ret = 0` |  | `d2_UnlockSurface.c:30` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `lock` | d2_LockSurface(surface) | Drawing code asks for direct access to the pixels. |
| `unlock` | d2_UnlockSurface(surface) | Drawing code is done with the pixels. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `open` | input | bool | 1 |  | The surface pointer is not null and its open field is nonzero. |
| `has_texture` | input | bool | 1 |  | The surface is backed by a texture object (field a). Its lock result is not checked. |
| `has_plain_surface` | input | bool | 0 |  | The surface is backed by a plain surface object (field b). |
| `lock_ok` | input | bool | 1 |  | The plain surface lock call returned 0 or more. |
| `ret` | output | int | 0 | 0..1 | Return value of the last call. 1 means the pixels may be used (lock) or were released (unlock). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_LockSurface` | C source | EXACT | GOLDTL `0x00475fd0` | [`d2_LockSurface.c`](../../../../src/Develop/Units/d2.v1/d2_LockSurface.c) |
| `d2_UnlockSurface` | C source | EXACT | GOLDTL `0x00476060` | [`d2_UnlockSurface.c`](../../../../src/Develop/Units/d2.v1/d2_UnlockSurface.c) |

## Notes

- Line numbers of d2_LockSurface are for the GOLDTL body (lines 115-141). The GOLD body above it uses DirectDraw Lock with an error report, keeps the lock flag at +0x34, has no open test and no failure path: a failed Lock is only logged and the surface is still marked locked with ret 1 (d2_LockSurface.c:79-112, GOLD RELOC).

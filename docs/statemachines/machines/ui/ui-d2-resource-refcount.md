# 2D resource reference count

Generated from [`data/ui/ui-d2-resource-refcount.json`](../../data/ui/ui-d2-resource-refcount.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [GUI window slot lifecycle](ui-window-lifecycle.md) / [GUI control slot lifecycle by kind](ui-element-lifecycle.md)

Each 0x54-byte entry of d2_FileObjTable (one interface image or sprite resource) counts how many GUI controls use it at +0x40 and stores the game tick of the last new use at +0x48. Creating a control, field, text button, form item or backdrop raises the count; d2_DecrementRefcount lowers it. A sub-image entry (kind 5 or 8 with offset 0) counts on its parent entry (+0x4c) instead.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-resource-refcount)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 5 | `d2_FileObjTable[i] +0x40` |

Reviewed: a second reader compared every transition with the code.

![2D resource reference count](../../svg/ui/ui-d2-resource-refcount.svg)

```mermaid
stateDiagram-v2
    state "0 unused" as s0
    state "＞ 0 in use" as s1
    [*] --> s0
    s0 --> s1: add
    s1 --> s1: add
    s1 --> s1: sub [refs ＞ 1]
    s1 --> s0: sub [refs == 1]
    s0 --> s0: sub
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 unused | `0` | initial | No control shows the resource. |  |
| > 0 in use |  | normal | At least one control shows the resource. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 unused | add |  | > 0 in use | The first control that uses the image takes a reference and stamps the time. | `refs++`<br>`last_use = ticks` |  | `d2_AddRefcount.c:30` |
| 1 | > 0 in use | add |  | > 0 in use | Another control uses the same image. | `refs++`<br>`last_use = ticks` |  | `d2_AddRefcount.c:30` |
| 2 | > 0 in use | sub | `refs > 1` | > 0 in use | One of several users goes away. | `refs--` |  | `d2_DecrementRefcount.c:17` |
| 3 | > 0 in use | sub | `refs == 1` | 0 unused | The last user goes away. | `refs--` |  | `d2_DecrementRefcount.c:17` |
| 4 | 0 unused | sub |  | 0 unused | Releasing an unused resource only reports 'd2_SubRefcount: invalid refcount!' as a client message. |  |  | `d2_DecrementRefcount.c:20` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `add` | d2_AddRefcount(i) | A control or backdrop that shows this resource is created (d2_CreateElementCore, d2_CreateGuiElement, d2_CreateField, d2_CreateTextButton, d2_LoadForm, d2_SetBackdropResource and d2_gui.c:37). |
| `sub` | d2_DecrementRefcount(i) | A control that showed this resource goes away. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `refs` | output | int | 0 | 0.. | Number of live controls that reference the resource. |
| `last_use` | output | int | 0 |  | +0x48: gm_GameTicks at the last d2_AddRefcount. Eviction picks the unused entry with the oldest stamp. |
| `ticks` | input | int | 0 |  | Current gm_GameTicks. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_AddRefcount` | C source | RELOC | GOLDTL `0x00469900` | [`d2_AddRefcount.c`](../../../../src/Develop/Units/d2.v1/d2_AddRefcount.c) |
| `d2_DecrementRefcount` | C source | RELOC | GOLD `0x0046cab0` | [`d2_DecrementRefcount.c`](../../../../src/Develop/Units/d2.v1/d2_DecrementRefcount.c) |
| `d2_SubRefcount` | C source | RELOC | GOLDTL `0x00469960` | [`d2_SubRefcount.c`](../../../../src/Develop/Units/d2.v1/d2_SubRefcount.c) |

## Notes

- vfs_EvictOldestCacheEntry (GOLDTL 0x00465850) reads both fields: when the cache needs room it frees the loaded, unpinned entry with a count of 0 or less and the oldest stamp below gm_GameTicks (see ui-d2-resource-cache). Count and stamp are the same fields as there (+0x40 and +0x48 of the 0x54 byte VfsEntry).
- The decrement is d2_DecrementRefcount in GOLD (0x0046cab0) and d2_SubRefcount in GOLDTL (0x00469960, RELOC); both bodies are the same, and the GOLDTL one is the only code that references the text d2_SubRefcount: invalid refcount! (0x0067d4e0).

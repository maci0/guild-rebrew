# Animation cache

Generated from [`data/engine3d/d3-anim-cache.json`](../../data/engine3d/d3-anim-cache.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md)

Life of one loaded .baf animation in the global animation list. Attaching it to an object slot adds a reference and stamps the use tick. When the last reference goes, d3_ReleaseAnim keeps the animation cached as long as all unreferenced animations fit d3_AnimCacheBudget; otherwise d3_ReleaseUnusedAnimations frees the least recently used ones, and if that cannot make room the animation itself is unlinked and freed. Scene reset and shutdown free every animation.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-anim-cache)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 5 | 10 | `((D3_ANIM*) anim)->reference_count (+0x14c)` |

Not yet reviewed by a second reader.

![Animation cache](../../svg/engine3d/d3-anim-cache.svg)

```mermaid
stateDiagram-v2
    state "Not loaded" as s0
    state "Cached, unused" as s1
    state "In use" as s2
    state "Last reference dropped" as s3
    state "Freed" as s4
    [*] --> s0
    s0 --> s1: load
    s1 --> s2: attach
    s2 --> s2: attach
    s2 --> s2: release [refs ＞ 1]
    s2 --> s4: release [force]
    s2 --> s3: release
    s3 --> s1: [fits]
    s3 --> s1: [evicted_enough]
    s3 --> s4
    s1 --> s4: release [force]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not loaded |  | initial | The animation is not in memory. |  |
| Cached, unused |  | normal | The animation is in the list with no slot playing it. It is kept so a later attach does not reload the file, and is a candidate for eviction. |  |
| In use |  | normal | At least one object animation slot plays the animation. |  |
| Last reference dropped |  | choice | The reference count reached zero and d3_ReleaseAnim decides between keeping and freeing. |  |
| Freed |  | final | The animation is unlinked from the list and its frame buffers and record are freed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not loaded | load |  | Cached, unused | The loaded animation is linked behind d3_AnimListTail without a reference. | `refs = 0` | `d3_LoadBinaryAnimStream` | `d3_LoadAndRegisterBinaryAnim.c:15` |
| 1 | Cached, unused | attach |  | In use | An object starts playing the cached animation; the use tick is set to d3_CurrentTick. | `refs++` |  | `d3_anim_frames.c:172` |
| 2 | In use | attach |  | In use | Another slot starts playing the same animation. | `refs++` |  | `d3_anim_frames.c:172` |
| 3 | In use | release | `refs > 1` | In use | One of several slots stops playing the animation. | `refs--` |  | `d3_ReleaseAnim.c:66` |
| 4 | In use | release | `force` | Freed | A forced release of the last reference unlinks the animation and frees its frame data at once. | `refs = 0` | `m_FreeTracked` | `d3_ReleaseAnim.c:68` |
| 5 | In use | release |  | Last reference dropped | The last slot stopped playing the animation. | `refs = 0` |  | `d3_ReleaseAnim.c:90` |
| 6 | Last reference dropped | automatic | `fits` | Cached, unused | All unreferenced animations still fit the budget, so this one stays cached. |  |  | `d3_ReleaseAnim.c:97` |
| 7 | Last reference dropped | automatic | `evicted_enough` | Cached, unused | Older unused animations are freed, oldest use tick first, until the rest fits; this one stays cached. |  | `d3_ReleaseUnusedAnimations` | `d3_ReleaseAnim.c:100` |
| 8 | Last reference dropped | automatic |  | Freed | Nothing older could be freed, so the loop repeats with force set and frees this animation. |  |  | `d3_ReleaseAnim.c:103` |
| 9 | Cached, unused | release | `force` | Freed | Eviction by d3_ReleaseUnusedAnimations, d3_ResetScene or d3_Shutdown frees an unused animation. |  | `m_FreeTracked` | `d3_ReleaseUnusedAnimations.c:30` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `load` | d3_LoadAndRegisterBinaryAnim | A .baf stream is loaded and the new animation is appended to the end of the global animation list. |
| `attach` | d3_AttachAnimationToContext | An object starts playing the animation in one of its three animation slots. |
| `release` | d3_ReleaseAnim(anim, force) | An animation slot stops playing the animation, or eviction, scene reset or shutdown frees it with force set. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `refs` | internal | int | 0 | 0.. | Number of object animation slots that currently play this animation (reference_count, +0x14c). |
| `fits` | input | bool | 1 |  | The size of this animation plus the bytes of all unreferenced animations is within d3_AnimCacheBudget. |
| `evicted_enough` | input | bool | 1 |  | d3_ReleaseUnusedAnimations freed enough older unreferenced animations to fit the budget (it returns 1). |
| `force` | input | bool | 0 |  | Second argument of d3_ReleaseAnim: 1 frees the animation at once instead of caching it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_ReleaseAnim` | C source | RELOC | GOLDTL `0x00434760` | [`d3_ReleaseAnim.c`](../../../../src/Develop/Units/d3/d3_ReleaseAnim.c) |
| `d3_ReleaseUnusedAnimations` | C source | RELOC | GOLDTL `0x004348f0` | [`d3_ReleaseUnusedAnimations.c`](../../../../src/Develop/Units/d3/d3_ReleaseUnusedAnimations.c) |
| `d3_LoadAndRegisterBinaryAnim` | C source | RELOC | GOLDTL `0x00418b40` | [`d3_LoadAndRegisterBinaryAnim.c`](../../../../src/Develop/Units/d3/d3_LoadAndRegisterBinaryAnim.c) |
| `d3_AttachAnimationToContext` | C source | RELOC | GOLDTL `0x00434970` | [`d3_anim_frames.c`](../../../../src/Develop/Units/d3/d3_anim_frames.c) |

## Notes

- d3_ReleaseAnim sets the reference count to 0 (line 90) before it sums the unreferenced animations (lines 91 to 95), so the released animation is counted in that sum and again as size at line 96.
- d3_ReleaseUnusedAnimations receives d3_AnimCacheBudget minus the size of the released animation; a negative value makes it return 0 at once, which forces the free.
- A release without force while refs is already 0 decrements to -1 and runs the budget check again. The initial reference count after loading comes from the new record; that it starts at 0 is assumed and not checked in d3_LoadBinaryAnimStream.
- GOLD (0x00434b70, 0x00434af0) has the same logic with the list head at 0xfc26e0 and sentinel 0xfe7440.
- Callers that release without force: d3_RemoveObjectAnimation, d3_ClearObjectDrawRecord, d3_object.c. With force: d3_ReleaseUnusedAnimations, d3_ResetScene.c:83, d3_Shutdown.c:231.

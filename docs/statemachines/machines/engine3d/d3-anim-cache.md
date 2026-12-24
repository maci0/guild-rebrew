# Animation cache

Generated from [`data/engine3d/d3-anim-cache.json`](../../data/engine3d/d3-anim-cache.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md)

Life of one loaded .baf animation in the global animation list. Attaching it to an object slot adds a reference and stamps the use tick. When the last reference goes, d3_ReleaseAnim keeps the animation cached as long as all unreferenced animations fit d3_AnimCacheBudget; otherwise d3_ReleaseUnusedAnimations frees the least recently used ones, and if that cannot make room the animation itself is unlinked and freed. Scene reset and shutdown free every animation.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-anim-cache)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 5 | 11 | `((D3_ANIM*) anim)->reference_count (+0x14c)` |

Reviewed: a second reader compared every transition with the code.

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
    s1 --> s2: attach [attach_ok]
    s2 --> s2: attach [attach_ok]
    s2 --> s2: release [refs ＞ 1]
    s2 --> s4: release [force]
    s2 --> s3: release
    s3 --> s1: [fits]
    s3 --> s4: [self_oldest]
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
| 0 | Not loaded | load |  | Cached, unused | The loaded animation is linked behind d3_AnimListTail without a reference. | `refs = 0` | `d3_LoadBinaryAnimStream` | `d3_LoadAndRegisterBinaryAnim:9` |
| 1 | Cached, unused | attach | `attach_ok` | In use | An object starts playing the cached animation; the use tick is set to d3_CurrentTick. | `refs++` |  | `d3_AttachAnimationToContext:30` |
| 2 | In use | attach | `attach_ok` | In use | Another slot starts playing the same animation. | `refs++` |  | `d3_AttachAnimationToContext:30` |
| 3 | In use | release | `refs > 1` | In use | One of several slots stops playing the animation. | `refs--` |  | `d3_ReleaseAnim:7` |
| 4 | In use | release | `force` | Freed | A forced release of the last reference unlinks the animation and frees its frame data at once. | `refs = 0` | `m_FreeTracked` | `d3_ReleaseAnim:9` |
| 5 | In use | release |  | Last reference dropped | The last slot stopped playing the animation. | `refs = 0` |  | `d3_ReleaseAnim:31` |
| 6 | Last reference dropped | automatic | `fits` | Cached, unused | All unreferenced animations still fit the budget, so this one stays cached. |  |  | `d3_ReleaseAnim:38` |
| 7 | Last reference dropped | automatic | `self_oldest` | Freed | The eviction scan also sees this animation, whose count is already 0, and frees it first when its use tick is the oldest. If enough room results the call returns; otherwise d3_ReleaseAnim loops on the freed record. |  | `d3_ReleaseUnusedAnimations` | `d3_ReleaseUnusedAnimations:24` |
| 8 | Last reference dropped | automatic | `evicted_enough` | Cached, unused | Other unused animations are freed, oldest use tick first, until the rest fits; this one stays cached. |  | `d3_ReleaseUnusedAnimations` | `d3_ReleaseAnim:41` |
| 9 | Last reference dropped | automatic |  | Freed | Nothing older could be freed, so the loop repeats with force set and frees this animation. |  |  | `d3_ReleaseAnim:44` |
| 10 | Cached, unused | release | `force` | Freed | Eviction by d3_ReleaseUnusedAnimations, d3_ResetScene, d3_Shutdown or a character dropping its morph animation frees an unused animation. |  | `m_FreeTracked` | `d3_ReleaseUnusedAnimations:24` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `load` | d3_LoadAndRegisterBinaryAnim | A .baf stream is loaded and the new animation is appended to the end of the global animation list. |
| `attach` | d3_AttachAnimationToContext | An object starts playing the animation in one of its three animation slots. |
| `release` | d3_ReleaseAnim(anim, force) | An animation slot stops playing the animation, or eviction, scene reset, shutdown or a character dropping its morph animation frees it with force set. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `refs` | internal | int | 0 | 0.. | Number of object animation slots that currently play this animation (reference_count, +0x14c). |
| `fits` | input | bool | 1 |  | The size of this animation plus the bytes of all unreferenced animations is within d3_AnimCacheBudget. |
| `evicted_enough` | input | bool | 1 |  | d3_ReleaseUnusedAnimations freed enough older unreferenced animations to fit the budget (it returns 1). |
| `force` | input | bool | 0 |  | Second argument of d3_ReleaseAnim: 1 frees the animation at once instead of caching it. |
| `self_oldest` | input | bool | 0 |  | This animation, already counted as unreferenced, has the oldest use tick of all unreferenced animations, so d3_ReleaseUnusedAnimations picks it first. |
| `attach_ok` | input | bool | 1 |  | d3_AttachAnimationToContext got a context, found the animation by name, its vertex count equals the object mesh's (+0x310) and one of the three slots at +0x390 is free. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_ReleaseAnim` | C source | RELOC | GOLDTL `0x00434760` | [`d3_ReleaseAnim.c`](../../../../src/Develop/Units/d3/d3_ReleaseAnim.c) |
| `d3_ReleaseUnusedAnimations` | C source | RELOC | GOLDTL `0x004348f0` | [`d3_ReleaseUnusedAnimations.c`](../../../../src/Develop/Units/d3/d3_ReleaseUnusedAnimations.c) |
| `d3_LoadAndRegisterBinaryAnim` | C source | RELOC | GOLDTL `0x00418b40` | [`d3_LoadAndRegisterBinaryAnim.c`](../../../../src/Develop/Units/d3/d3_LoadAndRegisterBinaryAnim.c) |
| `d3_AttachAnimationToContext` | C source | RELOC | GOLDTL `0x00434970` | [`d3_anim_frames.c`](../../../../src/Develop/Units/d3/d3_anim_frames.c) |

## Notes

- d3_ReleaseAnim sets the reference count to 0 (d3_ReleaseAnim:31) before it sums the unreferenced animations (d3_ReleaseAnim:32-36), so the released animation is counted in that sum and again as size at d3_ReleaseAnim:37.
- d3_ReleaseUnusedAnimations receives d3_AnimCacheBudget minus the size of the released animation; a negative value makes it return 0 at once, which forces the free.
- A release without force while refs is already 0 decrements to -1 and runs the budget check again. The initial reference count after loading comes from the new record; that it starts at 0 is assumed and not checked in d3_LoadBinaryAnimStream.
- GOLD (0x00434b70, 0x00434af0) has the same logic with the list head at 0xfc26e0 and sentinel 0xfe7440.
- Callers that release without force: d3_RemoveObjectAnimation, d3_ReleaseObjectResources, d3_object.c. With force: d3_ReleaseUnusedAnimations, d3_ResetScene:58, GOLD.d3_Shutdown:74, and for per-character morph animations ch_ReleaseMorphAnimation:10, ch_CheckAniMorph:35, ch_StartWalkAnimation:14, ch_WalkOnPath58:39,108, ch_BuildWalkPath:15.
- d3_ReleaseAnim passes d3_ReleaseUnusedAnimations a sum that includes the released animation (reference count already 0), and the eviction loop (d3_ReleaseUnusedAnimations:10-19) does not skip it. If it is the oldest it is freed inside that call; when the call then returns 0, d3_ReleaseAnim:7 decrements the count in the freed record and continues with it (use after free).

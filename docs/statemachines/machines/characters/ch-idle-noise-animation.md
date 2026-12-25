# Idle noise animation

Generated from [`data/characters/ch-idle-noise-animation.json`](../../data/characters/ch-idle-noise-animation.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character update pass (ch_Update)](ch-update-frame.md)

ch_Update plays a looping idle animation on a character that has no action and no animation. Flag 0x1000 of the flag word arms the feature and flag 0x2000 records that the idle animation is attached.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-idle-noise-animation)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Idle noise animation](../../svg/characters/ch-idle-noise-animation.svg)

```mermaid
stateDiagram-v2
    state "Armed (0x1000 set, 0x2000 clear)" as s0
    state "Idle animation attached (0x2000 set)" as s1
    state "Disabled (0x1000 clear)" as s2
    [*] --> s0
    s1 --> s0: frame [has_action && cur_anim]
    s0 --> s2: frame [!has_action && in_scene && !cur_anim && !busy &…]
    s1 --> s2: frame [!has_action && in_scene && !cur_anim && !busy &…]
    s0 --> s1: frame [!has_action && in_scene && !cur_anim && !busy &…]
    s0 --> s1: frame [!has_action && in_scene && !cur_anim && !busy]
    s1 --> s1: frame [!has_action && in_scene && !cur_anim && !busy &…]
    s1 --> s1: frame [!has_action && in_scene && !cur_anim && !busy]
    s1 --> s1: anim-ended
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Armed (0x1000 set, 0x2000 clear) | `0x1000` | initial | The character may play an idle animation when it has nothing to do, but none is attached now. |  |
| Idle animation attached (0x2000 set) | `0x3000` | normal | The character is playing its looping idle animation. |  |
| Disabled (0x1000 clear) | `0` | normal | The character stands or sits still when it has nothing to do. ch_Update never sets 0x1000 again; only ch_CreateMesh and the debug hotkey handler (d2_DispatchDebugHotkey:114) set it. Coming from the attached state, flag 0x2000 stays set. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle animation attached (0x2000 set) | frame | `has_action && cur_anim` | Armed (0x1000 set, 0x2000 clear) | The character got an action, so the idle animation is removed to make room for the action's own animation. | `cur_anim = 0`<br>`anim = 0` | `d3_RemoveObjectAnimation` | `ch_Update:36` |
| 1 | Armed (0x1000 set, 0x2000 clear) | frame | `!has_action && in_scene && !cur_anim && !busy && !attach_ok` | Disabled (0x1000 clear) | The idle animation could not be attached, so the feature is switched off for this character. | `anim = 0` | `ch_AttachAni` | `ch_Update:80` |
| 2 | Idle animation attached (0x2000 set) | frame | `!has_action && in_scene && !cur_anim && !busy && !attach_ok` | Disabled (0x1000 clear) | The idle animation could not be attached again, so the feature is switched off for this character. Flag 0x2000 is not cleared on this path. | `anim = 0` | `ch_AttachAni` | `ch_Update:91` |
| 3 | Armed (0x1000 set, 0x2000 clear) | frame | `!has_action && in_scene && !cur_anim && !busy && sitting` | Idle animation attached (0x2000 set) | An idle character that sits gets the seated idle animation. | `anim = 1`<br>`cur_anim = 1` | `ch_AttachAni` | `ch_Update:73` |
| 4 | Armed (0x1000 set, 0x2000 clear) | frame | `!has_action && in_scene && !cur_anim && !busy` | Idle animation attached (0x2000 set) | An idle character that stands gets the standing idle animation. | `anim = 2`<br>`cur_anim = 1` | `ch_AttachAni` | `ch_Update:84` |
| 5 | Idle animation attached (0x2000 set) | frame | `!has_action && in_scene && !cur_anim && !busy && sitting` | Idle animation attached (0x2000 set) | Re-attached after the previous clip ended. | `anim = 1`<br>`cur_anim = 1` | `ch_AttachAni` | `ch_Update:73` |
| 6 | Idle animation attached (0x2000 set) | frame | `!has_action && in_scene && !cur_anim && !busy` | Idle animation attached (0x2000 set) | The idle animation is missing although the flag says attached, so the standing idle animation is attached again. | `anim = 2`<br>`cur_anim = 1` | `ch_AttachAni` | `ch_Update:84` |
| 7 | Idle animation attached (0x2000 set) | anim-ended |  | Idle animation attached (0x2000 set) | The idle animation played to its end and the morph check cleared it. The flag stays set and the next frame attaches it again. | `cur_anim = 0`<br>`anim = 0` | `ch_CheckAniMorph` | `ch_CheckAniMorph:21` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | ch_Update slot pass | The per frame character update reaches this character's slot. |
| `anim-ended` | animation removed | ch_CheckAniMorph removed the finished animation from +0x70. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_action` | input | bool | 0 |  | Action queue head (+0x128) is not null. |
| `in_scene` | input | bool | 1 |  | Character is in d3_ActiveScene and d3_CurrentContextIndex is not 0. |
| `cur_anim` | internal | bool | 0 |  | Current animation slot (+0x70) is not null. |
| `busy` | input | bool | 0 |  | Flag 0x2 (animation event running) or model flag 0x40 is set. |
| `sitting` | input | bool | 0 |  | Flag 0x10 of the flag word. |
| `attach_ok` | input | bool | 1 |  | ch_AttachAni returned an animation. |
| `anim` | output | int | 0 | 0 = none, 1 = sitzend/sitz_newnoise, 2 = stehen/stehen_newnoise | Idle animation attached this frame. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_Update` | C source | RELOC | GOLDTL `0x00405e20` | [`ch_Update.c`](../../../../src/Develop/DieGildeAddOn/game/ch_Update.c) |
| `ch_CheckAniMorph` | C source | RELOC | GOLDTL `0x004045c0` | [`ch_CheckAniMorph.c`](../../../../src/Develop/DieGildeAddOn/game/ch_CheckAniMorph.c) |

## Notes

- The attached clip gets started = 0 at +0x6c and its bit 0x10 at +0x6d cleared (ch_Update:75).
- Flag 0x2000 is only cleared on the path that removes the clip before an action runs (ch_Update:42).

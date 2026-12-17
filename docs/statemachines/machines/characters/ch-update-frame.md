# Character update pass (ch_Update)

Generated from [`data/characters/ch-update-frame.json`](../../data/characters/ch-update-frame.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md)

One ch_Update call per game frame. It stamps the update time, refreshes the path grid backups when the active scene changed, then walks all 768 character slots and runs the animation, action, attachment, low poly and idle steps for each used slot. The pass ends with the global fade slots.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-update-frame)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 11 | 21 |  |

Reviewed: a second reader compared every transition with the code.

![Character update pass (ch_Update)](../../svg/characters/ch-update-frame.svg)

```mermaid
stateDiagram-v2
    state "Between passes" as s0
    state "Slot check" as s1
    state "Animation morph check" as s2
    state "Run head action" as s3
    state "Idle avoidance" as s4
    state "Attached model follow" as s5
    state "Low poly switch" as s6
    state "Idle noise animation" as s7
    state "Universe consistency check" as s8
    state "Next slot" as s9
    state "Global fade slots" as s10
    [*] --> s0
    s0 --> s0: update [!update_enabled]
    s0 --> s1: update
    s1 --> s9: next [!slot_used || paused]
    s1 --> s2: next
    s2 --> s3: next [has_action && noise_attached && cur_anim]
    s2 --> s3: next [has_action]
    s2 --> s4: next [in_active_scene && !avoid_blocked]
    s2 --> s5: next
    s3 --> s5: next
    s4 --> s5: next [nearby && cell_found]
    s4 --> s5: next
    s5 --> s6: next [has_attached]
    s5 --> s6: next
    s6 --> s7: next [has_lowpoly]
    s6 --> s7: next
    s7 --> s8: next
    s8 --> s9: next [!universe_ok]
    s8 --> s9: next
    s9 --> s1: next [more_slots]
    s9 --> s10: next
    s10 --> s0: next
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between passes |  | initial | The game is between two character update passes. |  |
| Slot check |  | normal | Skips empty slots and paused characters. |  |
| Animation morph check |  | normal | The character's animation and morph state is advanced for this frame. | [Animation slots and morph transitions](ch-ani-morph.md) |
| Run head action |  | normal | The character's head action runs, for example a walk step. | [Character action dispatch](ch-action-queue.md) |
| Idle avoidance |  | normal | An idle character in the active scene looks for characters within 20 units. |  |
| Attached model follow |  | normal | An object the character carries or wears is moved to follow the character. | [Attached model follow (cart)](ch-attached-model-follow.md) |
| Low poly switch |  | normal | The game decides whether the character is drawn with its detailed or its simple model. | [Low poly model switch](ch-lowpoly-switch.md) |
| Idle noise animation |  | normal | A character with nothing to do may get its idle animation. | [Idle noise animation](ch-idle-noise-animation.md) |
| Universe consistency check |  | normal | A debug check that the character is registered in the scene it claims to be in. |  |
| Next slot |  | normal | The pass moves on to the next of the 768 character slots. |  |
| Global fade slots |  | normal | After all characters, the global fade in and fade out slots are advanced. | [Global fade slots](ch-fade-slots.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between passes | update | `!update_enabled` | Between passes | All persons stand still, because character updates are switched off. ch_UpdateTime is stamped and ch_FootstepVoicesThisFrame reset before the test. | `ret = 0` |  | `ch_Update.c:53` |
| 1 | Between passes | update |  | Slot check | Backs up the path grid and the render context grid when their cached scene differs from d3_ActiveScene. |  | `ch_BackupGrid` | `ch_Update.c:56` |
| 2 | Slot check | next | `!slot_used \|\| paused` | Next slot | Empty slots and paused characters are skipped. |  |  | `ch_Update.c:68` |
| 3 | Slot check | next |  | Animation morph check | A live character starts its frame with the animation and morph check. |  | `ch_CheckAniMorph` | `ch_Update.c:72` |
| 4 | Animation morph check | next | `has_action && noise_attached && cur_anim` | Run head action | The idle noise animation is removed before the action runs. | `noise_attached = 0`<br>`cur_anim = 0` | `d3_RemoveObjectAnimation` `ch_ExecuteAction` | `ch_Update.c:74` |
| 5 | Animation morph check | next | `has_action` | Run head action | The character has a queued action, so its handler runs. |  | `ch_ExecuteAction` | `ch_Update.c:82` |
| 6 | Animation morph check | next | `in_active_scene && !avoid_blocked` | Idle avoidance | An idle character in the visible scene is checked for standing too close to others. |  |  | `ch_Update.c:85` |
| 7 | Animation morph check | next |  | Attached model follow | An idle character outside the visible scene, or one that is in an animation event, sits, is hidden, carries a model or has flag 0x8000, gets no crowd check, and its debug walk marker is cleared. | `debug_flag8 = 0` |  | `ch_Update.c:97` |
| 8 | Run head action | next |  | Attached model follow | The action handler returned and the pass goes on with the carried object. |  |  | `ch_Update.c:99` |
| 9 | Idle avoidance | next | `nearby && cell_found` | Attached model follow | Other characters stand too close, so the idle character gets a short walk to a free cell nearby. | `avoid_walk_queued = 1` | `ch_FindNearbyCharacters` `ch_SelectNearbyPosition` `d3sm_3D2SuperMap` `ch_CreateAction` | `ch_Update.c:92` |
| 10 | Idle avoidance | next |  | Attached model follow | Nobody is too close or no free cell was found, so the character stays where it is. |  | `ch_FindNearbyCharacters` `ch_SelectNearbyPosition` `d3sm_3D2SuperMap` | `ch_Update.c:88` |
| 11 | Attached model follow | next | `has_attached` | Low poly switch | The character carries an object, which is moved along with it. |  | `ch_UpdateAttachedModelPosition` | `ch_Update.c:100` |
| 12 | Attached model follow | next |  | Low poly switch | The character carries nothing. |  |  | `ch_Update.c:99` |
| 13 | Low poly switch | next | `has_lowpoly` | Idle noise animation | The character has a simple model, so the detail switch is evaluated. |  | `ch_Updatelowpoly` | `ch_Update.c:103` |
| 14 | Low poly switch | next |  | Idle noise animation | The character has no simple model. |  |  | `ch_Update.c:102` |
| 15 | Idle noise animation | next |  | Universe consistency check | The idle animation step runs and the pass goes on to the debug check. |  | `ch_AttachAni` | `ch_Update.c:105` |
| 16 | Universe consistency check | next | `!universe_ok` | Next slot | Reports "ch_Update(): invalid c->universe!". |  | `ReportClientMessage` | `ch_Update.c:135` |
| 17 | Universe consistency check | next |  | Next slot | The debug check is done and the pass leaves this character. |  |  | `ch_Update.c:134` |
| 18 | Next slot | next | `more_slots` | Slot check | More character slots remain in this pass. |  |  | `ch_Update.c:67` |
| 19 | Next slot | next |  | Global fade slots | All slots were visited, so the pass ends with the global fades. |  | `ch_UpdateFades` | `ch_Update.c:138` |
| 20 | Global fade slots | next |  | Between passes | Every person has been moved for this frame. ch_LastUpdateTime is stamped and the function returns 1. | `ret = 1` |  | `ch_Update.c:140` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | ch_Update() | One call per frame. |
| `next` | next step | Advance inside the running pass. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `update_enabled` | input | bool | 1 |  | ch_SkipUpdateFlag. The pass only runs while it is nonzero, despite the name. |
| `slot_used` | input | bool | 1 |  | Slot pointer is not null. |
| `paused` | input | bool | 0 |  | Flag 0x4 of the character flag word (+0x8c), set by ch_SetAnimationPaused. |
| `has_action` | input | bool | 0 |  | Head of the action queue (+0x128) is not null. Sampled before ch_CheckAniMorph. |
| `noise_attached` | input | bool | 0 |  | Flag 0x2000 (+0x8d bit 0x20): an idle noise animation is attached. |
| `cur_anim` | input | bool | 0 |  | Current animation slot (+0x70) is not null. |
| `in_active_scene` | input | bool | 1 |  | Character scene (+0x88) equals d3_ActiveScene. |
| `avoid_blocked` | input | bool | 0 |  | Any of flags 0x2, 0x10, 0x20 or 0x8000 is set, or a model is attached (+0x124). |
| `nearby` | input | bool | 0 |  | ch_FindNearbyCharacters found a character within 20 units. |
| `cell_found` | input | bool | 1 |  | d3sm_3D2SuperMap mapped the chosen nearby position to a grid cell. |
| `has_attached` | input | bool | 0 |  | Attached model record (+0x124) is not null. |
| `has_lowpoly` | input | bool | 0 |  | Low poly model (+0x22c) is not null. |
| `universe_ok` | input | bool | 1 |  | Character scene (+0x88) equals the scene stored in its model. |
| `more_slots` | input | bool | 0 |  | The slot loop has not reached slot 768 yet. |
| `avoid_walk_queued` | output | bool | 0 |  | A walk action (kind 0x2d) was created to step away from a nearby character. |
| `debug_flag8` | output | bool | 0 |  | Flag 0x8 of the flag word. Cleared when the idle branch does not apply. |
| `ret` | output | int | 0 |  | Return value of ch_Update. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_Update` | C source | RELOC | GOLDTL `0x00405e20` | [`ch_Update.c`](../../../../src/Develop/DieGildeAddOn/game/ch_Update.c) |

## Sub-machines

- [Animation slots and morph transitions](ch-ani-morph.md): A character has three animation slots: the current clip (+0x70), the morph clip that blends between two clips (+0x7c) and the pending animation stream (+0x80). ch_CheckAniMorph runs once per ch_Update pass and moves a pending stream through a morph into the current slot. ch_FinishAni starts a morph back to the standing pose.
- [Attached model follow (cart)](ch-attached-model-follow.md): A character can pull an attached model, referenced by the record at +0x124. The record caches the character's last position. ch_UpdateAttachedModelPosition moves the model behind the character at a distance of 70 units whenever the character left the cached position, and eases its height to the ground.
- [Global fade slots](ch-fade-slots.md): ch_FadeSlots holds 16 fades that run outside the action queue. ch_StartFade claims the first free slot, ch_UpdateFades steps every used slot at the end of ch_Update and frees it when alpha reaches 0 or 255.
- [Idle noise animation](ch-idle-noise-animation.md): ch_Update plays a looping idle animation on a character that has no action and no animation. Flag 0x1000 of the flag word arms the feature and flag 0x2000 records that the idle animation is attached.
- [Low poly model switch](ch-lowpoly-switch.md): A character can carry a second, low poly model (+0x22c). ch_Updatelowpoly decides on every call which of the two models is shown: by the global low poly mode, the force flag, the camera distance in the city and whether the character is in the rendered sector.

## Notes

- GOLD reads the model flag byte at +0x96d and the model scene at +0x208; GOLDTL and GOLDDETL use +0x163d and +0x20c.
- The idle avoidance walk uses action kind 0x2d (45, ch_WalkOnPath) with the current context index.

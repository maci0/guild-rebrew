# Character flag word (+0x8c)

Generated from [`data/characters/ch-character-flags.json`](../../data/characters/ch-character-flags.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md)

The 16 bit word at +0x8c of a character holds independent state bits. Each bit gates part of ch_Update, the action handlers or the renderer. This machine lists every bit and the places in this slice that set or clear it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-character-flags)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 2 (Feature) | 2 | 22 |  |

Reviewed: a second reader compared every transition with the code.

![Character flag word (+0x8c)](../../svg/characters/ch-character-flags.svg)

```mermaid
stateDiagram-v2
    state "No character" as s0
    state "Character exists" as s1
    [*] --> s0
    s0 --> s1: create
    s1 --> s1: separation-push
    s1 --> s1: separation-applied
    s1 --> s1: anim-event-start
    s1 --> s1: sit-down-done
    s1 --> s1: anim-event-end
    s1 --> s1: pause
    s1 --> s1: resume
    s1 --> s1: walk-end-debug
    s1 --> s1: walk-start
    s1 --> s1: idle-pass
    s1 --> s1: stand-up-done
    s1 --> s1: hide
    s1 --> s1: show
    s1 --> s1: fade-start
    s1 --> s1: fade-end
    s1 --> s1: lowpoly-attach-fail
    s1 --> s1: noise-attach
    s1 --> s1: noise-detach
    s1 --> s1: noise-disable
    s1 --> s1: crowd-mark
    s1 --> s1: crowd-unmark
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No character |  | initial | Slot is empty. |  |
| Character exists |  | normal | Every event toggles one bit. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No character | create |  | Character exists | A new character starts with idle animations allowed and all other bits clear. | `noise_enabled = 1` | `ch_CreateMesh` | `character_c/ch_CreateMesh.c:151` |
| 1 | Character exists | separation-push |  | Character exists | The character has a push away from a neighbor waiting to be applied. | `pending_pos = 1` | `ch_ApplyCharacterSeparation` | `0x00402f62` |
| 2 | Character exists | separation-applied |  | Character exists | The push was applied, so nothing is waiting any more. | `pending_pos = 0` |  | `character_c/ch_UpdatePendingPositions.c:104` |
| 3 | Character exists | anim-event-start |  | Character exists | The character belongs to an animation event until its clip ends. | `anim_event = 1` |  | `ch_RunAnimationEvent.c:42` |
| 4 | Character exists | sit-down-done |  | Character exists | Flag 0x2 is cleared on the next line; fire anim-event-end as well. | `sitting = 1` |  | `ch_RunAnimationEvent.c:64` |
| 5 | Character exists | anim-event-end |  | Character exists | The animation event released the character. | `anim_event = 0` |  | `ch_RunAnimationEvent.c:65` |
| 6 | Character exists | pause |  | Character exists | The character is frozen and skipped by the per frame update. | `paused = 1` |  | `ch_animation_camera.c:29` |
| 7 | Character exists | resume |  | Character exists | The character animates again. | `paused = 0` |  | `ch_animation_camera.c:37` |
| 8 | Character exists | walk-end-debug |  | Character exists | A debug marker records that a walk ended on this character. | `walk_debug = 1` |  | `ch_WalkOnPath.c:87` |
| 9 | Character exists | walk-start |  | Character exists | A new walk clears the debug marker. | `walk_debug = 0` |  | `ch_BuildWalkPath.c:76` |
| 10 | Character exists | idle-pass |  | Character exists | Only when the idle avoidance branch does not apply. | `walk_debug = 0` |  | `ch_Update.c:93` |
| 11 | Character exists | stand-up-done |  | Character exists | The character no longer counts as sitting. | `sitting = 0` |  | `ch_ClearSitting.c:33` |
| 12 | Character exists | hide |  | Character exists | The character disappears from the player's view, because it is not drawn while the bit is set. | `hidden = 1` |  | `ch_SetVisible.c:64` |
| 13 | Character exists | show |  | Character exists | The character is drawn again. | `hidden = 0` |  | `ch_SetVisible.c:61` |
| 14 | Character exists | fade-start |  | Character exists | Also ch_UpdateFade.c:79, which clears flag 0x4000 in the same statement. | `fading = 1` |  | `ch_StartFade.c:50` |
| 15 | Character exists | fade-end |  | Character exists | The character is now fully visible or fully gone. The fade is over and its bit is cleared, also in ch_UpdateFade.c:109. | `fading = 0` |  | `ch_UpdateFades.c:80` |
| 16 | Character exists | lowpoly-attach-fail |  | Character exists | The simple model gets no walk clip for the rest of this character's life. | `lowpoly_failed = 1` |  | `character_c/ch_Updatelowpoly.c:355` |
| 17 | Character exists | noise-attach |  | Character exists | The character plays its idle animation. | `noise_attached = 1` |  | `ch_Update.c:111` |
| 18 | Character exists | noise-detach |  | Character exists | The idle animation made room for an action. | `noise_attached = 0` |  | `ch_Update.c:76` |
| 19 | Character exists | noise-disable |  | Character exists | The character will not get idle animations any more. | `noise_enabled = 0` |  | `ch_Update.c:114` |
| 20 | Character exists | crowd-mark |  | Character exists | Somebody waits to fade in at this character's place. | `crowd_marked = 1` |  | `ch_UpdateFade.c:91` |
| 21 | Character exists | crowd-unmark |  | Character exists | The waiting mark is cleared. | `crowd_marked = 0` |  | `ch_UpdateFade.c:79` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | ch_CreateMesh() | A character model is created for a person, animal or cart. |
| `separation-push` | separation offset stored | Two standing characters overlap and this one gets a small push stored. |
| `separation-applied` | ch_UpdatePendingPositions() | The stored push was applied to the character's position. |
| `anim-event-start` | animation event starts | An animation event action starts its clip on the character. |
| `sit-down-done` | sit down clip finished | The clip that seats the character has finished. |
| `anim-event-end` | animation event ends | An animation event action finished and released the character. |
| `pause` | ch_SetAnimationPaused(1) | Game code freezes the character's animation. |
| `resume` | ch_SetAnimationPaused(0) | Game code lets the frozen character animate again. |
| `walk-end-debug` | walk removed with debug switch | A walk action was removed while the developer debug switch was on. |
| `walk-start` | ch_BuildWalkPath() | A walk action computed its path and starts. |
| `idle-pass` | ch_Update without action | The per frame update visited the character while it had no action. |
| `stand-up-done` | ch_ClearSitting() | The stand up clip finished and the character is on its feet. |
| `hide` | ch_SetVisible(0) | Game code makes the character invisible. |
| `show` | ch_SetVisible(1) | Game code makes the character visible. |
| `fade-start` | fade starts | A fade in or fade out of the character begins. |
| `fade-end` | fade ends | The fade of the character reached its end. |
| `lowpoly-attach-fail` | low poly clip attach failed | The walk clip for the simple model could not be attached. |
| `noise-attach` | idle noise clip attached | The idle animation was attached to a character with nothing to do. |
| `noise-detach` | idle noise clip removed for an action | The idle animation was removed because the character got an action. |
| `noise-disable` | idle noise attach failed | The idle animation could not be attached and is switched off for this character. |
| `crowd-mark` | fade in waits next to this character | Another character wants to fade in at this character's place and has to wait. |
| `crowd-unmark` | own fade starts | The character's own fade starts, which clears the waiting mark. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `pending_pos` | output | bool | 0 |  | Flag 0x0001. A separation offset (+0x54..+0x5c) waits to be applied. |
| `anim_event` | output | bool | 0 |  | Flag 0x0002. An animation event owns the current clip. |
| `paused` | output | bool | 0 |  | Flag 0x0004. Animation paused. ch_Update skips the character. |
| `walk_debug` | output | bool | 0 |  | Flag 0x0008. Walk ended or failed. Only set while ch_SceneDebugSwitch is on. |
| `sitting` | output | bool | 0 |  | Flag 0x0010. Character sits. |
| `hidden` | output | bool | 0 |  | Flag 0x0020. ch_SetVisible(0) was the last visibility call. |
| `fading` | output | bool | 0 |  | Flag 0x0040. A fade is running. |
| `lowpoly_failed` | output | bool | 0 |  | Flag 0x0080. The low poly walk clip could not be attached. Never cleared. |
| `noise_enabled` | output | bool | 0 |  | Flag 0x1000. Idle noise animation allowed. |
| `noise_attached` | output | bool | 0 |  | Flag 0x2000. Idle noise animation attached. |
| `crowd_marked` | output | bool | 0 |  | Flag 0x4000. Marked by a fade in that waits next to this character. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_Update` | C source | RELOC | GOLDTL `0x00405e20` | [`ch_Update.c`](../../../../src/Develop/DieGildeAddOn/game/ch_Update.c) |
| `ch_RunAnimationEvent` | C source | RELOC | GOLDTL `0x00406410` | [`ch_RunAnimationEvent.c`](../../../../src/Develop/DieGildeAddOn/game/ch_RunAnimationEvent.c) |
| `ch_SetAnimationPaused` | C source | RELOC | GOLDTL `0x00405540` | [`ch_animation_camera.c`](../../../../src/Develop/DieGildeAddOn/game/ch_animation_camera.c) |
| `ch_WalkOnPath` | C source | RELOC | GOLDTL `0x0040a600` | [`ch_WalkOnPath.c`](../../../../src/Develop/DieGildeAddOn/game/ch_WalkOnPath.c) |
| `ch_BuildWalkPath` | C source | RELOC | GOLDTL `0x004094c0` | [`ch_BuildWalkPath.c`](../../../../src/Develop/DieGildeAddOn/game/ch_BuildWalkPath.c) |
| `ch_ClearSitting` | C source | RELOC | GOLDTL `0x00406560` | [`ch_ClearSitting.c`](../../../../src/Develop/DieGildeAddOn/game/ch_ClearSitting.c) |
| `ch_SetVisible` | C source | RELOC | GOLDTL `0x00402a00` | [`ch_SetVisible.c`](../../../../src/Develop/DieGildeAddOn/game/ch_SetVisible.c) |
| `ch_StartFade` | C source | RELOC | GOLDTL `0x00402950` | [`ch_StartFade.c`](../../../../src/Develop/DieGildeAddOn/game/ch_StartFade.c) |
| `ch_UpdateFades` | C source | RELOC | GOLDTL `0x004027b0` | [`ch_UpdateFades.c`](../../../../src/Develop/DieGildeAddOn/game/ch_UpdateFades.c) |
| `ch_UpdateFade` | C source | RELOC | GOLDTL `0x0040ba30` | [`ch_UpdateFade.c`](../../../../src/Develop/DieGildeAddOn/game/ch_UpdateFade.c) |
| `ch_Updatelowpoly` | C source | RELOC | GOLDTL `0x004033e0` | [`ch_Updatelowpoly.c`](../../../../src/Develop/DieGildeAddOn/game/character_c/ch_Updatelowpoly.c) |
| `ch_UpdatePendingPositions` | C source | RELOC | GOLDTL `0x00403040` | [`ch_UpdatePendingPositions.c`](../../../../src/Develop/DieGildeAddOn/game/character_c/ch_UpdatePendingPositions.c) |
| `ch_CreateMesh` | C source | RELOC | GOLDTL `0x00403880` | [`ch_CreateMesh.c`](../../../../src/Develop/DieGildeAddOn/game/character_c/ch_CreateMesh.c) |
| `ch_ApplyCharacterSeparation` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00402d00` | [`ch_ApplyCharacterSeparation.c`](../../../../src/Develop/DieGildeAddOn/game/ch_ApplyCharacterSeparation.c) |

## Sub-machines

- [Animation pause toggle](ch-animation-pause.md): ch_SetAnimationPaused deactivates or reactivates the current clip of a character that has an action, and mirrors the state in flag 0x4. ch_Update skips characters with that flag.
- [Pending separation offset](ch-pending-position.md): Flag 0x1 of the character flag word marks a small offset (+0x54, +0x58, +0x5c) that pushes a standing character away from its neighbors. ch_ApplyCharacterSeparation stores it, ch_UpdatePendingPositions applies it to the position and clears the flag.

## Notes

- Bit 0x0200 forces the low poly model (ch_Updatelowpoly.c:270) and bit 0x8000 blocks the idle avoidance walk (ch_Update.c:82). cut_SpawnCombatActor.c:52 sets 0x8000. The script command SetLowPoly sets 0x0200 (SetLowPoly.c:20) and clears it (SetLowPoly.c:23).
- Mask 0x0400 is set by d3_UpdateConquerFlag.c:52 on the character of the entity that conquered a flag; no reader of it was found in the reconstructed C, so its effect is unknown.
- Other writers outside this slice's candidate list: d2_DispatchDebugHotkey.c:177 sets 0x1000 on a debug-spawned character, d2_ChooseCharacterModel.c:227 sets 0x0008 on the model shown in the character choice screen, and ch_WalkOnPath58.c:81 clears 0x0008 when that walk starts.
- Bit 0x0002 is also set and cleared by ch_ExecPlayAnimation.c:18 and :24 and set by ch_ExecuteAttachAnimation.c:31, bit 0x0004 by ch_SetObjectAnimationPaused.c:20. Those files are outside this slice's candidate list.
- Bit 0x0008 is set at every walk removal path while ch_SceneDebugSwitch is nonzero: ch_WalkOnPath.c:87, :156, :185, ch_UpdateWalkOnPath.c:122, :202, ch_StartWalkAnimation.c:71, ch_BuildWalkPath.c:101, :168, ch_WalkOnPath58.c:156, :273, :460.
- ch_ApplyCharacterSeparation is SIZE_MISMATCH; the set (0x00402f62) and clear (0x00402fcd) of bit 0x0001 were read from the disassembly.
- GOLD ch_SetVisible also refreshes object lighting when showing.
- ch_ApplyCharacterSeparation (0x00402d00), the only setter of bit 0x0001 listed here, has no call, jump or data reference in GoldTL (byte scan; a computed pointer is not ruled out), so it is probably unused in the shipped game.

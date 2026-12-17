# Characters overview

Generated from [`data/characters/characters-overview.json`](../../data/characters/characters-overview.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md)

What a person in the 3D world does: the update pass, the action queue, movement, flags, held objects and creation, together with the scene records and paths they use.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/characters-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 1 (Slice overview) | 14 | 26 |  |

![Characters overview](../../svg/characters/characters-overview.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Characters standing" as s0
    state "Bepflanzung placement loop" as s1
    state "Character action dispatch" as s2
    state "Character flag word" as s3
    state "Character slot table" as s4
    state "Character update pass" as s5
    state "Connect building to the city path map" as s6
    state "Context character update" as s7
    state "Create character at scene object" as s8
    state "Custom portrait head set ring" as s9
    state "Held object attachment" as s10
    state "Scene object record reader" as s11
    state "Start movement request" as s12
    state "Step to target position counter" as s13
    [*] --> s0
    s0 --> s1: to-ob-bepflanzung-dialog
    s1 --> s0: done
    s0 --> s2: to-ch-action-queue
    s2 --> s0: done
    s0 --> s3: to-ch-character-flags
    s3 --> s0: done
    s0 --> s4: to-ch-character-slot-lifecycle
    s4 --> s0: done
    s0 --> s5: to-ch-update-frame
    s5 --> s0: done
    s0 --> s6: to-rd-connect-building-to-supermap
    s6 --> s0: done
    s0 --> s7: to-ch-context-characters-update
    s7 --> s0: done
    s0 --> s8: to-ch-create-at-scene-object
    s8 --> s0: done
    s0 --> s9: to-gm-portrait-scratch-ring
    s9 --> s0: done
    s0 --> s10: to-ch-held-object-attachment
    s10 --> s0: done
    s0 --> s11: to-rd-object-reader
    s11 --> s0: done
    s0 --> s12: to-ch-start-movement-request
    s12 --> s0: done
    s0 --> s13: to-ch-step-to-target
    s13 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Characters standing |  | initial | No character is being changed. |  |
| Bepflanzung placement loop |  | normal | ob_HandleBepflanzung is the modal loop for planting on a building's plot (Bepflanzung = planting). | [Bepflanzung (planting) placement loop](ob-bepflanzung-dialog.md) |
| Character action dispatch |  | normal | Each character owns a linked queue of action entries. ch_ExecuteAction runs the handler of the head entry once per ch_Update pass. ch_InitActionQueue registers one handler per action kind in ch_ActionDefinitions. | [Character action dispatch](ch-action-queue.md) |
| Character flag word |  | normal | The 16 bit word at +0x8c of a character holds independent state bits. Each bit gates part of ch_Update, the action handlers or the renderer. This machine lists every bit and the places in this slice that set or clear it. | [Character flag word (+0x8c)](ch-character-flags.md) |
| Character slot table |  | normal | ch_CharacterSlots holds 768 pointers to 0x244 byte character records. ch_Create takes the first empty slot and writes its index into the record; a save game load claims a given slot with ch_AllocateCharacterSlot. ch_DestroyCharacter empties the slot, marks the record with -1 and frees it together with its action queue entries and 3D objects. | [Character slot table (ch_CharacterSlots)](ch-character-slot-lifecycle.md) |
| Character update pass |  | normal | One ch_Update call per game frame. It stamps the update time, refreshes the path grid backups when the active scene changed, then walks all 768 character slots and runs the animation, action, attachment, low poly and idle steps for each used slot. | [Character update pass (ch_Update)](ch-update-frame.md) |
| Connect building to the city path map |  | normal | rd_ConnectBuildingToSupermap draws a path from a new building to the city's walkable network. | [Connect building to the city path map](rd-connect-building-to-supermap.md) |
| Context character update |  | normal | GOLD only. ch_UpdateContextCharacters runs once per frame over the 32 entries of ch_ContextCharacters. | [Context character update (Gold combat scene)](ch-context-characters-update.md) |
| Create character at scene object |  | normal | ch_CreateCharacterAtSceneObject spawns a character at a named scene object, turns it to the object's heading, places it on the ground and initializes its walk fields. | [Create character at scene object](ch-create-at-scene-object.md) |
| Custom portrait head set ring |  | normal | Characters with a custom portrait name (entity +0x1f4 and portrait id +0x18c) get a head set built on the fly. gm_SelectEntityHeadSet keeps eight scratch head sets and a cursor; each request advances the cursor modulo 8 and overwrites that entry with the name and four copies of the portrait id minus 0x639, so up to eight such head sets are valid at the same time. | [Custom portrait head set ring](gm-portrait-scratch-ring.md) |
| Held object attachment |  | normal | Keeps body attachment slot 2 of an entity's character in line with its equipped combat gear. The attachment name is ob_<OBJECT NAME> in upper case; the current name is held at +0x64 of the character. | [Held object attachment](ch-held-object-attachment.md) |
| Scene object record reader |  | normal | rd_object reads one object record from a scene stream and recurses into its child and sibling records. The object kind selects which field block follows the header. The stream version gates most optional fields. | [Scene object record reader (rd_object)](rd-object-reader.md) |
| Start movement request |  | normal | ch_StartMovement builds the client packet 0x35 that asks the server to move an entity. For mode 0 without a target it first resolves the target from the destination record and falls back to mode 1 when nothing is found. | [Start movement request (packet 0x35)](ch-start-movement-request.md) |
| Step to target position counter |  | normal | Byte +0x110 of a character counts the remaining steps of a short glide to the target position at +0x114. Each ch_StepToTargetPosition call moves the node offset 0.4 units toward the target and decrements the counter. | [Step to target position counter](ch-step-to-target.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Characters standing | to-ob-bepflanzung-dialog |  | Bepflanzung placement loop | The player opens the planting view of a plot. |  |  |  |
| 1 | Bepflanzung placement loop | done |  | Characters standing | Bepflanzung placement loop has finished its step and control returns to the caller. |  |  |  |
| 2 | Characters standing | to-ch-action-queue |  | Character action dispatch | A character has an entry in its action queue. |  |  |  |
| 3 | Character action dispatch | done |  | Characters standing | Character action dispatch has finished its step and control returns to the caller. |  |  |  |
| 4 | Characters standing | to-ch-character-flags |  | Character flag word | A flag of a character is set or cleared. |  |  |  |
| 5 | Character flag word | done |  | Characters standing | Character flag word has finished its step and control returns to the caller. |  |  |  |
| 6 | Characters standing | to-ch-character-slot-lifecycle |  | Character slot table | A figure is created, loaded from a savegame or removed. |  |  |  |
| 7 | Character slot table | done |  | Characters standing | Character slot table has finished its step and control returns to the caller. |  |  |  |
| 8 | Characters standing | to-ch-update-frame |  | Character update pass | The frame loop updates all characters. |  |  |  |
| 9 | Character update pass | done |  | Characters standing | Character update pass has finished its step and control returns to the caller. |  |  |  |
| 10 | Characters standing | to-rd-connect-building-to-supermap |  | Connect building to the city path map | A new building needs a path to the town. |  |  |  |
| 11 | Connect building to the city path map | done |  | Characters standing | Connect building to the city path map has finished its step and control returns to the caller. |  |  |  |
| 12 | Characters standing | to-ch-context-characters-update |  | Context character update | The fight scene of the Gold edition runs a frame. |  |  |  |
| 13 | Context character update | done |  | Characters standing | Context character update has finished its step and control returns to the caller. |  |  |  |
| 14 | Characters standing | to-ch-create-at-scene-object |  | Create character at scene object | A scene places a person at a named spot. |  |  |  |
| 15 | Create character at scene object | done |  | Characters standing | Create character at scene object has finished its step and control returns to the caller. |  |  |  |
| 16 | Characters standing | to-gm-portrait-scratch-ring |  | Custom portrait head set ring | A character with a portrait of its own is shown. |  |  |  |
| 17 | Custom portrait head set ring | done |  | Characters standing | Custom portrait head set ring has finished its step and control returns to the caller. |  |  |  |
| 18 | Characters standing | to-ch-held-object-attachment |  | Held object attachment | The equipment of a person changes. |  |  |  |
| 19 | Held object attachment | done |  | Characters standing | Held object attachment has finished its step and control returns to the caller. |  |  |  |
| 20 | Characters standing | to-rd-object-reader |  | Scene object record reader | A scene file contains an object record. |  |  |  |
| 21 | Scene object record reader | done |  | Characters standing | Scene object record reader has finished its step and control returns to the caller. |  |  |  |
| 22 | Characters standing | to-ch-start-movement-request |  | Start movement request | A person is ordered to walk somewhere. |  |  |  |
| 23 | Start movement request | done |  | Characters standing | Start movement request has finished its step and control returns to the caller. |  |  |  |
| 24 | Characters standing | to-ch-step-to-target |  | Step to target position counter | A character glides the last steps to its place. |  |  |  |
| 25 | Step to target position counter | done |  | Characters standing | Step to target position counter has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-ob-bepflanzung-dialog` | Bepflanzung placement loop | The player opens the planting view of a plot: Bepflanzung (planting) placement loop. |
| `to-ch-action-queue` | Character action dispatch | A character has an entry in its action queue: Character action dispatch. |
| `to-ch-character-flags` | Character flag word | A flag of a character is set or cleared: Character flag word (+0x8c). |
| `to-ch-character-slot-lifecycle` | Character slot table | A figure is created, loaded from a savegame or removed: Character slot table (ch_CharacterSlots). |
| `to-ch-update-frame` | Character update pass | The frame loop updates all characters: Character update pass (ch_Update). |
| `to-rd-connect-building-to-supermap` | Connect building to the city path map | A new building needs a path to the town: Connect building to the city path map. |
| `to-ch-context-characters-update` | Context character update | The fight scene of the Gold edition runs a frame: Context character update (Gold combat scene). |
| `to-ch-create-at-scene-object` | Create character at scene object | A scene places a person at a named spot: Create character at scene object. |
| `to-gm-portrait-scratch-ring` | Custom portrait head set ring | A character with a portrait of its own is shown: Custom portrait head set ring. |
| `to-ch-held-object-attachment` | Held object attachment | The equipment of a person changes: Held object attachment. |
| `to-rd-object-reader` | Scene object record reader | A scene file contains an object record: Scene object record reader (rd_object). |
| `to-ch-start-movement-request` | Start movement request | A person is ordered to walk somewhere: Start movement request (packet 0x35). |
| `to-ch-step-to-target` | Step to target position counter | A character glides the last steps to its place: Step to target position counter. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ob_HandleBepflanzung` | native disassembly | NEAR_MATCHING | GOLDTL `0x005c5310` | [`ob_HandleBepflanzung.c`](../../../../src/Develop/DieGildeAddOn/game/ob_HandleBepflanzung.c) |
| `ch_ExecuteAction` | C source | EXACT | GOLDTL `0x004054b0` | [`character.c`](../../../../src/Develop/DieGildeAddOn/game/character.c) |
| `ch_Update` | C source | RELOC | GOLDTL `0x00405e20` | [`ch_Update.c`](../../../../src/Develop/DieGildeAddOn/game/ch_Update.c) |
| `ch_Create` | C source | RELOC | GOLDTL `0x00403200` | [`ch_Create.c`](../../../../src/Develop/Units/m_alloc/ch_Create.c) |
| `rd_ConnectBuildingToSupermap` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004bd4e0` | [`rd_ConnectBuildingToSupermap.c`](../../../../src/Develop/DieGildeAddOn/game/rd_ConnectBuildingToSupermap.c) |
| `ch_UpdateContextCharacters` | native disassembly | STUB | GOLD `0x004cf000` | [`ch_UpdateContextCharacters.c`](../../../../src/Develop/DieGildeAddOn/game/ch_UpdateContextCharacters.c) |
| `ch_CreateCharacterAtSceneObject` | C source | RELOC | GOLDTL `0x0053b090` | [`ch_CreateCharacterAtSceneObject.c`](../../../../src/Develop/DieGildeAddOn/game/ch_CreateCharacterAtSceneObject.c) |
| `gm_SelectEntityHeadSet` | native disassembly | NEAR_MATCHING | GOLDTL `0x004fda30` | [`gm_SelectEntityHeadSet.c`](../../../../src/Develop/DieGildeAddOn/game/gm_SelectEntityHeadSet.c) |
| `ch_UpdateHeldObjectAttachment` | C source | RELOC | GOLDTL `0x004ce9e0` | [`ch_UpdateHeldObjectAttachment.c`](../../../../src/Develop/DieGildeAddOn/game/ch_UpdateHeldObjectAttachment.c) |
| `rd_object` | C source | RELOC | GOLDTL `0x00447110` | [`rd_object.c`](../../../../src/Develop/DieGildeAddOn/game/rd_object.c) |
| `ch_StartMovement` | C source | RELOC | GOLDTL `0x004c5da0` | [`ch_StartMovement.c`](../../../../src/Develop/DieGildeAddOn/game/ch_StartMovement.c) |
| `ch_StepToTargetPosition` | C source | RELOC | GOLDTL `0x00405760` | [`ch_StepToTargetPosition.c`](../../../../src/Develop/DieGildeAddOn/game/ch_StepToTargetPosition.c) |

## Sub-machines

- [Bepflanzung (planting) placement loop](ob-bepflanzung-dialog.md): ob_HandleBepflanzung is the modal loop for planting on a building's plot (Bepflanzung = planting). It opens the plant bar, shows a preview object under the cursor, colors it red where planting is not allowed, sends a plant command on a left click and runs until the frame loop reports the dialog as closed. Verified against the native body because the C body is NEAR_MATCHING.
- [Character action dispatch](ch-action-queue.md): Each character owns a linked queue of action entries. ch_ExecuteAction runs the handler of the head entry once per ch_Update pass. ch_InitActionQueue registers one handler per action kind in ch_ActionDefinitions.
- [Character flag word (+0x8c)](ch-character-flags.md): The 16 bit word at +0x8c of a character holds independent state bits. Each bit gates part of ch_Update, the action handlers or the renderer. This machine lists every bit and the places in this slice that set or clear it.
- [Character slot table (ch_CharacterSlots)](ch-character-slot-lifecycle.md): ch_CharacterSlots holds 768 pointers to 0x244 byte character records. ch_Create takes the first empty slot and writes its index into the record; a save game load claims a given slot with ch_AllocateCharacterSlot. ch_DestroyCharacter empties the slot, marks the record with -1 and frees it together with its action queue entries and 3D objects. Clear and shutdown destroy every occupied slot.
- [Character update pass (ch_Update)](ch-update-frame.md): One ch_Update call per game frame. It stamps the update time, refreshes the path grid backups when the active scene changed, then walks all 768 character slots and runs the animation, action, attachment, low poly and idle steps for each used slot. The pass ends with the global fade slots.
- [Connect building to the city path map](rd-connect-building-to-supermap.md): rd_ConnectBuildingToSupermap draws a path from a new building to the city's walkable network. It builds a temporary path map, finds the building plot (Bauplatz), searches a path from each front corner of the plot, joins the two with a straight line, checks the door and finally paints the path cells into the city texture map. Every failure frees the temporary map and returns 0. Read from the native body (SIZE_MISMATCH).
- [Context character update (Gold combat scene)](ch-context-characters-update.md): ch_UpdateContextCharacters (GOLD; cut_UpdateCombatEffects in GOLDTL and GOLDDETL) runs once per frame over the 32 entries of ch_ContextCharacters. Every 350 game ticks it steps a per character counter, then for each character it updates the visibility of a special gear effect and turns the character toward its current target, and it ends with the floating damage popups. Read from the native body because the C body is a STUB.
- [Create character at scene object](ch-create-at-scene-object.md): ch_CreateCharacterAtSceneObject spawns a character at a named scene object, turns it to the object's heading, places it on the ground and initializes its walk fields.
- [Custom portrait head set ring](gm-portrait-scratch-ring.md): Characters with a custom portrait name (entity +0x1f4 and portrait id +0x18c) get a head set built on the fly. gm_SelectEntityHeadSet keeps eight scratch head sets and a cursor; each request advances the cursor modulo 8 and overwrites that entry with the name and four copies of the portrait id minus 0x639, so up to eight such head sets are valid at the same time.
- [Held object attachment](ch-held-object-attachment.md): Keeps body attachment slot 2 of an entity's character in line with its equipped combat gear. The attachment model is ob_<OBJECT NAME> in upper case. +0x64 of the character holds the attached scene object (right hand), and the name stored at the start of that object is compared with the wanted name.
- [Scene object record reader (rd_object)](rd-object-reader.md): rd_object reads one object record from a scene stream and recurses into its child and sibling records. The object kind selects which field block follows the header. The stream version gates most optional fields.
- [Start movement request (packet 0x35)](ch-start-movement-request.md): ch_StartMovement builds the client packet 0x35 that asks the server to move an entity. For mode 0 without a target it first resolves the target from the destination record and falls back to mode 1 when nothing is found.
- [Step to target position counter](ch-step-to-target.md): Byte +0x110 of a character counts the remaining steps of a short glide to the target position at +0x114. Each ch_StepToTargetPosition call moves the node offset 0.4 units toward the target and decrements the counter.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

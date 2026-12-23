# Debug hotkey dispatch

Generated from [`data/runtime/runtime-d2-debug-hotkey-dispatch.json`](../../data/runtime/runtime-d2-debug-hotkey-dispatch.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md)

Developer cheat keys of the client. While the cached debug mode is 2, gm_DispatchDebugMode calls d2_DispatchDebugHotkey, which switches on the last keyboard scancode and runs one of 14 test actions on the local player, the selected person or the selected building. The file sits under Units/m_alloc by address, it is game UI code.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-d2-debug-hotkey-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 4 | 26 |  |

Reviewed: a second reader compared every transition with the code.

![Debug hotkey dispatch](../../svg/runtime/runtime-d2-debug-hotkey-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Waiting for a key" as s0
    state "Switch on the scancode" as s1
    state "Sit toggle" as s2
    state "Waiting for the spawned character" as s3
    [*] --> s0
    s0 --> s1: key
    s1 --> s0: [scancode == 0x20]
    s1 --> s0: [scancode == 0x19]
    s1 --> s0: [scancode == 0x22 && person_selected]
    s1 --> s0: [scancode == 0x22]
    s1 --> s0: [scancode == 0x24]
    s1 --> s0: [scancode == 0x16]
    s1 --> s0: [scancode == 0x30 && building_selected]
    s1 --> s0: [scancode == 0x30]
    s1 --> s0: [scancode == 0x23 && !has_partner && candidate_f…]
    s1 --> s0: [scancode == 0x23]
    s1 --> s0: [scancode == 0x17]
    s1 --> s3: [scancode == 0x11 && inside_building]
    s1 --> s0: [scancode == 0x11]
    s1 --> s0: [scancode == 0x25 && person_selected]
    s1 --> s0: [scancode == 0x25]
    s1 --> s0: [scancode == 0x26 && building_selected]
    s1 --> s0: [scancode == 0x26]
    s1 --> s0: [scancode == 0x2e && !combat_lighting]
    s1 --> s0: [scancode == 0x2e]
    s1 --> s2: [scancode == 0x1e]
    s1 --> s0: [scancode == 0x1f && mode_flag4]
    s1 --> s0: [scancode == 0x1f]
    s1 --> s0
    s2 --> s0
    s3 --> s0: command-done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for a key |  | initial | Debug mode 2 is on and no hotkey action is running. |  |
| Switch on the scancode |  | choice | The scancode selects the action through a jump table. Keys without an entry do nothing. |  |
| Sit toggle |  | choice | The A key flips the public office byte of the local player and makes the selected person change between sitting and standing. | [Debug sit toggle (A key)](runtime-debug-sit-toggle.md) |
| Waiting for the spawned character |  | normal | The W key sent a request to create a character. The function steps the command queue in a loop until the request is answered, so the game is blocked meanwhile. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for a key | key |  | Switch on the scancode | A developer pressed a key in debug mode 2. | `action = 0` |  | `0x00535ec0` |
| 1 | Switch on the scancode | automatic | `scancode == 0x20` | Waiting for a key | D stages a cutscene request of type 4 (sub code 0x22) with the local player as sender and actor and the first other person who holds a public office (byte +0x166 nonzero) as second participant, timed 30 units after the current game time. Which scene this starts was not established. | `action = 1` | `gm_AddTime` `cm_EnqueueStagedPacket` | `0x00535eeb` |
| 2 | Switch on the scancode | automatic | `scancode == 0x19` | Waiting for a key | P asks the server to set the level of the local player's entity to 1. | `action = 2` | `cm_RequestSetEntityLevel` | `0x00535fc5` |
| 3 | Switch on the scancode | automatic | `scancode == 0x22 && person_selected` | Waiting for a key | G frees the 3D character object of the selected person and clears the pointer to it. A test for the code that recreates character models. | `action = 3` | `m_FreeTracked` | `0x00535ff2` |
| 4 | Switch on the scancode | automatic | `scancode == 0x22` | Waiting for a key | G without a selected person does nothing. | `action = 0` |  | `0x00535ff9` |
| 5 | Switch on the scancode | automatic | `scancode == 0x24` | Waiting for a key | J writes the value 2 into the field named gm_EntityBlockedField of the local player's slot. What the value 2 stands for was not established. | `action = 4` |  | `0x00536028` |
| 6 | Switch on the scancode | automatic | `scancode == 0x16` | Waiting for a key | U adds a random amount from 0 to 127 to the field at +0x24 of the entity slot chosen by gm_DebugCheatSlotIndex. The meaning of that field was not established in this slice. | `action = 5` | `gm_RandomMod` | `0x0053604b` |
| 7 | Switch on the scancode | automatic | `scancode == 0x30 && building_selected` | Waiting for a key | B sends a game message of type 0x47 from the local player about the selected building, carrying the ids 0x1d6d and 0x1d76. What the message triggers was not established. | `action = 6` | `cm_SendCopyEntityData` | `0x00536085` |
| 8 | Switch on the scancode | automatic | `scancode == 0x30` | Waiting for a key | B without a selected building does nothing. | `action = 0` |  | `0x0053608d` |
| 9 | Switch on the scancode | automatic | `scancode == 0x23 && !has_partner && candidate_found` | Waiting for a key | H links the local player's entity with the first suitable later entity: each stores the other's id in field +0x5c, the other entity gets state 8 and the player's field +0x50. This looks like a partner link such as a marriage, the exact meaning was not established. | `action = 7` |  | `0x00536151` |
| 10 | Switch on the scancode | automatic | `scancode == 0x23` | Waiting for a key | H does nothing when the player's entity already has a link or no suitable entity exists below slot 0xff. | `action = 0` |  | `0x0053616e` |
| 11 | Switch on the scancode | automatic | `scancode == 0x17` | Waiting for a key | I sets the mission override flag, a tail jump into gm_SetMissionOverrideFlag. | `action = 8` | `gm_SetMissionOverrideFlag` | `0x00536204` |
| 12 | Switch on the scancode | automatic | `scancode == 0x11 && inside_building` | Waiting for the spawned character | W, inside a building: asks the server to create a character in the building being viewed. | `action = 9` | `cm_SendAllocCharacter` `cm_GetCommandStatus` `cm_StepCommandQueue` | `0x00536212` |
| 13 | Switch on the scancode | automatic | `scancode == 0x11` | Waiting for a key | W outside of a building does nothing. | `action = 0` |  | `0x00536224` |
| 14 | Switch on the scancode | automatic | `scancode == 0x25 && person_selected` | Waiting for a key | K sends a game message of type 0x72 from the local player about the selected person. What the message triggers was not established. | `action = 10` | `cm_SendCopyEntityData` | `0x005362df` |
| 15 | Switch on the scancode | automatic | `scancode == 0x25` | Waiting for a key | K without a selected person does nothing. | `action = 0` |  | `0x005362e7` |
| 16 | Switch on the scancode | automatic | `scancode == 0x26 && building_selected` | Waiting for a key | L destroys the 3D object of the selected building, so the building vanishes from the scene. | `action = 11` | `d3_DestroyObject` | `0x0053638d` |
| 17 | Switch on the scancode | automatic | `scancode == 0x26` | Waiting for a key | L without a selected building does nothing. | `action = 0` |  | `0x00536394` |
| 18 | Switch on the scancode | automatic | `scancode == 0x2e && !combat_lighting` | Waiting for a key | C stages a cutscene request of type 6 (sub code 0x20) between the local player and the first entity slot whose type byte +9 differs from the player's, timed 30 units ahead. The guard on combat cutscene lighting suggests a fight scene, which was not confirmed. | `action = 12` | `gm_AddTime` `cm_EnqueueStagedPacket` | `0x005363b0` |
| 19 | Switch on the scancode | automatic | `scancode == 0x2e` | Waiting for a key | C is ignored while a combat cutscene is already on screen. | `action = 0` |  | `0x005363b7` |
| 20 | Switch on the scancode | automatic | `scancode == 0x1e` | Sit toggle | The developer pressed A to make the selected person sit down or stand up. Runs the sit toggle. | `action = 13` |  | `0x00536487` |
| 21 | Switch on the scancode | automatic | `scancode == 0x1f && mode_flag4` | Waiting for a key | S sends system message 0x11 to the server. It only works when mask 4 of gm_ClientModeFlags is set. | `action = 14` | `cm_RequestSysMessage` | `0x00536529` |
| 22 | Switch on the scancode | automatic | `scancode == 0x1f` | Waiting for a key | S does nothing when mask 4 of gm_ClientModeFlags is clear. | `action = 0` |  | `0x00536530` |
| 23 | Switch on the scancode | automatic |  | Waiting for a key | Any other key has no debug action. |  |  | `0x0053655f` |
| 24 | Sit toggle | automatic |  | Waiting for a key | The public office byte +0x166 of the local player's slot is flipped and a selected person has been told to sit down or stand up. |  | `ch_CancelActionQueue` `ch_QueueStandUpAnimation` `CreateAnimationEvent` `ch_QueuePlayAnimation` | `0x00536498` |
| 25 | Waiting for the spawned character | command-done |  | Waiting for a key | The new character exists. If it has a 3D model it is flagged as seated, gets a beer mug ("ub_BIERKRUG") in its hand, sits down ("sitzend/hinsetzen") and plays the seated writing animation ("sitzend/sitz_schreiben"). |  | `cm_GetCommandResult` `ch_SetBodyAttachment` `CreateAnimationEvent` `ch_QueuePlayAnimation` | `0x0053626f` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `key` | d2_DispatchDebugHotkey() | A key was pressed while debug mode 2 is active (the mode is entered with scancode 0x50 in gm_DispatchDebugMode). |
| `command-done` | cm_GetCommandStatus(n) != 0 | The server answered the pending command. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `scancode` | input | int | 30 | 17 = 0x11 W, 22 = 0x16 U, 23 = 0x17 I, 25 = 0x19 P, 30 = 0x1e A, 31 = 0x1f S, 32 = 0x20 D, 34 = 0x22 G, 35 = 0x23 H, 36 = 0x24 J, 37 = 0x25 K, 38 = 0x26 L, 46 = 0x2e C, 48 = 0x30 B | io_LastKeyScancode, a keyboard set 1 scancode. |
| `person_selected` | input | bool | 1 |  | d2_SelectedPerson != 0: the player has a character selected. |
| `building_selected` | input | bool | 1 |  | d2_SelectedBuilding != 0: the player has a building selected. |
| `inside_building` | input | bool | 1 |  | d2_InteriorBuilding or d2_VisitedBuilding is set: the view is inside a building. |
| `has_partner` | input | bool | 0 |  | Field +0x5c of the local player's entity slot is not -1. |
| `candidate_found` | input | bool | 1 |  | Some later slot below 0xff has type byte +9 == 1, state byte +2 != 0x0a and field +0x5c == -1. |
| `combat_lighting` | input | bool | 0 |  | cut_CombatCutsceneLightingActive: a combat cutscene is on screen. |
| `mode_flag4` | input | bool | 0 |  | gm_ClientModeFlags & 4 (mask 4). The meaning of this client mode flag is not established. |
| `action` | output | int | 0 | 1 = D: stage cutscene packet type 4, 2 = P: set player entity level 1, 3 = G: free character model of selected person, 4 = J: write 2 to the blocked field, 5 = U: add random amount to field +0x24, 6 = B: message 0x47 for selected building, 7 = H: link player with a free entity, 8 = I: mission override, 9 = W: spawn seated character, 10 = K: message 0x72 for selected person, 11 = L: destroy building object, 12 = C: stage cutscene packet type 6, 13 = A: sit toggle, 14 = S: system message 0x11 | Action that ran, 0 when the key did nothing. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_DispatchDebugHotkey` | native disassembly | RELOC | GOLDTL `0x00535ec0` | [`d2_DispatchDebugHotkey.c`](../../../../src/Develop/Units/d2.v1/d2_DispatchDebugHotkey.c) |

## Sub-machines

- [Debug sit toggle (A key)](runtime-debug-sit-toggle.md): The A debug key keeps a marker byte in the local player's entity slot and flips it between 0 and 0x0f on every press. With a person selected, the press also cancels that person's queued actions and makes the person stand up when seated or sit down when standing.

## Notes

- d2_DispatchDebugHotkey was SIZE_MISMATCH when this was read. The jump table (targets at 0x0053656c, index bytes at 0x005365a8) and every guard were read from the native code. The C source agrees with them.
- The key letters assume a QWERTY layout. On a German keyboard the same scancodes carry the same letters for all keys used here.
- Byte +0x166 is the public office held (0 for none; +0x167 is the highest office so far, +0x168 the office applied for, +0x169 the guild office 0x1E..0x21). A toggles it on the local player, and D picks the first other office holder.
- No other machine models this function; debug-key-mode (game-rules) covers the caller gm_DispatchDebugMode.
- gm_DispatchDebugMode (0x005365d0) belongs to another slice. It was only read far enough to see the call condition gm_CachedDebugMode == 2.
- The time offset in the two cutscene requests is gm_AddTime(time, 0, 0x1e, 0). gm_AddTime (GOLDTL 0x00500bb0, EXACT) takes hours, minutes and seconds of the game clock, so the cutscenes are stamped 30 game minutes ahead.
- The C body has status SIZE_MISMATCH. The key to handler mapping was read from the byte table at 0x005365a8 and the jump table at 0x0053656c, and every handler was compared with the C text. They agree.
- The function does not clear io_LastKeyScancode (0x014cf950), but io_PollKeyboardInput sets it to 0 at the start of every input drain (0x004124b3, io_PollKeyboardInput.c:61), so a key stays set only until the next drain.
- Scancode letters are the DirectInput set 1 keys on a US layout. The key names are added here, the code only has the numbers.
- Record field +0x02 is the person kind (8 child of a family, 0x0A the town, see entity-kind-lifecycle) and +0x166 the public office. The purpose of +0x08, +0x09, +0x24, +0x50 and +0x5c is not named in the source. The meaning of action kinds 0x47 and 0x72 comes from the actions slice.
- The caller is gm_DispatchDebugMode (src/Develop/DieGildeAddOn/game/gm_DispatchDebugMode.c:34): numpad scancodes 0x4f, 0x50 and 0x52 set gm_CachedDebugMode to 1, 2 and 0, and mode 2 routes keys here. That file belongs to another slice and is not a source of this machine.
- The function has a GOLDTL address only.
- key-w at 0x00536212: Spawn a test character in the current building (interior building first, else visited building) with cm_SendAllocCharacter(0, building id, sv_SelectedBuilding +2, 0, 4, 0, ""). The command queue is stepped until the command has a status. If the new person has a model object, bit 0x10 of its byte +0x8d is set, "ub_BIERKRUG" is attached to slot 2, and the animations "sitzend/hinsetzen" and "sitzend/sitz_schreiben" (argument 4) are queued.
- key-s at 0x00536532: cm_RequestSysMessage(0x11, buffer) with a zeroed 0x7c byte buffer whose first dword is -1.
- key-d at 0x00535eeb: Stage a type 4 cutscene packet (byte +0x08 = 4, byte +0x26 = 0x22, +0x14 = -1, byte +0x30 = 2). Sender and first actor are the local player's entity id. The second actor is the first table record that is in use, holds a public office (nonzero byte +0x166) and is not the local player. The time stamp is the game time plus 0x1e in the second gm_AddTime field.
- key-h at 0x005361ba: Link the local player to a partner: search records after the local slot, up to index 0xfe, for one with byte +0x09 == 1, byte +0x02 != 0x0a and +0x5c == -1. That record gets byte +0x02 = 8, +0x5c = local entity id and the local word +0x50. The local record gets +0x5c = partner entity id and byte +0x08 = 0.
- key-k at 0x005362ed: Send message type 0x72 (byte +0x04) with +0x0c = -1, byte +0x36 = 2, sender = local entity id, the game time at +0x28, and the selected person's id (+0x04) at +0x5c.
- key-c at 0x005363bd: Stage a type 6 cutscene packet (byte +0x08 = 6, byte +0x26 = 0x20, +0x14 = -1, byte +0x30 = 2). +0x0c and +0x34 are the local player's entity id. +0x38 is the entity id of the first record from index 1 whose byte +0x09 differs from the local player's; when none differs the loop ends at index 768 and reads the id one record past the 768 entry table (0x005363f7). Time stamp as for key D.
- key-b at 0x00536093: Send message type 0x47 (byte +0x04) with +0x0c = -1, byte +0x36 = 2, sender = local entity id, the game time at +0x28, +0x5c = local entity id, +0x58 = entity id of the record indexed by the selected building's word +0x27, word +0x60 = 0x1d6d and word +0x62 = 0x1d76.

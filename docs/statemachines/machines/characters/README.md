# characters: state machines

Generated. Do not edit.

[Atlas](../../README.md) · [Coverage](../../coverage.md)

41 machines, 184 states, 474 transitions. 142 of 142 source files ruled on.

## Hierarchy

- [Characters overview](characters-overview.md) (dispatcher, level 1, 14 states)
  - [Bepflanzung (planting) placement loop](ob-bepflanzung-dialog.md) (sequence, level 2, 4 states)
  - [Character action dispatch](ch-action-queue.md) (dispatcher, level 2, 19 states)
    - [Action queue entry lifecycle](ch-action-entry-lifecycle.md) (lifecycle, level 3, 3 states)
    - [Fade action (kind 56)](ch-fade-action.md) (fsm, level 3, 4 states)
    - [Sit down animation event (kind 47)](ch-animation-event.md) (fsm, level 3, 3 states)
      - [Finish animation helper](ch-finish-animation.md) (fsm, level 4, 2 states)
    - [Stand up animation (kind 48)](ch-stand-up-animation.md) (fsm, level 3, 3 states)
    - [Walk on path action (kind 45)](ch-walk-on-path.md) (fsm, level 3, 7 states)
      - [Footstep sound latch](ch-footstep-sound.md) (fsm, level 4, 2 states)
      - [Walk rotation (ch_WalkOnPathRotation)](ch-walk-rotation.md) (fsm, level 4, 3 states)
      - [Waypoint advance (ch_UpdateWalkOnPath)](ch-walk-waypoint-advance.md) (fsm, level 4, 4 states)
        - [Replan around blocking walkers](ch-replan-blocked-path.md) (sequence, level 4, 7 states)
    - [Walk on path action, variant 58](ch-walk-on-path-58.md) (fsm, level 3, 6 states)
    - [Walk to random dummy (kind 57)](ch-walk-to-random-dummy.md) (sequence, level 3, 2 states)
    - [Action completion callback latch](ch-action-completion-latch.md) (fsm, level 4, 2 states)
    - [Take and drop object actions (kinds 49 and 50)](ch-take-object-action.md) (fsm, level 4, 4 states)
    - [Turn 90 action (kind 7)](ch-turn90-action.md) (fsm, level 4, 3 states)
    - [Turn 90 start (direction choice)](ch-turn90-start.md) (fsm, level 4, 5 states)
    - [Wait action (kind 59)](ch-wait-action.md) (fsm, level 4, 3 states)
  - [Character flag word (+0x8c)](ch-character-flags.md) (flags, level 2, 2 states)
    - [Animation pause toggle](ch-animation-pause.md) (fsm, level 4, 2 states)
    - [Pending separation offset](ch-pending-position.md) (fsm, level 4, 2 states)
  - [Character update pass (ch_Update)](ch-update-frame.md) (sequence, level 2, 11 states)
    - [Animation slots and morph transitions](ch-ani-morph.md) (fsm, level 3, 6 states)
    - [Attached model follow (cart)](ch-attached-model-follow.md) (fsm, level 3, 2 states)
    - [Global fade slots](ch-fade-slots.md) (lifecycle, level 3, 2 states)
    - [Low poly model switch](ch-lowpoly-switch.md) (fsm, level 3, 3 states)
      - [Low poly walk clip](ch-lowpoly-walk-anim.md) (fsm, level 4, 3 states)
    - [Idle noise animation](ch-idle-noise-animation.md) (fsm, level 4, 3 states)
  - [Connect building to the city path map](rd-connect-building-to-supermap.md) (sequence, level 2, 7 states)
  - [Scene object record reader (rd_object)](rd-object-reader.md) (dispatcher, level 2, 11 states)
  - [Character slot table (ch_CharacterSlots)](ch-character-slot-lifecycle.md) (lifecycle, level 3, 3 states)
  - [Context character update (Gold combat scene)](ch-context-characters-update.md) (sequence, level 3, 5 states)
    - [Context character counter (+8)](ch-context-counter-e8.md) (fsm, level 4, 6 states)
    - [Gear 0x172 visibility](ch-context-stealth-visibility.md) (fsm, level 4, 4 states)
  - [Create character at scene object](ch-create-at-scene-object.md) (lifecycle, level 3, 2 states)
  - [Held object attachment](ch-held-object-attachment.md) (lifecycle, level 3, 2 states)
  - [Start movement request (packet 0x35)](ch-start-movement-request.md) (protocol, level 3, 4 states)
  - [Step to target position counter](ch-step-to-target.md) (fsm, level 3, 2 states)
  - [Custom portrait head set ring](gm-portrait-scratch-ring.md) (sequence, level 4, 2 states)

## All machines

| Machine | Kind | Level | States | Transitions | Evidence | Summary |
| --- | --- | ---: | ---: | ---: | --- | --- |
| [Action completion callback latch](ch-action-completion-latch.md) | fsm | 4 | 2 | 5 | source | Byte +0x85 of the character remembers the started byte (+0x6c) of the animation for which the action's completion callback already ran. ch_ExecuteAction calls the callback once per attached animation, when the animation frame reaches the entry's threshold. |
| [Action queue entry lifecycle](ch-action-entry-lifecycle.md) | lifecycle | 3 | 3 | 10 | source | One of the 2000 entries of ch_ActionQueuePool. ch_InsertAction links an entry in front of an existing one, ch_ExecuteAction runs it while it is the head, and ch_RemoveQueueEntry unlinks and clears it. |
| [Animation pause toggle](ch-animation-pause.md) | fsm | 4 | 2 | 6 | source | ch_SetAnimationPaused deactivates or reactivates the current clip of a character that has an action, and mirrors the state in flag 0x4. ch_Update skips characters with that flag. |
| [Animation slots and morph transitions](ch-ani-morph.md) | fsm | 3 | 6 | 25 | source | A character has three animation slots: the current clip (+0x70), the morph clip that blends between two clips (+0x7c) and the pending animation stream (+0x80). ch_CheckAniMorph runs once per ch_Update pass and moves a pending stream through a morph into the current slot. ch_FinishAni starts a morph back to the standing pose. |
| [Attached model follow (cart)](ch-attached-model-follow.md) | fsm | 3 | 2 | 8 | source | A character can pull an attached model, referenced by the record at +0x124. The record caches the character's last position. ch_UpdateAttachedModelPosition moves the model behind the character at a distance of 70 units whenever the character left the cached position, and eases its height to the ground. |
| [Bepflanzung (planting) placement loop](ob-bepflanzung-dialog.md) | sequence | 2 | 4 | 25 | native | ob_HandleBepflanzung is the modal loop for planting on a building's plot (Bepflanzung = planting). It opens the plant bar, shows a preview object under the cursor, colors it red where planting is not allowed, sends a plant command on a left click and runs until the frame loop reports the dialog as closed. Verified against the native body because the C body is NEAR_MATCHING. |
| [Character action dispatch](ch-action-queue.md) | dispatcher | 2 | 19 | 37 | source | Each character owns a linked queue of action entries. ch_ExecuteAction runs the handler of the head entry once per ch_Update pass. ch_InitActionQueue registers one handler per action kind in ch_ActionDefinitions. |
| [Character flag word (+0x8c)](ch-character-flags.md) | flags | 2 | 2 | 22 | native | The 16 bit word at +0x8c of a character holds independent state bits. Each bit gates part of ch_Update, the action handlers or the renderer. This machine lists every bit and the places in this slice that set or clear it. |
| [Character slot table (ch_CharacterSlots)](ch-character-slot-lifecycle.md) | lifecycle | 3 | 3 | 19 | source | ch_CharacterSlots holds 768 pointers to 0x244 byte character records. ch_Create takes the first empty slot and writes its index into the record; a save game load claims a given slot with ch_AllocateCharacterSlot. ch_DestroyCharacter empties the slot, marks the record with -1 and frees it together with its action queue entries and 3D objects. Clear and shutdown destroy every occupied slot. |
| [Character update pass (ch_Update)](ch-update-frame.md) | sequence | 2 | 11 | 21 | source | One ch_Update call per game frame. It stamps the update time, refreshes the path grid backups when the active scene changed, then walks all 768 character slots and runs the animation, action, attachment, low poly and idle steps for each used slot. The pass ends with the global fade slots. |
| [Characters overview](characters-overview.md) | dispatcher | 1 | 14 | 26 | native | What a person in the 3D world does: the update pass, the action queue, movement, flags, held objects and creation, together with the scene records and paths they use. |
| [Connect building to the city path map](rd-connect-building-to-supermap.md) | sequence | 2 | 7 | 15 | native | rd_ConnectBuildingToSupermap draws a path from a new building to the city's walkable network. It builds a temporary path map, finds the building plot (Bauplatz), searches a path from each front corner of the plot, joins the two with a straight line, checks the door and finally paints the path cells into the city texture map. Every failure frees the temporary map and returns 0. Read from the native body (SIZE_MISMATCH). |
| [Context character counter (+8)](ch-context-counter-e8.md) | fsm | 4 | 6 | 12 | native | Byte +8 of a context character counts down from 4 once per 350 game ticks while the local player is the active one. Each step except the last requests a lifespan reduction; at 1 the byte is replaced by 100, which stops the countdown. |
| [Context character update (Gold combat scene)](ch-context-characters-update.md) | sequence | 3 | 5 | 9 | native | ch_UpdateContextCharacters (GOLD; cut_UpdateCombatEffects in GOLDTL and GOLDDETL) runs once per frame over the 32 entries of ch_ContextCharacters. Every 350 game ticks it steps a per character counter, then for each character it updates the visibility of a special gear effect and turns the character toward its current target, and it ends with the floating damage popups. Read from the native body because the C body is a STUB. |
| [Create character at scene object](ch-create-at-scene-object.md) | lifecycle | 3 | 2 | 4 | source | ch_CreateCharacterAtSceneObject spawns a character at a named scene object, turns it to the object's heading, places it on the ground and initializes its walk fields. |
| [Custom portrait head set ring](gm-portrait-scratch-ring.md) | sequence | 4 | 2 | 3 | native | Characters with a custom portrait name (entity +0x1f4 and portrait id +0x18c) get a head set built on the fly. gm_SelectEntityHeadSet keeps eight scratch head sets and a cursor; each request advances the cursor modulo 8 and overwrites that entry with the name and four copies of the portrait id minus 0x639, so up to eight such head sets are valid at the same time. |
| [Fade action (kind 56)](ch-fade-action.md) | fsm | 3 | 4 | 8 | source | Handler of action kind 56. It fades a character and its attached and low poly models in or out over 50 update ticks. A character that is not in the rendered scene and sector is switched at once. A fade in next to another character is postponed by a wait action. |
| [Finish animation helper](ch-finish-animation.md) | fsm | 4 | 2 | 8 | source | ch_FinishAnimation is polled by animation handlers. On the first call of an entry without a clip it attaches the motion of the entry's kind. Later it returns -1 once the clip ended or the entry was cancelled, and the stage byte (+0x10) while the clip still runs. |
| [Footstep sound latch](ch-footstep-sound.md) | fsm | 4 | 2 | 8 | source | ch_PlayFootstepSound plays one surface sample when the walk animation enters frame 4, 12, 18 or 24. Byte +0x100 of the walk entry latches the frame so that a frame sounds once, and ch_FootstepVoicesThisFrame limits the game to three footstep voices per ch_Update pass. |
| [Gear 0x172 visibility](ch-context-stealth-visibility.md) | fsm | 4 | 4 | 4 | native | A context character whose equipped combat gear has kind 0x172 is drawn half transparent for a player who controls it, fades in for others as an opposing character comes closer than 100 units, and is invisible otherwise. The state is recomputed on every call. |
| [Global fade slots](ch-fade-slots.md) | lifecycle | 3 | 2 | 4 | source | ch_FadeSlots holds 16 fades that run outside the action queue. ch_StartFade claims the first free slot, ch_UpdateFades steps every used slot at the end of ch_Update and frees it when alpha reaches 0 or 255. |
| [Held object attachment](ch-held-object-attachment.md) | lifecycle | 3 | 2 | 6 | source | Keeps body attachment slot 2 of an entity's character in line with its equipped combat gear. The attachment model is ob_<OBJECT NAME> in upper case. +0x64 of the character holds the attached scene object (right hand), and the name stored at the start of that object is compared with the wanted name. |
| [Idle noise animation](ch-idle-noise-animation.md) | fsm | 4 | 3 | 8 | source | ch_Update plays a looping idle animation on a character that has no action and no animation. Flag 0x1000 of the flag word arms the feature and flag 0x2000 records that the idle animation is attached. |
| [Low poly model switch](ch-lowpoly-switch.md) | fsm | 3 | 3 | 9 | source | A character can carry a second, low poly model (+0x22c). ch_Updatelowpoly decides on every call which of the two models is shown: by the global low poly mode, the force flag, the camera distance in the city and whether the character is in the rendered sector. |
| [Low poly walk clip](ch-lowpoly-walk-anim.md) | fsm | 4 | 3 | 5 | source | In the city the low poly model plays its own walk clip while the high poly model has a walk or cart clip. ch_Updatelowpoly attaches the clip, copies the playback speed each call and removes it when the character stops. A failed attach sets flag 0x80 and disables the feature for this character. |
| [Pending separation offset](ch-pending-position.md) | fsm | 4 | 2 | 12 | native | Flag 0x1 of the character flag word marks a small offset (+0x54, +0x58, +0x5c) that pushes a standing character away from its neighbors. ch_ApplyCharacterSeparation stores it, ch_UpdatePendingPositions applies it to the position and clears the flag. |
| [Replan around blocking walkers](ch-replan-blocked-path.md) | sequence | 4 | 7 | 15 | native | ch_ReplanBlockedPath checks the walkers near a walking character, records them in the blocker cache (+0x90), marks their cells in the shared path grid and searches a new path for the next 16 waypoints. The return value tells ch_UpdateWalkOnPath to continue, wait or give up. Read from the native body (SIZE_MISMATCH in every edition). |
| [Scene object record reader (rd_object)](rd-object-reader.md) | dispatcher | 2 | 11 | 20 | source | rd_object reads one object record from a scene stream and recurses into its child and sibling records. The object kind selects which field block follows the header. The stream version gates most optional fields. |
| [Sit down animation event (kind 47)](ch-animation-event.md) | fsm | 3 | 3 | 5 | source | Handler of action kind 47. The first call attaches the named clip and marks the character as owned by an animation event (flag 0x2). When the clip is finished the character gets the sitting flag (0x10) and the entry is removed. |
| [Stand up animation (kind 48)](ch-stand-up-animation.md) | fsm | 3 | 3 | 6 | source | Handler of action kind 48 (0x30). It waits until the character has no clip and no morph, plays the stand up clip named in the entry and clears the sitting flag when the clip ended. ch_CancelActionQueue queues it with sitzend/aufstehen for a sitting character. |
| [Start movement request (packet 0x35)](ch-start-movement-request.md) | protocol | 3 | 4 | 5 | source | ch_StartMovement builds the client packet 0x35 that asks the server to move an entity. For mode 0 without a target it first resolves the target from the destination record and falls back to mode 1 when nothing is found. |
| [Step to target position counter](ch-step-to-target.md) | fsm | 3 | 2 | 6 | source | Byte +0x110 of a character counts the remaining steps of a short glide to the target position at +0x114. Each ch_StepToTargetPosition call moves the node offset 0.4 units toward the target and decrements the counter. |
| [Take and drop object actions (kinds 49 and 50)](ch-take-object-action.md) | fsm | 4 | 4 | 13 | source | Handlers of the take object (kind 49) and drop object (kind 50) actions. Each plays an optional motion and attaches or detaches the object in the hand slot when the motion reaches the trigger frame stored in the entry; the trigger field is then overwritten with 99999999 as a done marker. When the motion ends the slot change is made late if the trigger frame was never reached, and the entry is removed. |
| [Turn 90 action (kind 7)](ch-turn90-action.md) | fsm | 4 | 3 | 9 | native | Handler of action kind 7. It waits until the character has no clip or morph playing, then on its first run attaches a quarter turn clip chosen by the sign of the angle and starts a two key transform animation that rotates the character. Later runs remove the entry once the clip or the transform animation has finished; when the clip ends the stored target rotation is applied. |
| [Turn 90 start (direction choice)](ch-turn90-start.md) | fsm | 4 | 5 | 5 | native | ch_StartTurn90Animation picks the turn clip from the sign of the requested angle, then creates a two key transform animation (+0x78) that rotates the character by the angle. Read from the native body because the C body is SIZE_MISMATCH. |
| [Wait action (kind 59)](ch-wait-action.md) | fsm | 4 | 3 | 4 | source | Handler of action kind 59 (0x3b). The first call stores gm_GameTicks in the entry, later calls remove the entry once the duration parameter has passed or the entry was cancelled. |
| [Walk on path action (kind 45)](ch-walk-on-path.md) | fsm | 3 | 7 | 25 | source | Handler of action kind 0x2d. The first call builds a grid path to the target cell, later calls start the walk animation, advance along the waypoints, turn the character and finish with a morph back to standing. The phase is spread over the call counter (+0xc), the started flag (+0x104), the block time stamp (+0x154) and the flag word (+0x160). |
| [Walk on path action, variant 58](ch-walk-on-path-58.md) | fsm | 3 | 6 | 17 | native | Handler of action kind 58 (0x3a). It allocates a zero filled buffer of 256 waypoints instead of searching a path, attaches the walk animation and then steps through the non-zero waypoints with its own inlined turn, footstep and speed code. Read from the native body because the C body is SIZE_MISMATCH in every edition. |
| [Walk rotation (ch_WalkOnPathRotation)](ch-walk-rotation.md) | fsm | 4 | 3 | 14 | source | The sign of the yaw field (+0x108) of a walk entry selects the turn direction toward the current waypoint. At zero the character walks straight and the function only checks whether it overshot the waypoint. |
| [Walk to random dummy (kind 57)](ch-walk-to-random-dummy.md) | sequence | 3 | 2 | 3 | source | Handler of action kind 57. Its single working call picks a random dummy object of the room, inserts a walk action (kind 0x2d) to it in front of itself and removes its own entry. |
| [Waypoint advance (ch_UpdateWalkOnPath)](ch-walk-waypoint-advance.md) | fsm | 4 | 4 | 8 | source | Advances the waypoint index (+0xf8) of a walk entry when the animation reached the current waypoint, replans around other walkers first, and decides how the walk ends when the index reaches the waypoint count (+0xf0). |

# Character action dispatch

Generated from [`data/characters/ch-action-queue.json`](../../data/characters/ch-action-queue.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md)

Each character owns a linked queue of action entries. ch_ExecuteAction runs the handler of the head entry once per ch_Update pass. ch_InitActionQueue registers one handler per action kind in ch_ActionDefinitions.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-action-queue)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 19 | 37 |  |

Reviewed: a second reader compared every transition with the code.

![Character action dispatch](../../svg/characters/ch-action-queue.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No handler running" as s0
    state "7 Turn 90 degrees" as s1
    state "0 Finish animation (also fallback for unregistered kinds)" as s2
    state "23 Play animation" as s3
    state "45 Walk on path" as s4
    state "58 Walk on path, variant 58" as s5
    state "57 Walk to random dummy" as s6
    state "46 Play animation (kind 46)" as s7
    state "47 Sit down animation event" as s8
    state "48 Stand up animation" as s9
    state "49 Take object" as s10
    state "50 Drop object" as s11
    state "51 Move to universe" as s12
    state "53 Turn towards" as s13
    state "54 Attach animation" as s14
    state "55 Set visibility" as s15
    state "56 Fade in or out" as s16
    state "59 Wait" as s17
    state "52 Use gate" as s18
    [*] --> s0
    s0 --> s0: execute [!has_head]
    s0 --> s1: execute [kind == 7]
    s0 --> s2: execute [kind == 0]
    s0 --> s3: execute [kind == 23]
    s0 --> s4: execute [kind == 45]
    s0 --> s5: execute [kind == 58]
    s0 --> s6: execute [kind == 57]
    s0 --> s7: execute [kind == 46]
    s0 --> s8: execute [kind == 47]
    s0 --> s9: execute [kind == 48]
    s0 --> s10: execute [kind == 49]
    s0 --> s11: execute [kind == 50]
    s0 --> s12: execute [kind == 51]
    s0 --> s13: execute [kind == 53]
    s0 --> s14: execute [kind == 54]
    s0 --> s15: execute [kind == 55]
    s0 --> s16: execute [kind == 56]
    s0 --> s17: execute [kind == 59]
    s0 --> s18: execute [kind == 52]
    s1 --> s0: return
    s2 --> s0: return
    s3 --> s0: return
    s4 --> s0: return
    s5 --> s0: return
    s6 --> s0: return
    s7 --> s0: return
    s8 --> s0: return
    s9 --> s0: return
    s10 --> s0: return
    s11 --> s0: return
    s12 --> s0: return
    s13 --> s0: return
    s14 --> s0: return
    s15 --> s0: return
    s16 --> s0: return
    s17 --> s0: return
    s18 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No handler running |  | initial | Between ch_ExecuteAction calls, or the queue head (+0x128) is null. |  |
| 7 Turn 90 degrees | `7` | normal | Handler ch_ExecuteTurn90. |  |
| 0 Finish animation (also fallback for unregistered kinds) | `0` | normal | Handler ch_ExecFinishAnimation. |  |
| 23 Play animation | `23` | normal | Handler ch_ExecPlayAnimation. |  |
| 45 Walk on path | `45` | normal | Handler ch_WalkOnPath. | [Walk on path action (kind 45)](ch-walk-on-path.md) |
| 58 Walk on path, variant 58 | `58` | normal | Handler ch_WalkOnPath58. | [Walk on path action, variant 58](ch-walk-on-path-58.md) |
| 57 Walk to random dummy | `57` | normal | Handler ch_RunWalkToRandomDummy. | [Walk to random dummy (kind 57)](ch-walk-to-random-dummy.md) |
| 46 Play animation (kind 46) | `46` | normal | Handler ch_ExecPlayAnimation. |  |
| 47 Sit down animation event | `47` | normal | Handler ch_RunAnimationEvent. | [Sit down animation event (kind 47)](ch-animation-event.md) |
| 48 Stand up animation | `48` | normal | Handler ch_RunStandUpAnimation. | [Stand up animation (kind 48)](ch-stand-up-animation.md) |
| 49 Take object | `49` | normal | Handler ch_TakingObject. |  |
| 50 Drop object | `50` | normal | Handler ch_DroppingObject. |  |
| 51 Move to universe | `51` | normal | Handler ch_Move2Universe. |  |
| 53 Turn towards | `53` | normal | Handler ch_ExecTurnTowards. |  |
| 54 Attach animation | `54` | normal | Handler ch_ExecuteAttachAnimation. |  |
| 55 Set visibility | `55` | normal | Handler ch_DequeueIfIdle. |  |
| 56 Fade in or out | `56` | normal | Handler ch_UpdateFade. | [Fade action (kind 56)](ch-fade-action.md) |
| 59 Wait | `59` | normal | Handler ch_UpdateWait. | [Wait action (kind 59)](ch-wait-action.md) |
| 52 Use gate | `52` | normal | Handler UsingGate. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No handler running | execute | `!has_head` | No handler running | The character has nothing queued, so no handler runs this frame. ret is 0 only when +0x128 is null; a head entry without owner or handler also runs nothing but returns 1 (character.c:274). | `ret = 0` |  | `character.c:270` |
| 1 | No handler running | execute | `kind == 7` | 7 Turn 90 degrees | The head action is a quarter turn on the spot. |  | `ch_ExecuteTurn90` | `ch_InitActionQueue.c:38` |
| 2 | No handler running | execute | `kind == 0` | 0 Finish animation (also fallback for unregistered kinds) | The head action waits for the current animation to end. |  | `ch_ExecFinishAnimation` | `ch_InitActionQueue.c:39` |
| 3 | No handler running | execute | `kind == 23` | 23 Play animation | The head action plays a named animation. |  | `ch_ExecPlayAnimation` | `ch_InitActionQueue.c:40` |
| 4 | No handler running | execute | `kind == 45` | 45 Walk on path | The head action walks the character along a path over the map grid. |  | `ch_WalkOnPath` | `ch_InitActionQueue.c:41` |
| 5 | No handler running | execute | `kind == 58` | 58 Walk on path, variant 58 | The head action walks the character along a prepared waypoint list. |  | `ch_WalkOnPath58` | `ch_InitActionQueue.c:42` |
| 6 | No handler running | execute | `kind == 57` | 57 Walk to random dummy | The head action sends the character to a randomly chosen marker of the scene. |  | `ch_RunWalkToRandomDummy` | `ch_InitActionQueue.c:43` |
| 7 | No handler running | execute | `kind == 46` | 46 Play animation (kind 46) | The head action plays a named animation through the second registration of the same handler. |  | `ch_ExecPlayAnimation` | `ch_InitActionQueue.c:44` |
| 8 | No handler running | execute | `kind == 47` | 47 Sit down animation event | The head action plays an animation that triggers a game event at a given frame. |  | `ch_RunAnimationEvent` | `ch_InitActionQueue.c:45` |
| 9 | No handler running | execute | `kind == 48` | 48 Stand up animation | The head action makes a sitting character stand up. |  | `ch_RunStandUpAnimation` | `ch_InitActionQueue.c:46` |
| 10 | No handler running | execute | `kind == 49` | 49 Take object | The head action makes the character pick up an object. |  | `ch_TakingObject` | `ch_InitActionQueue.c:47` |
| 11 | No handler running | execute | `kind == 50` | 50 Drop object | The head action makes the character put down an object. |  | `ch_DroppingObject` | `ch_InitActionQueue.c:48` |
| 12 | No handler running | execute | `kind == 51` | 51 Move to universe | The head action moves the character into another scene (Universe). |  | `ch_Move2Universe` | `ch_InitActionQueue.c:49` |
| 13 | No handler running | execute | `kind == 53` | 53 Turn towards | The head action turns the character toward a target. |  | `ch_ExecTurnTowards` | `ch_InitActionQueue.c:50` |
| 14 | No handler running | execute | `kind == 54` | 54 Attach animation | The head action attaches an animation without waiting for it. |  | `ch_ExecuteAttachAnimation` | `ch_InitActionQueue.c:51` |
| 15 | No handler running | execute | `kind == 55` | 55 Set visibility | The head action removes itself once the character is idle. |  | `ch_DequeueIfIdle` | `ch_InitActionQueue.c:52` |
| 16 | No handler running | execute | `kind == 56` | 56 Fade in or out | The head action fades the character in or out. |  | `ch_UpdateFade` | `ch_InitActionQueue.c:53` |
| 17 | No handler running | execute | `kind == 59` | 59 Wait | The head action makes the character wait for a time. |  | `ch_UpdateWait` | `ch_InitActionQueue.c:54` |
| 18 | No handler running | execute | `kind == 52` | 52 Use gate | The head action walks the character through a gate. |  | `UsingGate` | `ch_InitActionQueue.c:55` |
| 19 | 7 Turn 90 degrees | return |  | No handler running | zustand (+0xc) is incremented after the handler returns. | `ret = 1` |  | `character.c:276` |
| 20 | 0 Finish animation (also fallback for unregistered kinds) | return |  | No handler running | zustand (+0xc) is incremented after the handler returns. | `ret = 1` |  | `character.c:276` |
| 21 | 23 Play animation | return |  | No handler running | zustand (+0xc) is incremented after the handler returns. | `ret = 1` |  | `character.c:276` |
| 22 | 45 Walk on path | return |  | No handler running | zustand (+0xc) is incremented after the handler returns. | `ret = 1` |  | `character.c:276` |
| 23 | 58 Walk on path, variant 58 | return |  | No handler running | zustand (+0xc) is incremented after the handler returns. | `ret = 1` |  | `character.c:276` |
| 24 | 57 Walk to random dummy | return |  | No handler running | zustand (+0xc) is incremented after the handler returns. | `ret = 1` |  | `character.c:276` |
| 25 | 46 Play animation (kind 46) | return |  | No handler running | zustand (+0xc) is incremented after the handler returns. | `ret = 1` |  | `character.c:276` |
| 26 | 47 Sit down animation event | return |  | No handler running | zustand (+0xc) is incremented after the handler returns. | `ret = 1` |  | `character.c:276` |
| 27 | 48 Stand up animation | return |  | No handler running | zustand (+0xc) is incremented after the handler returns. | `ret = 1` |  | `character.c:276` |
| 28 | 49 Take object | return |  | No handler running | zustand (+0xc) is incremented after the handler returns. | `ret = 1` |  | `character.c:276` |
| 29 | 50 Drop object | return |  | No handler running | zustand (+0xc) is incremented after the handler returns. | `ret = 1` |  | `character.c:276` |
| 30 | 51 Move to universe | return |  | No handler running | zustand (+0xc) is incremented after the handler returns. | `ret = 1` |  | `character.c:276` |
| 31 | 53 Turn towards | return |  | No handler running | zustand (+0xc) is incremented after the handler returns. | `ret = 1` |  | `character.c:276` |
| 32 | 54 Attach animation | return |  | No handler running | zustand (+0xc) is incremented after the handler returns. | `ret = 1` |  | `character.c:276` |
| 33 | 55 Set visibility | return |  | No handler running | zustand (+0xc) is incremented after the handler returns. | `ret = 1` |  | `character.c:276` |
| 34 | 56 Fade in or out | return |  | No handler running | zustand (+0xc) is incremented after the handler returns. | `ret = 1` |  | `character.c:276` |
| 35 | 59 Wait | return |  | No handler running | zustand (+0xc) is incremented after the handler returns. | `ret = 1` |  | `character.c:276` |
| 36 | 52 Use gate | return |  | No handler running | zustand (+0xc) is incremented after the handler returns. | `ret = 1` |  | `character.c:276` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `execute` | ch_ExecuteAction() | Called from ch_Update for a character with a queue head. |
| `return` | handler returns | The handler of the head action returns and the character update goes on with the next step. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_head` | input | bool | 1 |  | Queue head (+0x128) is not null and has an owner and a handler. |
| `kind` | input | int | 45 | 0 = ch_ExecFinishAnimation, 7 = ch_ExecuteTurn90, 23 = ch_ExecPlayAnimation, 45 = ch_WalkOnPath, 46 = ch_ExecPlayAnimation, 47 = ch_RunAnimationEvent, 48 = ch_RunStandUpAnimation, 49 = ch_TakingObject, 50 = ch_DroppingObject, 51 = ch_Move2Universe, 52 = UsingGate, 53 = ch_ExecTurnTowards, 54 = ch_ExecuteAttachAnimation, 55 = ch_DequeueIfIdle, 56 = ch_UpdateFade, 57 = ch_RunWalkToRandomDummy, 58 = ch_WalkOnPath58, 59 = ch_UpdateWait | Action kind byte of the head entry (+0x9). |
| `ret` | output | int | 0 |  | Return value of ch_ExecuteAction. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_ExecuteAction` | C source | EXACT | GOLDTL `0x004054b0` | [`character.c`](../../../../src/Develop/DieGildeAddOn/game/character.c) |
| `ch_InitActionQueue` | C source | RELOC | GOLDTL `0x0040bde0` | [`ch_InitActionQueue.c`](../../../../src/Develop/DieGildeAddOn/game/ch_InitActionQueue.c) |
| `ch_DeclareAction` | C source | RELOC | GOLDTL `0x00406210` | [`ch_DeclareAction.c`](../../../../src/Develop/DieGildeAddOn/game/ch_DeclareAction.c) |

## Sub-machines

- [Action completion callback latch](ch-action-completion-latch.md): Byte +0x85 of the character remembers the started byte (+0x6c) of the animation for which the action's completion callback already ran. ch_ExecuteAction calls the callback once per attached animation, when the animation frame reaches the entry's threshold.
- [Action queue entry lifecycle](ch-action-entry-lifecycle.md): One of the 2000 entries of ch_ActionQueuePool. ch_InsertAction links an entry in front of an existing one, ch_ExecuteAction runs it while it is the head, and ch_RemoveQueueEntry unlinks and clears it.
- [Fade action (kind 56)](ch-fade-action.md): Handler of action kind 56. It fades a character and its attached and low poly models in or out over 50 update ticks. A character that is not in the rendered scene and sector is switched at once. A fade in next to another character is postponed by a wait action.
- [Sit down animation event (kind 47)](ch-animation-event.md): Handler of action kind 47. The first call attaches the named clip and marks the character as owned by an animation event (flag 0x2). When the clip is finished the character gets the sitting flag (0x10) and the entry is removed.
- [Stand up animation (kind 48)](ch-stand-up-animation.md): Handler of action kind 48 (0x30). It waits until the character has no clip and no morph, plays the stand up clip named in the entry and clears the sitting flag when the clip ended. ch_CancelActionQueue queues it with sitzend/aufstehen for a sitting character.
- [Take and drop object actions (kinds 49 and 50)](ch-take-object-action.md): Handlers of the take object (kind 49) and drop object (kind 50) actions. Each plays an optional motion and attaches or detaches the object in the hand slot when the motion reaches the trigger frame stored in the entry; the trigger field is then overwritten with 99999999 as a done marker. When the motion ends the slot change is made late if the trigger frame was never reached, and the entry is removed.
- [Turn 90 action (kind 7)](ch-turn90-action.md): Handler of action kind 7. It waits until the character has no clip or morph playing, then on its first run attaches a quarter turn clip chosen by the sign of the angle and starts a two key transform animation that rotates the character. Later runs remove the entry once the clip or the transform animation has finished; when the clip ends the stored target rotation is applied.
- [Turn 90 start (direction choice)](ch-turn90-start.md): ch_StartTurn90Animation picks the turn clip from the sign of the requested angle, then creates a two key transform animation (+0x78) that rotates the character by the angle. Read from the native body because the C body is SIZE_MISMATCH.
- [Wait action (kind 59)](ch-wait-action.md): Handler of action kind 59 (0x3b). The first call stores gm_GameTicks in the entry, later calls remove the entry once the duration parameter has passed or the entry was cancelled.
- [Walk on path action (kind 45)](ch-walk-on-path.md): Handler of action kind 0x2d. The first call builds a grid path to the target cell, later calls start the walk animation, advance along the waypoints, turn the character and finish with a morph back to standing. The phase is spread over the call counter (+0xc), the started flag (+0x104), the block time stamp (+0x154) and the flag word (+0x160).
- [Walk on path action, variant 58](ch-walk-on-path-58.md): Handler of action kind 58 (0x3a). It allocates a zero filled buffer of 256 waypoints instead of searching a path, attaches the walk animation and then steps through the non-zero waypoints with its own inlined turn, footstep and speed code. Read from the native body because the C body is SIZE_MISMATCH in every edition.
- [Walk to random dummy (kind 57)](ch-walk-to-random-dummy.md): Handler of action kind 57. Its single working call picks a random dummy object of the room, inserts a walk action (kind 0x2d) to it in front of itself and removes its own entry.

## Notes

- ch_DeclareAction accepts kinds up to 63 (signed compare) and refuses a slot that already has a handler.
- After the handler and the counter increment, ch_ExecuteAction runs the entry's completion callback when it is due; see ch-action-completion-latch.
- ch_InsertAction replaces a kind without a registered handler by kind 0 and stores the original kind in the first parameter (character.c:151, character.c:207).
- Handlers without a child machine here (kinds 7, 0, 23, 46, 49 to 55, 52) live in files outside this slice's candidate list.
- The third ch_DeclareAction argument is the parameter count copied by ch_InsertAction: 3 for the walk kinds and ch_Move2Universe, 5 for UsingGate, 2 for the turn, 1 or 0 for the rest.

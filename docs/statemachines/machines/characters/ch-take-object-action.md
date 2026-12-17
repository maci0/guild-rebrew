# Take and drop object actions (kinds 49 and 50)

Generated from [`data/characters/ch-take-object-action.json`](../../data/characters/ch-take-object-action.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character action dispatch](ch-action-queue.md)

Handlers of the take object (kind 49) and drop object (kind 50) actions. Each plays an optional motion and attaches or detaches the object in the hand slot when the motion reaches the trigger frame stored in the entry; the trigger field is then overwritten with 99999999 as a done marker. When the motion ends the slot change is made late if the trigger frame was never reached, and the entry is removed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-take-object-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 13 | `entry +0xc (zustand) and entry +0x30 (trigger frame, 99999999 = done)` |

Reviewed: a second reader compared every transition with the code.

![Take and drop object actions (kinds 49 and 50)](../../svg/characters/ch-take-object-action.svg)

```mermaid
stateDiagram-v2
    state "First run (zustand 0)" as s0
    state "Motion playing, slot unchanged" as s1
    state "Slot changed" as s2
    state "Entry removed" as s3
    [*] --> s0
    s0 --> s3: take [!has_motion]
    s0 --> s1: take [has_motion]
    s0 --> s3: drop [!carrying]
    s0 --> s3: drop [carrying && !next_pending]
    s0 --> s1: drop [carrying && next_pending]
    s1 --> s2: take [!next_pending && frame_reached]
    s1 --> s2: drop [!next_pending && frame_reached]
    s1 --> s3: take [!next_pending && finished]
    s1 --> s3: drop [!next_pending && finished]
    s2 --> s3: take [!next_pending && finished]
    s2 --> s3: drop [!next_pending && finished]
    s1 --> s1: take [next_pending]
    s1 --> s1: drop [next_pending]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| First run (zustand 0) | `zustand 0` | initial | The action has not run yet. |  |
| Motion playing, slot unchanged | `+0x30 != 99999999` | normal | The take or drop motion is queued or playing and the trigger frame has not been reached. |  |
| Slot changed | `+0x30 == 99999999` | normal | The object was attached to or detached from the hand slot; the motion plays on to its end. |  |
| Entry removed |  | final | The action left the queue. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | First run (zustand 0) | take | `!has_motion` | Entry removed | Without a motion the object (name +0x130) is attached to slot +0x38 at once and the entry removed. | `done = 1` | `ch_SetBodyAttachment` `ch_RemoveQueueEntry` | `character_object.c:22` |
| 1 | First run (zustand 0) | take | `has_motion` | Motion playing, slot unchanged | The take motion is loaded into +0x170; the same run already goes on to the trigger frame test. |  | `ch_LoadCharacterMotion` | `character_object.c:19` |
| 2 | First run (zustand 0) | drop | `!carrying` | Entry removed | The character holds nothing, so the drop action is removed without effect. |  | `ch_RemoveQueueEntry` | `character_object.c:62` |
| 3 | First run (zustand 0) | drop | `carrying && !next_pending` | Entry removed | No next animation is pending after the optional motion load (no motion, or the load queued nothing), so the slot is emptied at once and the entry removed. | `done = 1` | `ch_LoadCharacterMotion` `ch_SetBodyAttachment` `ch_RemoveQueueEntry` | `character_object.c:69` |
| 4 | First run (zustand 0) | drop | `carrying && next_pending` | Motion playing, slot unchanged | The drop motion is loaded into +0x174 and queued, or another next animation is already pending; the action waits for it to start. |  | `ch_LoadCharacterMotion` | `character_object.c:66` |
| 5 | Motion playing, slot unchanged | take | `!next_pending && frame_reached` | Slot changed | The take motion reached the trigger frame, so the object is attached to the hand slot. | `done = 1` | `ch_SetBodyAttachment` | `character_object.c:32` |
| 6 | Motion playing, slot unchanged | drop | `!next_pending && frame_reached` | Slot changed | The drop motion reached the trigger frame, so the hand slot is emptied. | `done = 1` | `ch_SetBodyAttachment` | `character_object.c:76` |
| 7 | Motion playing, slot unchanged | take | `!next_pending && finished` | Entry removed | The motion ended before the trigger frame, so the object is attached late and the entry removed. The function formats a warning text that is never shown. | `done = 1` | `ch_SetBodyAttachment` `ch_CheckAniMorph` `ch_RemoveQueueEntry` | `character_object.c:39` |
| 8 | Motion playing, slot unchanged | drop | `!next_pending && finished` | Entry removed | The motion ended before the trigger frame, so the slot is emptied late and the entry removed. The function formats a warning text that is never shown. | `done = 1` | `ch_SetBodyAttachment` `ch_CheckAniMorph` `ch_RemoveQueueEntry` | `character_object.c:81` |
| 9 | Slot changed | take | `!next_pending && finished` | Entry removed | The motion has ended after the slot change, so the entry is removed. |  | `ch_CheckAniMorph` `ch_RemoveQueueEntry` | `character_object.c:45` |
| 10 | Slot changed | drop | `!next_pending && finished` | Entry removed | The motion has ended after the slot change, so the entry is removed. |  | `ch_CheckAniMorph` `ch_RemoveQueueEntry` | `character_object.c:89` |
| 11 | Motion playing, slot unchanged | take | `next_pending` | Motion playing, slot unchanged | The motion is still queued as next animation, so the action waits. |  |  | `character_object.c:28` |
| 12 | Motion playing, slot unchanged | drop | `next_pending` | Motion playing, slot unchanged | The motion is still queued as next animation, so the action waits. |  |  | `character_object.c:74` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `take` | ch_TakingObject() | The per frame run of a take object action while it is the head of the character's queue. |
| `drop` | ch_DroppingObject() | The per frame run of a drop object action while it is the head of the character's queue. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_motion` | input | bool | 1 |  | The entry names a motion (+0xf0 not empty). |
| `carrying` | input | bool | 1 |  | The character holds an object (+0x64); checked by the drop action on its first run. |
| `next_pending` | input | bool | 1 |  | The character still has a queued next animation (+0x80), so the motion has not started playing. |
| `frame_reached` | input | bool | 0 |  | A clip is playing (+0x70) and its current frame is at or past the trigger frame (+0x30). |
| `finished` | input | bool | 0 |  | ch_IsAnimationFinished reports that the character's motion has ended. |
| `done` | internal | bool | 0 |  | Trigger frame field +0x30 holds 99999999: the slot change has been made. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_TakingObject` | C source | RELOC | GOLDTL `0x004068e0` | [`character_object.c`](../../../../src/Develop/DieGildeAddOn/game/character_object.c) |
| `ch_DroppingObject` | C source | RELOC | GOLDTL `0x00406b50` | [`character_object.c`](../../../../src/Develop/DieGildeAddOn/game/character_object.c) |

## Notes

- Take and drop share the entry layout: motion name +0xf0, trigger frame +0x30, slot +0x38. Take also uses the object name at +0x130 and stores the motion handle at +0x170; drop stores it at +0x174 and passes a null name to ch_SetBodyAttachment.
- The take action skips the trigger test once +0x30 holds 99999999. The drop action has no such check, but the frame comparison against 99999999 then fails, so the slot is not changed twice.
- Both handlers build a diagnostic string with sprintf into a local buffer and never print it.
- The trigger test compares the first int of the clip structure at +0x70 with the trigger frame; this document reads it as the clip's current frame.

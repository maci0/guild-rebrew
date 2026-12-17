# Cutscene queue scheduler

Generated from [`data/cutscenes/cut-cutscene-scheduler.json`](../../data/cutscenes/cut-cutscene-scheduler.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md)

Follows one entry of the queue of 96 planned cutscenes (Prozess, Duell, Hinrichtung, Auktion and so on) from planning to removal. cut_UpdateCutscenes visits every entry once per frame while the player is in the world view. From 60 minutes before the due time the owning machine checks that everybody is free, may postpone or cancel the event, and at the due time the cutscene is played and its entry released.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-cutscene-scheduler)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 6 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Cutscene queue scheduler](../../svg/cutscenes/cut-cutscene-scheduler.svg)

```mermaid
stateDiagram-v2
    state "Planned" as s0
    state "Checking participants" as s1
    state "Announced" as s2
    state "Deciding at the due time" as s3
    state "Playing" as s4
    state "Removed" as s5
    [*] --> s0
    s0 --> s1: hour-before [is_owner && (flags & 5) == 0 && invited == 0]
    s1 --> s0: [ready == -1]
    s1 --> s0: [ready == 0]
    s1 --> s5: [has_check && check_ok == 0]
    s1 --> s2
    s0 --> s3: due [(flags & 5) == 0]
    s2 --> s3: due
    s3 --> s4: [has_check == 0]
    s3 --> s4: [locked_here && (flags & 0x80) != 0]
    s3 --> s4: [is_owner && (flags & 2) != 0]
    s3 --> s2: [locked_elsewhere && invited]
    s3 --> s0: [locked_elsewhere]
    s3 --> s5
    s4 --> s5: played
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Planned |  | initial | The event is in the calendar and nobody has to do anything yet. |  |
| Checking participants |  | choice | The host machine asks whether everybody can attend and whether the event still makes sense. |  |
| Announced |  | normal | The participants know about the event and the game waits for the planned time. |  |
| Deciding at the due time |  | choice | The time has come and each machine decides whether it has to show or compute this event. |  |
| Playing |  | normal | The scene is on screen, or is computed without being shown. | [Playing one cutscene](cut-execute-cutscene.md) |
| Removed |  | final | The entry is empty and can be used for a new event. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Planned | hour-before | `is_owner && (flags & 5) == 0 && invited == 0` | Checking participants | One hour before the event the hosting machine starts the attendance check. |  | `cut_CutsceneReady` | `cut_UpdateCutscenes.c:62` |
| 1 | Checking participants | automatic | `ready == -1` | Planned | The old host cannot lead the event any more. A new host was requested, so the event is tried again five minutes later. | `delay = delay + 5 + (late_hour ? 540 : 0)` | `gm_AddTime` | `cut_UpdateCutscenes.c:65` |
| 2 | Checking participants | automatic | `ready == 0` | Planned | Somebody is still busy in another scene. The event moves by half an hour, and by nine more hours if that would be at night. | `delay = delay + 30 + (late_hour ? 540 : 0)` | `gm_AddTime` | `cut_UpdateCutscenes.c:72` |
| 3 | Checking participants | automatic | `has_check && check_ok == 0` | Removed | The event has lost its point, for example because the defendant died. It is cancelled on all machines. |  | `cm_RequestRemoveCutscene` | `cut_UpdateCutscenes.c:79` |
| 4 | Checking participants | automatic |  | Announced | Everybody can attend, so the event stays on the calendar. | `invited = 1` |  | `cut_UpdateCutscenes.c:79` |
| 5 | Planned | due | `(flags & 5) == 0` | Deciding at the due time | The time has come on a machine that does not host the event, or the host check was never needed. |  |  | `cut_UpdateCutscenes.c:91` |
| 6 | Announced | due |  | Deciding at the due time | The planned time of an announced event is reached. |  |  | `cut_UpdateCutscenes.c:91` |
| 7 | Deciding at the due time | automatic | `has_check == 0` | Playing | Event types without a check are always played when their time comes. |  | `cut_ExecuteCutscene` | `cut_UpdateCutscenes.c:87` |
| 8 | Deciding at the due time | automatic | `locked_here && (flags & 0x80) != 0` | Playing | The local player is bound to this event and has to watch it. |  | `cut_ExecuteCutscene` | `cut_UpdateCutscenes.c:97` |
| 9 | Deciding at the due time | automatic | `is_owner && (flags & 2) != 0` | Playing | Nobody here takes part, but the host must work out the result. |  | `cut_ExecuteCutscene` | `cut_UpdateCutscenes.c:104` |
| 10 | Deciding at the due time | automatic | `locked_elsewhere && invited` | Announced | The local player belongs to this event but is still bound to another one. Nothing is played or freed; the entry is tried again on the next frame. |  |  | `cut_UpdateCutscenes.c:98` |
| 11 | Deciding at the due time | automatic | `locked_elsewhere` | Planned | The local player belongs to this event but is still bound to another one. Nothing is played or freed; the entry is tried again on the next frame. |  |  | `cut_UpdateCutscenes.c:98` |
| 12 | Deciding at the due time | automatic |  | Removed | The local player does not take part with flag 128, and this machine is not the owner of a flag 2 event, so the entry is dropped without being shown. |  | `cut_FreeCutscene` | `cut_UpdateCutscenes.c:110` |
| 13 | Playing | played |  | Removed | The event is over and its calendar entry is released. |  | `cut_FreeCutscene` | `cut_UpdateCutscenes.c:116` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `hour-before` | 60 minutes before due | The game clock passes the moment one hour before the planned time. |
| `due` | Due time reached | The game clock passes the planned time of the event. |
| `played` | Scene finished | The cutscene has ended and the player is back in the world. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `flags` | input | int | 0 | 0 = no special handling, 1 = played by the round change instead of the clock, 2 = must run on the owner even if no local player takes part, 4 = already running, 32 = widescreen scene, 128 = human participants are locked to this event | Flag byte +0x26 of the queue entry. |
| `is_owner` | input | bool | 1 |  | The local player owns (hosts) the event and therefore decides about it. In a single player game an entry without owner is given to the local player first. |
| `ready` | input | int | 1 | 0 = a participant is busy in another cutscene, 1 = everybody can attend, -1 = the owner had to be replaced | Answer of cut_CutsceneReady, which asks whether all participants can attend. |
| `check_ok` | input | bool | 1 |  | Result of the check function registered for the event type, for example cut_NotifyProzess for a trial. 0 means the event has lost its point. |
| `has_check` | input | bool | 1 |  | The event type has a check function. Hinrichtung, Prozess and most others have one, the bankruptcy scene and the office session do not. |
| `locked_here` | input | bool | 1 |  | The local player takes part, the entry has flag 128, and the player record already names this cutscene. |
| `locked_elsewhere` | input | bool | 0 |  | The local player takes part and the entry has flag 128, but the player record names a different cutscene (or none). |
| `late_hour` | input | bool | 0 |  | The postponed time falls at or after 22:00, so the event would take place at night. |
| `invited` | internal | bool | 0 |  | Entry field +0x28. Set to 1 by cm_ExCutsceneReady on every machine when the host's cutscene ready command (cm_RequestCutsceneReady, sent by cut_CutsceneReady) is accepted; the same handler binds the participants to the event. |
| `delay` | output | int | 0 | 0..100000 | Minutes by which the event was postponed in total. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_UpdateCutscenes` | C source | RELOC | GOLDTL `0x004e6650` | [`cut_UpdateCutscenes.c`](../../../../src/Develop/DieGildeAddOn/game/cut_UpdateCutscenes.c) |
| `cut_FreeCutscene` | C source | RELOC | GOLDTL `0x004e6b10` | [`cutscene.c`](../../../../src/Develop/DieGildeAddOn/game/cutscene.c) |

## Sub-machines

- [Attendance check before a cutscene](cut-cutscene-ready.md): The hosting machine checks that all participants of a planned cutscene can attend. Busy participants are struck off or make the event wait, an absent host is replaced, and at the end all machines have to confirm that they are ready.
- [Cutscenes played at the round change](cut-pending-cutscenes.md): At the end of a round the game plays all cutscenes marked with flag 1 for the local player, one after another in the order in which they were created. Events the player does not take part in are dropped.
- [Playing one cutscene](cut-execute-cutscene.md): Frame around every cutscene. It decides whether the local player sees the scene or only its result is computed, freezes the world, opens the text window, calls the handler of the event type, and puts the world back afterwards.

## Notes

- The model shows one entry. The real function handles all 96 entries in one call.
- An entry with field +4 (done) already set starts 60 minutes early, because line 113 compares with the shifted time. This field can also be set over the network; that path is not modelled.
- Field +0x28 is set only by cm_ExCutsceneReady (command_c/cm_ExCutsceneReady.c:28, RELOC in GOLDTL 0x004cd590), the handler of the ready command that cut_CutsceneReady sends and waits for. That handler also writes the event id into each participant's cutscene_id. The model sets the field at the end of the successful check, which is when cut_CutsceneReady returns 1. If the server rejects the command (cm_ChkCutsceneReady finds a participant bound to another event) the handler leaves +0x28 at 0, cut_CutsceneReady returns 0 and the event is postponed by 30 minutes.

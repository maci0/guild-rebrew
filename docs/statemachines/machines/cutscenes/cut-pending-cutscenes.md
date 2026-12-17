# Cutscenes played at the round change

Generated from [`data/cutscenes/cut-pending-cutscenes.json`](../../data/cutscenes/cut-pending-cutscenes.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Cutscene queue scheduler](cut-cutscene-scheduler.md)

At the end of a round the game plays all cutscenes marked with flag 1 for the local player, one after another in the order in which they were created. Events the player does not take part in are dropped.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-pending-cutscenes)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Cutscenes played at the round change](../../svg/cutscenes/cut-pending-cutscenes.svg)

```mermaid
stateDiagram-v2
    state "Normal play" as s0
    state "Choosing the next one" as s1
    state "Playing" as s2
    state "Queue empty" as s3
    [*] --> s0
    s0 --> s1: round-update
    s1 --> s3: [pending ≤ 0]
    s1 --> s2: [takes_part]
    s1 --> s1
    s2 --> s1: played
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Normal play |  | initial | The round is running and marked events only wait. |  |
| Choosing the next one |  | choice | The oldest waiting event is taken from the queue. |  |
| Playing |  | normal | The player watches or plays the event. The player record names it, so no other event can claim the player. | [Playing one cutscene](cut-execute-cutscene.md) |
| Queue empty |  | final | All waiting events are dealt with. The former cutscene id of the player record is restored on all machines. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Normal play | round-update |  | Choosing the next one | The round ends and waiting events are looked for. |  | `cut_FindLowestIdFlaggedCutscene` | `cut_RunPendingCutscenes.c:24` |
| 1 | Choosing the next one | automatic | `pending <= 0` | Queue empty | Nothing is left to show. |  | `cm_BeginPacketFieldDelta` `cm_AppendCommandSyncField` `cm_SendSetAttribute` | `cut_RunPendingCutscenes.c:35` |
| 2 | Choosing the next one | automatic | `takes_part` | Playing | The player takes part in this event, so it is shown. |  | `cut_IsParticipant` `cut_ExecuteCutscene` | `cut_RunPendingCutscenes.c:26` |
| 3 | Choosing the next one | automatic |  | Choosing the next one | The event concerns somebody else and is deleted unseen. | `pending = pending - 1` | `cut_IsParticipant` `cut_FreeCutscene` `cut_FindLowestIdFlaggedCutscene` | `cut_RunPendingCutscenes.c:32` |
| 4 | Playing | played |  | Choosing the next one | The event is over, its entry is released and the next one follows. | `shown = 1`<br>`pending = pending - 1` | `cut_FreeCutscene` `cut_FindLowestIdFlaggedCutscene` | `cut_RunPendingCutscenes.c:30` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `round-update` | Round change | The round update asks for the waiting cutscenes. |
| `played` | Scene finished | The cutscene that was on screen has ended. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `pending` | input | int | 2 | 0..96 | Number of cutscenes with flag 1 still in the queue. |
| `takes_part` | input | bool | 1 |  | The local player is on the participant list of the next cutscene. |
| `shown` | output | bool | 0 |  | At least one cutscene was played. The round update uses it to know that the world view has to be refreshed. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_RunPendingCutscenes` | C source | RELOC | GOLDTL `0x004e6910` | [`cut_RunPendingCutscenes.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunPendingCutscenes.c) |

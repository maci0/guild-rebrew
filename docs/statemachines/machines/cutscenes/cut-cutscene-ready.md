# Attendance check before a cutscene

Generated from [`data/cutscenes/cut-cutscene-ready.json`](../../data/cutscenes/cut-cutscene-ready.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Cutscene queue scheduler](cut-cutscene-scheduler.md)

The hosting machine checks that all participants of a planned cutscene can attend. Busy participants are struck off or make the event wait, an absent host is replaced, and at the end all machines have to confirm that they are ready.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-cutscene-ready)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 3 (Component) | 7 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Attendance check before a cutscene](../../svg/cutscenes/cut-cutscene-ready.svg)

```mermaid
stateDiagram-v2
    state "Not asked yet" as s0
    state "Looking at the guest list" as s1
    state "Striking off" as s2
    state "Checking the host" as s3
    state "Appointing a new host" as s4
    state "Waiting for confirmation" as s5
    state "Answered" as s6
    [*] --> s0
    s0 --> s1: check
    s1 --> s6: [locked && busy_human]
    s1 --> s2: [locked == 0 && (missing || busy_human)]
    s1 --> s3
    s2 --> s3: reply
    s3 --> s4: [host_present == 0 && substitute]
    s3 --> s5
    s4 --> s6: reply
    s5 --> s6: reply
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not asked yet |  | initial | No check is running for this event. |  |
| Looking at the guest list |  | choice | Every participant is looked up to see whether he exists and is free. |  |
| Striking off |  | normal | The absent or busy participants are removed from the event on all machines. |  |
| Checking the host |  | choice | The event needs a host who takes part himself. |  |
| Appointing a new host |  | normal | Another participant is asked to lead the event. |  |
| Waiting for confirmation |  | normal | All machines are asked to reserve the participants for this event. |  |
| Answered |  | final | The scheduler has its answer. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not asked yet | check |  | Looking at the guest list | The check starts with the guest list. |  | `gm_LookupEntityRecordById` | `cut_CutsceneReady.c:37` |
| 1 | Looking at the guest list | automatic | `locked && busy_human` | Answered | An essential player is still in another scene, so this event has to wait. | `result = 0` |  | `cut_CutsceneReady.c:63` |
| 2 | Looking at the guest list | automatic | `locked == 0 && (missing \|\| busy_human)` | Striking off | The event can do without this person, who is missing or busy elsewhere. |  | `cm_RequestRemoveCutsceneParticipant` | `cut_CutsceneReady.c:44` |
| 3 | Looking at the guest list | automatic |  | Checking the host | Everybody on the list is available. |  |  | `cut_CutsceneReady.c:68` |
| 4 | Striking off | reply |  | Checking the host | The shortened guest list is valid on all machines. |  |  | `cut_CutsceneReady.c:50` |
| 5 | Checking the host | automatic | `host_present == 0 && substitute` | Appointing a new host | The host is not part of the event any more and somebody else can lead it. |  | `cm_RequestSetCutsceneMaster` | `cut_CheckMaster.c:36` |
| 6 | Checking the host | automatic |  | Waiting for confirmation | The host is fine, or nobody better was found, and the final confirmation goes out. |  | `cm_RequestCutsceneReady` | `cut_CutsceneReady.c:74` |
| 7 | Appointing a new host | reply |  | Answered | The new host is known everywhere. The scheduler has to ask again later. | `result = -1` |  | `cut_CheckMaster.c:42` |
| 8 | Waiting for confirmation | reply |  | Answered | The session has replied and the scheduler learns whether the event may start. | `result = status != 2 ? 1 : 0` |  | `cut_CutsceneReady.c:79` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `check` | Start the check | The scheduler asks whether the event can take place. |
| `reply` | Network reply | The command that was sent has been processed by the session. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `locked` | input | bool | 0 |  | Flag 128 of the event: human participants are essential and may not be struck off. |
| `busy_human` | input | bool | 0 |  | A human participant is in another cutscene right now. A computer participant busy elsewhere is neither struck off nor waited for. |
| `missing` | input | bool | 0 |  | A participant no longer exists. |
| `host_present` | input | bool | 1 |  | The host is on the participant list of the event. |
| `substitute` | input | bool | 1 |  | cut_CheckMaster found a new host: the first human participant (state 6 or 7) on the list, or, when there is none, the last listed participant it looked up, even a computer character. Nothing happens when that lookup failed or gives the old host. |
| `status` | input | int | 1 | 1 = accepted, 2 = refused | Reply of the network command that asks all machines to get ready. |
| `result` | output | int | 0 | 0 = not possible now, 1 = go ahead, -1 = new host requested, try again soon | Answer given to the scheduler. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_CutsceneReady` | C source | RELOC | GOLDTL `0x004e64e0` | [`cut_CutsceneReady.c`](../../../../src/Develop/DieGildeAddOn/game/cut_CutsceneReady.c) |
| `cut_CheckMaster` | C source | RELOC | GOLDTL `0x004e63e0` | [`cut_CheckMaster.c`](../../../../src/Develop/DieGildeAddOn/game/cut_CheckMaster.c) |

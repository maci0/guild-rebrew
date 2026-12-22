# Zigeuner event 0xa3: recurring loss of action points

Generated from [`data/actions/he-update-event0a3.json`](../../data/actions/he-update-event0a3.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Run handler of action kind 0xa3. Four calls, three to five hours apart, each take one or two action points from the owner. action_state counts the calls; the record is freed once it exceeds 3 or the owner is gone.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-update-event0a3)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 11 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Zigeuner event 0xa3: recurring loss of action points](../../svg/actions/he-update-event0a3.svg)

```mermaid
stateDiagram-v2
    state "0 Tick 1 pending" as s0
    state "1 Tick 2 pending" as s1
    state "2 Tick 3 pending" as s2
    state "3 Tick 4 pending" as s3
    state "4 Done" as s4
    state "-1 / -2 End requested" as s5
    state "Freed" as s6
    state "any state" as any_state
    [*] --> s0
    s0 --> s6: step [!owner_ok]
    s0 --> s1: step
    s1 --> s6: step [!owner_ok]
    s1 --> s2: step
    s2 --> s6: step [!owner_ok]
    s2 --> s3: step
    s3 --> s6: step [!owner_ok]
    s3 --> s4: step
    s4 --> s6: step
    s5 --> s6: step
    any_state --> s5: cancel
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Tick 1 pending | `0` | initial | A Zigeuner curse or poison on the owner has just started. The first loss of action points is due. |  |
| 1 Tick 2 pending | `1` | normal | One loss of action points has happened, the second is due. |  |
| 2 Tick 3 pending | `2` | normal | Two losses of action points have happened, the third is due. |  |
| 3 Tick 4 pending | `3` | normal | Three losses of action points have happened, the last one is due. |  |
| 4 Done | `4` | normal | All four losses of action points are done. The next call removes the effect. |  |
| -1 / -2 End requested | `-1, -2` | normal | End or cancel was requested. The next handler call cleans up and frees the record. |  |
| Freed |  | final | The owner no longer loses action points from this effect. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Tick 1 pending | step | `!owner_ok` | Freed | The afflicted character no longer exists, so the effect ends. |  | `he_FreeAction` | `he_UpdateEvent0a3.c:26` |
| 1 | 0 Tick 1 pending | step |  | 1 Tick 2 pending | Next call after 3 to 5 hours. If owner field +0x194 (action points) is at least 1 the owner loses some: gm_RandomMod(2) is called twice, one roll + 1 is compared with the points and the other roll + 1 is taken when it is smaller, else all points; so 1 point is lost at 1 point, 1 or 2 otherwise. A player owner gets message 0x1008. | `ticks++` | `gm_LookupEntityRecordById` `gm_AddTime` `gm_RandomMod` `gm_ModifyHealth` `io_FormatTextBuffer` `he_PostEntityMessage` | `he_UpdateEvent0a3.c:29` |
| 2 | 1 Tick 2 pending | step | `!owner_ok` | Freed | The afflicted character no longer exists, so the effect ends. |  | `he_FreeAction` | `he_UpdateEvent0a3.c:26` |
| 3 | 1 Tick 2 pending | step |  | 2 Tick 3 pending | Next call after 3 to 5 hours. If owner field +0x194 (action points) is at least 1 the owner loses some: gm_RandomMod(2) is called twice, one roll + 1 is compared with the points and the other roll + 1 is taken when it is smaller, else all points; so 1 point is lost at 1 point, 1 or 2 otherwise. A player owner gets message 0x1008. | `ticks++` | `gm_LookupEntityRecordById` `gm_AddTime` `gm_RandomMod` `gm_ModifyHealth` `io_FormatTextBuffer` `he_PostEntityMessage` | `he_UpdateEvent0a3.c:29` |
| 4 | 2 Tick 3 pending | step | `!owner_ok` | Freed | The afflicted character no longer exists, so the effect ends. |  | `he_FreeAction` | `he_UpdateEvent0a3.c:26` |
| 5 | 2 Tick 3 pending | step |  | 3 Tick 4 pending | Next call after 3 to 5 hours. If owner field +0x194 (action points) is at least 1 the owner loses some: gm_RandomMod(2) is called twice, one roll + 1 is compared with the points and the other roll + 1 is taken when it is smaller, else all points; so 1 point is lost at 1 point, 1 or 2 otherwise. A player owner gets message 0x1008. | `ticks++` | `gm_LookupEntityRecordById` `gm_AddTime` `gm_RandomMod` `gm_ModifyHealth` `io_FormatTextBuffer` `he_PostEntityMessage` | `he_UpdateEvent0a3.c:29` |
| 6 | 3 Tick 4 pending | step | `!owner_ok` | Freed | The afflicted character no longer exists, so the effect ends. |  | `he_FreeAction` | `he_UpdateEvent0a3.c:26` |
| 7 | 3 Tick 4 pending | step |  | 4 Done | Next call after 3 to 5 hours. If owner field +0x194 (action points) is at least 1 the owner loses some: gm_RandomMod(2) is called twice, one roll + 1 is compared with the points and the other roll + 1 is taken when it is smaller, else all points; so 1 point is lost at 1 point, 1 or 2 otherwise. A player owner gets message 0x1008. When the owner had action points the due time is then reset to now; with none it stays 3 to 5 hours ahead, so the record is freed that much later. | `ticks++` | `gm_LookupEntityRecordById` `gm_AddTime` `gm_RandomMod` `gm_ModifyHealth` `io_FormatTextBuffer` `he_PostEntityMessage` | `he_UpdateEvent0a3.c:29` |
| 8 | 4 Done | step |  | Freed | The effect has run its course and is removed. |  | `he_FreeAction` | `he_UpdateEvent0a3.c:26` |
| 9 | -1 / -2 End requested | step |  | Freed | The cancelled effect is removed. |  | `he_FreeAction` | `he_UpdateEvent0a3.c:26` |
| 10 | any state | cancel |  | -1 / -2 End requested | Another part of the game cancels the action (the record owner no longer exists, the building is gone or the player aborted). The handler sees -1 or -2 on its next call. |  |  | `he_UpdateEvent0a3.c:24` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | handler call | One call of the run handler, made when the due time at +0x52 is reached. |
| `cancel` | cancel (-1 / -2) | action_state is set to -1 or -2 from outside (cm_ExSetHE or a cancel request). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owner_ok` | input | bool | 1 |  | gm_LookupEntityRecordById finds the owner (+0x0c). |
| `ticks` | output | int | 0 |  | Number of damage ticks run. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_UpdateEvent0a3` | C source | RELOC | GOLDTL `0x0057d9e0` | [`he_UpdateEvent0a3.c`](../../../../src/Develop/DieGildeAddOn/game/he_UpdateEvent0a3.c) |

## Notes

- The source file carries ADDRESS annotations for GOLDDETL and GOLD only; functions.tsv lists GOLDTL 0x0057d9e0 as RELOC.
- Start handler he_InitEvent0a3 (he_RegisterZigeunerHandlers.c:25) belongs to another part.
- In-game this is the Voodoo Doll (object 0x29c, Text_E_Objekte.res 0xee0). offer_tables.c:71 binds the object to gm_ObjSendTargetMsg0xa3 (RELOC, GOLDTL 0x005df6b0), which requests the kind 0xa3 action for the chosen victim. Its description 0x1084 says the doll "remains effective for 1 year. In this period of time, the victim will suffer severe pain up to four times, each time losing 1 to 2 AP", and message 0x1008 reads "You are writhing in pain! All of a sudden, you feel pricks all over your body, as if by huge needles. When the pain finally fades away, you have lost <n> AP...". It is not a Zigeuner curse; only its handlers are registered in he_RegisterZigeunerHandlers.c:25.

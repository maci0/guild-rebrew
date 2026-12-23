# Arbeiter ausweisen (expel a worker) privilege dialog

Generated from [`data/ui/ui-d2-expel-worker-dialog.json`](../../data/ui/ui-d2-expel-worker-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Privilege action that expels one worker of a chosen workshop from town for 5 action points. The AI path acts on the entity named in the request. The player path picks a building on the city map, confirms, and a random worker of that building is removed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-expel-worker-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 12 | 16 |  |

Reviewed: a second reader compared every transition with the code.

![Arbeiter ausweisen (expel a worker) privilege dialog](../../svg/ui/ui-d2-expel-worker-dialog.svg)

```mermaid
stateDiagram-v2
    state "Entry checks" as s0
    state "Returned 0x20∶ AI lacks action points" as s1
    state "Returned 0x60∶ bad request" as s2
    state "Returned 0x10∶ AI expelled the worker" as s3
    state "Message 0x1ce0∶ privilege already used" as s4
    state "Returned 0x81" as s5
    state "In d2_RunCityScrollMapDialog" as s6
    state "Returned 0∶ nothing picked" as s7
    state "Form privillegien arbeiter_ausweisen open" as s8
    state "Waiting for command status" as s9
    state "Message 0x1dde" as s10
    state "Form destroyed" as s11
    [*] --> s0
    s0 --> s1: call [!human && points ＜ 5]
    s0 --> s2: call [!human && ((kind == 3 && used) ? 1 ∶ (kind != 3…]
    s0 --> s3: call [!human]
    s0 --> s2: call [kind != 3 && (kind != 4 || !haveOther)]
    s0 --> s4: call [used]
    s4 --> s5: ok
    s0 --> s6: call
    s6 --> s7: map-done [!picked]
    s6 --> s8: map-done [picked]
    s8 --> s9: pick-yes [blockerOk]
    s9 --> s9: step [!acked]
    s9 --> s10: step [acked]
    s10 --> s11: ok [workerFound]
    s10 --> s11: ok
    s8 --> s11: pick-no
    s8 --> s11: rmb
    s1 --> [*]
    s2 --> [*]
    s3 --> [*]
    s5 --> [*]
    s7 --> [*]
    s11 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Entry checks |  | initial | An office holder uses the privilege to expel a worker; the game sorts out who acts and whether the privilege is still available. |  |
| Returned 0x20: AI lacks action points |  | final | A computer controlled character tried this privilege without enough action points. Code 0x20 tells the privilege system the action failed for that reason. |  |
| Returned 0x60: bad request |  | final | The request does not describe a usable office action. Code 0x60 tells the privilege system the call was invalid. |  |
| Returned 0x10: AI expelled the worker |  | final | A computer controlled office holder expelled the worker named in its request. Code 0x10 reports the action as done. |  |
| Message 0x1ce0: privilege already used |  | normal | The player is told that this privilege was already used in the current term of office. |  |
| Returned 0x81 |  | final | The call ends with code 0x81, which the privilege system treats as handled by the player. |  |
| In d2_RunCityScrollMapDialog |  | normal | Picker kind 6, size 0x410, title text 0x9b (GOLDDETL: 0x1ddc). |  |
| Returned 0: nothing picked |  | final | The player closed the town map without choosing a workshop, so nothing happens. |  |
| Form privillegien arbeiter_ausweisen open |  | normal | Text 0x1ddd with cost 5. Loop flags 0x657c7. |  |
| Waiting for command status |  | normal | The request went to the server and the game blocks here until the server reports a status for it. |  |
| Message 0x1dde |  | normal | The player is told that the expulsion order was issued. |  |
| Form destroyed |  | final | The dialog for expelling a worker is gone and the player is back in the game. main_RunFrameLoop returned 0 after d2_DialogCloseRequested was set; d2_DestroyForm ran. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Entry checks | call | `!human && points < 5` | Returned 0x20: AI lacks action points | A computer controlled office holder lacks the action points this privilege costs, so nothing happens. | `result = 0x20` |  | `d2_ShowExpelWorkerDialog.c:80` |
| 1 | Entry checks | call | `!human && ((kind == 3 && used) ? 1 : (kind != 3 && (kind != 4 \|\| !haveOther \|\| used))) \|\| (!human && !aiTargetsOk)` | Returned 0x60: bad request | With kind 3 and the bit already set the code falls through to the kind 4 test, which fails. | `result = 0x60` |  | `d2_ShowExpelWorkerDialog.c:83` |
| 2 | Entry checks | call | `!human` | Returned 0x10: AI expelled the worker | A building owner of type 6 or 7 gets message 0x1ddf. | `result = 0x10`<br>`expelled = 1` | `cm_RequestModifyHealth` `cm_RequestChangeBits` `he_PostEntityMessage` `gm_TransferEntityBuildings` `cm_RequestKillSpieler` | `d2_ShowExpelWorkerDialog.c:106` |
| 3 | Entry checks | call | `kind != 3 && (kind != 4 \|\| !haveOther)` | Returned 0x60: bad request | The privilege request names neither the actor's own office nor a valid other office holder, so it is refused. | `result = 0x60` |  | `d2_ShowExpelWorkerDialog.c:129` |
| 4 | Entry checks | call | `used` | Message 0x1ce0: privilege already used | The office holder already used this privilege (bit 0x80), so the player only gets a notice. |  | `d2_ShowModalMessageBox` | `d2_ShowExpelWorkerDialog.c:134` |
| 5 | Message 0x1ce0: privilege already used | ok |  | Returned 0x81 | The notice is closed and the privilege call ends. | `result = 0x81` |  | `d2_ShowExpelWorkerDialog.c:137` |
| 6 | Entry checks | call |  | In d2_RunCityScrollMapDialog | The player may use the privilege and is first asked to pick the workshop on the town map. |  | `d2_RunCityScrollMapDialog` | `d2_ShowExpelWorkerDialog.c:150` |
| 7 | In d2_RunCityScrollMapDialog | map-done | `!picked` | Returned 0: nothing picked | The player left the map without a valid building. | `result = 0` |  | `d2_ShowExpelWorkerDialog.c:151` |
| 8 | In d2_RunCityScrollMapDialog | map-done | `picked` | Form privillegien arbeiter_ausweisen open | A workshop was picked; the confirmation scroll names its owner and the cost of 5 action points. |  | `d2_LoadForm` | `d2_ShowExpelWorkerDialog.c:159` |
| 9 | Form privillegien arbeiter_ausweisen open | pick-yes | `blockerOk` | Waiting for command status | The player confirms. Five action points are charged and the privilege is marked as used. |  | `d2_CheckActionBlocker` `cm_RequestModifyHealth` `cm_RequestChangeBits` | `d2_ShowExpelWorkerDialog.c:170` |
| 10 | Waiting for command status | step | `!acked` | Waiting for command status | The server has not confirmed the command yet, so the dialog keeps waiting. |  | `cm_StepCommandQueue` | `d2_ShowExpelWorkerDialog.c:173` |
| 11 | Waiting for command status | step | `acked` | Message 0x1dde | The server accepted the order and the player gets the confirmation text. |  | `d2_ShowModalMessageBox` | `d2_ShowExpelWorkerDialog.c:176` |
| 12 | Message 0x1dde | ok | `workerFound` | Form destroyed | A random worker of the chosen workshop is removed from town and the workshop owner, if a player family, receives a letter about it. | `expelled = 1`<br>`result = 0x81` | `gm_RandomMod` `he_PostEntityMessage` `gm_TransferEntityBuildings` `cm_RequestKillSpieler` `d2_DestroyForm` | `d2_ShowExpelWorkerDialog.c:203` |
| 13 | Message 0x1dde | ok |  | Form destroyed | No worker found: the action points and the privilege are spent anyway. | `result = 0x81` | `gm_RandomMod` `d2_DestroyForm` | `d2_ShowExpelWorkerDialog.c:206` |
| 14 | Form privillegien arbeiter_ausweisen open | pick-no |  | Form destroyed | The player declines. The dialog closes without doing anything. |  | `d2_DestroyForm` | `d2_ShowExpelWorkerDialog.c:210` |
| 15 | Form privillegien arbeiter_ausweisen open | rmb |  | Form destroyed | The player right clicks to back out. The dialog closes and nothing is sent or changed. |  | `d2_DestroyForm` | `d2_ShowExpelWorkerDialog.c:214` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | The function is called. |
| `map-done` | City map picker returns | The town map picker closes. |
| `pick-yes` | First list entry clicked | The player clicks the first answer in the text list, the one that agrees. |
| `pick-no` | Second list entry clicked | The player clicks the second answer in the text list, the one that declines. |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `ok` | Message box dismissed | The player acknowledges the message box. |
| `step` | cm_StepCommandQueue pass | One pass of the client command queue while the dialog waits for the server. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `human` | input | bool | 1 |  | Actor type byte +2 equals 6. |
| `points` | input | int | 5 | 0..30 | Actor action points. |
| `kind` | input | int | 3 | 0..5 | request[0]: 3 own office, 4 office of request[0x87]. |
| `haveOther` | input | bool | 1 |  | request[0x87] is not null. |
| `used` | input | bool | 0 |  | Office holder field +0x1c8 already has bit 0x80. |
| `aiTargetsOk` | input | bool | 1 |  | AI path: the worker entity and the building of the request both exist. |
| `picked` | input | bool | 1 |  | d2_RunCityScrollMapDialog returned a building with a valid owner slot. |
| `blockerOk` | input | bool | 1 |  | d2_CheckActionBlocker(actor, 5) != 0. |
| `acked` | input | bool | 1 |  | cm_GetCommandStatus(handle) != 0. |
| `workerFound` | input | bool | 1 |  | A type 0 entity whose pointer +0x16c is the picked building was found, scanning 0x300 slots from a random start. |
| `expelled` | output | bool | 0 |  | cm_RequestKillSpieler was sent for a worker. |
| `result` | output | int | 0 |  | Value returned to the caller. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowExpelWorkerDialog` | C source | RELOC | GOLDTL `0x005d81f0` | [`d2_ShowExpelWorkerDialog.c`](../../../../src/Develop/Units/d2.v1/d2_ShowExpelWorkerDialog.c) |

## Notes

- The expelled worker's buildings go to the city entity (gm_TransferEntityBuildings) before the kill request.

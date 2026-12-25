# Geliebte (lover) relationship, kind 0x6f (HE_GELIEBTE)

Generated from [`data/actions/action-0x6f-geliebte.json`](../../data/actions/action-0x6f-geliebte.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs kind 0x6f, HE_GELIEBTE (lover). One record exists per relationship between the owner (+0xac) and the lover (+0xb0, marked with bit 0x800000 at +0x1c8). Every 24 hours the affair costs the owner f_b8 (2) action points and the day is counted. The detail dialog can end the affair (state 1) or use the lover for an action (state 3). The relationship ends when either party is gone.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x6f-geliebte)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 8 | 31 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Geliebte (lover) relationship, kind 0x6f (HE_GELIEBTE)](../../svg/actions/action-0x6f-geliebte.svg)

```mermaid
stateDiagram-v2
    state "Being created" as s0
    state "2 Starting" as s1
    state "0 Ongoing" as s2
    state "1 Dismissed" as s3
    state "3 Lover used today" as s4
    state "-1 Finished or cancelled" as s5
    state "-2 Owner invalid" as s6
    state "Freed" as s7
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: create [replica]
    s0 --> s5: create [!lover_found || lover_taken]
    s0 --> s1: create
    s5 --> s7: tick
    s6 --> s7: tick [replica]
    s6 --> s7: tick
    s2 --> s2: tick [replica]
    s3 --> s3: tick [replica]
    s1 --> s1: tick [replica]
    s4 --> s4: tick [replica]
    s2 --> s5: tick [!lover_found]
    s3 --> s5: tick [!lover_found]
    s1 --> s5: tick [!lover_found]
    s4 --> s5: tick [!lover_found]
    s1 --> s1: tick [start_cmd == 0]
    s1 --> s2: tick [start_cmd == 1]
    s1 --> s5: tick
    s2 --> s5: tick [!owner_alive]
    s3 --> s5: tick [!owner_alive]
    s4 --> s5: tick [!owner_alive]
    s3 --> s5: tick
    s4 --> s2: tick
    s2 --> s2: tick
    s2 --> s3: dismiss
    s2 --> s4: use-lover
    s4 --> s3: dismiss
    s1 --> s3: dismiss
    s1 --> s4: use-lover
    any_state --> s5: clear-entity [creator]
    any_state --> any_state: clear-entity
    any_state --> s6: cancel
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Being created |  | initial | The request for this action was accepted and its create handler is about to run once. |  |
| 2 Starting | `2` | normal | Lover marked, favor +50, waiting for the cm_SendSetHE(2) command to complete. |  |
| 0 Ongoing | `0` | normal | The two are a couple and the affair costs action points every day. due_time is the next daily charge. |  |
| 1 Dismissed | `1` | normal | The player has ended the affair in the lover dialog and the lover is about to be let go. The dialog sets this state with due_time = now. |  |
| 3 Lover used today | `3` | normal | The lover has been sent to work on someone's opinion and cannot be sent again today. Set by the dialog; f_bc holds the day. |  |
| -1 Finished or cancelled | `-1` | normal | The affair is over. Set through cm_SendSetHE(-1). The next dispatch frees the record. |  |
| -2 Owner invalid | `-2` | normal | The owner is gone or dead. The next dispatch releases the lover and lowers the lover's favor. Set by he_CancelInvalidBuildingAction. |  |
| Freed |  | final | Nothing of the affair is left except the changed favor. he_FreeAction cleared the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Being created | create | `replica` | Being created | Replica: the create handler does nothing. The state arrives with cm_ExSetHE. |  |  | `he_StartAllocGeliebte:9` |
| 1 | Being created | create | `!lover_found \|\| lover_taken` | -1 Finished or cancelled | The chosen person is gone or is already somebody's lover, so no relationship starts. |  | `cm_SendSetHE` | `he_StartAllocGeliebte:17` |
| 2 | Being created | create |  | 2 Starting | The affair begins: the chosen person is now taken as a lover and likes the owner 50 points more. Sets bit 0x800000 on the lover, favor +0x32, days f_b4 = 0, daily upkeep f_b8 = 2, day of last use f_bc = -1. |  | `cm_RequestChangeBits` `cm_RequestCopyEntityData` `cm_SendSetHE` | `he_StartAllocGeliebte:31` |
| 3 | -1 Finished or cancelled | tick |  | Freed | The action is over. Its record is released and the slot can be reused. |  | `he_FreeAction` | `he_RunAction0x6f:11` |
| 4 | -2 Owner invalid | tick | `replica` | Freed | The action is over. Its record is released and the slot can be reused. |  | `he_FreeAction` | `he_RunAction0x6f:16` |
| 5 | -2 Owner invalid | tick |  | Freed | Owner invalid: clear the lover bit and, if the owner record still exists, apply the favor penalty. | `favor_penalty = (-8 - days) * 5` | `cm_RequestChangeBits` `cm_RequestCopyEntityData` `he_FreeAction` | `he_RunAction0x6f:30` |
| 6 | 0 Ongoing | tick | `replica` | 0 Ongoing | This peer only mirrors the action. It waits for the driving peer to announce the next state. |  |  | `he_RunAction0x6f:34` |
| 7 | 1 Dismissed | tick | `replica` | 1 Dismissed | This peer only mirrors the action. It waits for the driving peer to announce the next state. |  |  | `he_RunAction0x6f:34` |
| 8 | 2 Starting | tick | `replica` | 2 Starting | This peer only mirrors the action. It waits for the driving peer to announce the next state. |  |  | `he_RunAction0x6f:34` |
| 9 | 3 Lover used today | tick | `replica` | 3 Lover used today | This peer only mirrors the action. It waits for the driving peer to announce the next state. |  |  | `he_RunAction0x6f:34` |
| 10 | 0 Ongoing | tick | `!lover_found` | -1 Finished or cancelled | The lover no longer exists (died or left the game). The relationship ends. |  | `gm_AddTime` `cm_SendSetHE` | `he_RunAction0x6f:38` |
| 11 | 1 Dismissed | tick | `!lover_found` | -1 Finished or cancelled | The lover no longer exists (died or left the game). The relationship ends. |  | `gm_AddTime` `cm_SendSetHE` | `he_RunAction0x6f:38` |
| 12 | 2 Starting | tick | `!lover_found` | -1 Finished or cancelled | The lover no longer exists (died or left the game). The relationship ends. |  | `gm_AddTime` `cm_SendSetHE` | `he_RunAction0x6f:38` |
| 13 | 3 Lover used today | tick | `!lover_found` | -1 Finished or cancelled | The lover no longer exists (died or left the game). The relationship ends. |  | `gm_AddTime` `cm_SendSetHE` | `he_RunAction0x6f:38` |
| 14 | 2 Starting | tick | `start_cmd == 0` | 2 Starting | The network command that announced the new relationship has not completed yet. |  |  | `he_RunAction0x6f:44` |
| 15 | 2 Starting | tick | `start_cmd == 1` | 0 Ongoing | All peers know about the relationship. From now on it costs action points every day. |  | `gm_AddTime` `cm_SendSetHE` | `he_RunAction0x6f:48` |
| 16 | 2 Starting | tick |  | -1 Finished or cancelled | The other peers could not be told about the affair, so it ends before it starts. The cm_SendSetHE(2) command failed (status 2); cm_SendSetHE(-1) follows, due in 2 minutes. |  | `gm_AddTime` `cm_SendSetHE` | `he_RunAction0x6f:53` |
| 17 | 0 Ongoing | tick | `!owner_alive` | -1 Finished or cancelled | Owner gone or dead: clear the lover bit and end. |  | `cm_RequestChangeBits` `gm_AddTime` `cm_SendSetHE` | `he_RunAction0x6f:89` |
| 18 | 1 Dismissed | tick | `!owner_alive` | -1 Finished or cancelled | The owner of the relationship died or is gone. The lover is released from the relationship. |  | `cm_RequestChangeBits` `gm_AddTime` `cm_SendSetHE` | `he_RunAction0x6f:89` |
| 19 | 3 Lover used today | tick | `!owner_alive` | -1 Finished or cancelled | The owner of the relationship died or is gone. The lover is released from the relationship. |  | `cm_RequestChangeBits` `gm_AddTime` `cm_SendSetHE` | `he_RunAction0x6f:89` |
| 20 | 1 Dismissed | tick |  | -1 Finished or cancelled | Dismissed: clear the lover bit, apply the favor penalty, end 2 minutes later. | `favor_penalty = (-2 - days) * 5` | `cm_RequestChangeBits` `cm_RequestCopyEntityData` `gm_AddTime` `cm_SendSetHE` | `he_RunAction0x6f:67` |
| 21 | 3 Lover used today | tick |  | 0 Ongoing | Back to ongoing with due_time = now, so the daily branch runs on the next dispatch. |  | `cm_SendSetHE` | `he_RunAction0x6f:72` |
| 22 | 0 Ongoing | tick |  | 0 Ongoing | Text 0xb4 or 0xb5 by the lover's gender, he_RegisterApEvent books a loss of f_b8 action points, next due in 24 hours. | `days++`<br>`upkeep_days++` | `io_FormatTextBuffer` `he_RegisterApEvent` `gm_AddTime` `cm_SendSetHE` | `he_RunAction0x6f:84` |
| 23 | 0 Ongoing | dismiss |  | 1 Dismissed | The player confirmed in the lover dialog that the affair is over. |  | `cm_SendSetHE` | `d2_RunGeliebteDetailDialog:66` |
| 24 | 0 Ongoing | use-lover |  | 3 Lover used today | The player sent the lover to work on another person's opinion. It costs the player 2 action points and can be done once per day. |  | `cm_SendSetHE` `gm_ModifyHealth` `cm_RequestCopyEntityData` | `d2_RunGeliebteDetailDialog:91` |
| 25 | 3 Lover used today | dismiss |  | 1 Dismissed | The dismiss button does not depend on the state, so the player can also end the affair on the day the lover was used. State 1 replaces state 3. |  | `cm_SendSetHE` | `d2_RunGeliebteDetailDialog:66` |
| 26 | 2 Starting | dismiss |  | 1 Dismissed | The player ends the affair before its start command has completed. State 1 replaces state 2, so the next dispatch handles the dismissal without waiting for that command. |  | `cm_SendSetHE` | `d2_RunGeliebteDetailDialog:66` |
| 27 | 2 Starting | use-lover |  | 3 Lover used today | The lover can be used at once because f_bc starts at -1. State 3 replaces state 2, so the next dispatch sets state 0 without waiting for the start command. |  | `cm_SendSetHE` `gm_ModifyHealth` `cm_RequestCopyEntityData` | `d2_RunGeliebteDetailDialog:91` |
| 28 | any state | clear-entity | `creator` | -1 Finished or cancelled | The owner or the lover dies or his estate passes to an heir, so the affair ends at once: due_time = now and cm_SendSetHE(-1). The lover bit 0x800000 is not cleared and no favor penalty is applied on this path, because state -1 only frees the record. |  | `he_AbortActionIfFlag2` `cm_SendSetHE` | `he_ClearEntityActions:20` |
| 29 | any state | clear-entity |  | same state | Same clearing on a peer that did not create the affair: only due_time is set to now; the end arrives from the creating peer through cm_ExSetHE. |  | `he_AbortActionIfFlag2` | `he_AbortActionIfFlag2:3` |
| 30 | any state | cancel |  | -2 Owner invalid | The owner of the affair is gone or dead. Kind 0x6f is in the list of kinds that are also cancelled when the owner's health is <= 0. |  |  | `he_CancelInvalidBuildingAction:41` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_StartAllocGeliebte | Create handler, run once by he_CreateEventFromRequest. |
| `tick` | he_RunDueActions dispatch | One call of the dispatch handler, made when gm_GameTime has passed due_time (+0x52). |
| `dismiss` | Dialog: end the affair | d2_RunGeliebteDetailDialog button A after the confirmation box: cm_SendSetHE(1). |
| `use-lover` | Dialog: send the lover against a target | d2_RunGeliebteDetailDialog button B with a picked target: cm_SendSetHE(3). Enabled once per day (f_bc < current day). |
| `cancel` | he_CancelInvalidBuildingAction | The owner entity slot no longer matches or is dead: the framework writes action_state = -2 and due_time = now before the next dispatch. |
| `clear-entity` | he_ClearEntityActions(owner or lover) | The owner or the lover is removed from play: gm_KillSpieler (through gm_CleanupPlayerActions) or gm_TransferDynastyEstate clears the actions of that character. Only records with flags & 1 or flags & 2 are touched. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `replica` | input | bool | 0 |  | flags & 4 (+0x78): this peer holds a replica and does not drive the action. |
| `lover_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xb0) != 0. |
| `lover_taken` | input | bool | 0 |  | The lover already has bit 0x800000 at +0x1c8 when the action is created. |
| `owner_alive` | input | bool | 1 |  | Owner record (+0xac) found and its health byte is nonzero. |
| `start_cmd` | input | int | 0 | 0 = pending, 1 = done, 2 = failed | cm_GetCommandStatus(pending_command_id) of the cm_SendSetHE(2) sent at creation: 0 pending, 1 done, 2 failed. |
| `days` | internal | int | 0 | 0.. | f_b4 (+0xb4): days the relationship has lasted. |
| `upkeep_days` | output | int | 0 |  | Number of days on which the affair has cost action points (f_b8 per day, set to 2 at creation). |
| `favor_penalty` | output | int | 0 |  | Favor change applied to the lover toward the owner by cm_RequestCopyEntityData when the affair ends. |
| `creator` | input | bool | 1 |  | flags & 2 (+0x78): this peer created the action. Set only on the peer that issued the create request. Requesters put bit 2 in the request (for example amt_SendAction0x45:13); cm_ExCreateEvent:19-22 replaces it by bit 4 (replica) on a networked client that runs the create command without a status cell, and cm_ExecCommand passes a status cell only for commands this client queued itself (cm_ExecCommand:77-82). Without a network socket (cm_ExCreateEvent:10) the bit stays as requested. he_AbortActionIfFlag2 sends the end of the affair only when it is set. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAction0x6f` | C source | RELOC | GOLDTL `0x00556b40` | [`he_RunAction0x6f.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAction0x6f.c) |
| `he_StartAllocGeliebte` | C source | RELOC | GOLDTL `0x00556a20` | [`he_StartAllocGeliebte.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAllocGeliebte.c) |
| `d2_RunGeliebteDetailDialog` | C source | RELOC | GOLDTL `0x0059fa80` | [`d2_RunGeliebteDetailDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunGeliebteDetailDialog.c) |
| `he_ClearEntityActions` | C source | RELOC | GOLDTL `0x0055bc40` | [`he_ClearEntityActions.c`](../../../../src/Develop/DieGildeAddOn/game/he_ClearEntityActions.c) |
| `he_AbortActionIfFlag2` | C source | RELOC | GOLDTL `0x005492e0` | [`he_AbortActionIfFlag2.c`](../../../../src/Develop/DieGildeAddOn/game/he_AbortActionIfFlag2.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Sub-machines

- [Geliebte: create decision (kind 0x6f)](he-start-alloc-geliebte.md): Create handler of the Geliebte (lover) action. It rejects a missing or already taken target, otherwise marks the target and requests state 2. Kind 0x6f is HE_GELIEBTE (lover) in he_ActionNames. Create step of the parent machine action-0x6f-geliebte.

## Notes

- State 3 falls through the generic branch at he_RunAction0x6f:70 only; while the record is in state 3 the same dispatch that resets it to 0 does not charge upkeep. Because he_RunAction0x6f:71 sets due_time to now, the upkeep branch then runs on the next tick, so using the lover brings the next daily charge forward.
- The dialog code after cm_SendSetHE(3) (d2_RunGeliebteDetailDialog:92 onward) was read only as far as the favor transfer call; its exact effect on the target is not modelled.
- he_ClearEntityActions (RELOC in all three clients) walks kind 0x6f records and ends those whose owner (+0xac) or lover (+0xb0) is the character being cleared, through he_AbortActionIfFlag2. It is called by gm_CleanupPlayerActions (from gm_KillSpieler, gm_KillSpieler:23) and twice by gm_TransferDynastyEstate (gm_TransferDynastyEstate:51-52).

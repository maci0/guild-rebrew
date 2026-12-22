# Entfuehrung hostage (held kidnap victim) action, kind 0x3d

Generated from [`data/actions/action-entfuehrung-hostage.json`](../../data/actions/action-entfuehrung-hostage.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Lives as long as a kidnap victim (+0xac) is held in the hideout building (+0xb0). While the victim's hostage counter (entity byte +0x1b1) is above 0 each call takes 2 action points from the hideout owner (he_RegisterApEvent), posts text 0x19c2 and, when the building owner has flag bit 0 at +0x1b4, queues a Loesegeld (ransom) action 0x3e sized from the victim's wealth. When the counter is 0 the victim is told (0x19da), sent home and the building's hostage field +0x65 is cleared. Kind 0x3d is HE_SPIELER_ENTFUEHRT (player character kidnapped) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-entfuehrung-hostage)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 8 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Entfuehrung hostage (held kidnap victim) action, kind 0x3d](../../svg/actions/action-entfuehrung-hostage.svg)

```mermaid
stateDiagram-v2
    state "0 Holding" as s0
    state "-1 / -2 Cancelled" as s1
    state "Freed" as s2
    [*] --> s0
    s0 --> s1: tick [!lookups_ok]
    s0 --> s2: tick [lookups_ok && held_level == 0 && flag2]
    s0 --> s2: tick [lookups_ok && held_level == 0 && !flag2]
    s0 --> s0: tick [lookups_ok && held_level ＞ 0 && !flag2]
    s0 --> s0: tick [lookups_ok && held_level ＞ 0 && flag2 && !owner…]
    s0 --> s0: tick [lookups_ok && held_level ＞ 0 && flag2 && owner_…]
    s1 --> s2: tick
    s0 --> s1: cancel
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Holding | `0` | initial | Victim is held. Values above 0 and below -2 make the handler return without doing anything. |  |
| -1 / -2 Cancelled | `-1` | normal | -1 is written here when a lookup fails; -1 or -2 can also come from outside. The next call clears victim byte +0x1b1 (when the victim still exists) and frees the record. |  |
| Freed |  | final | The victim is no longer held through this action. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Holding | tick | `!lookups_ok` | -1 / -2 Cancelled | The victim or the hideout no longer exists, so nobody is held any more. Writes -1 to +0x70. |  | `gm_LookupEntityRecordById` `gm_StartFilteredEntitySearch` | `0x005699f5` |
| 1 | 0 Holding | tick | `lookups_ok && held_level == 0 && flag2` | Freed | The counter reached 0 and the victim is set free. Posts text 0x19da with kind 0x5fb to the victim, starts movement home with tag at 0x6a69c8 when the victim has a character object (+0x184) and he_GetEntityHomeTarget succeeds, sends -1 for building +0x65 and frees the record. | `released = 1` | `io_FormatTextBuffer` `he_PostEntityMessage` `he_GetEntityHomeTarget` `ch_StartMovement` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `he_FreeAction` | `0x00569805` |
| 2 | 0 Holding | tick | `lookups_ok && held_level == 0 && !flag2` | Freed | Jumps straight to he_FreeAction at 0x569a1f. |  | `he_FreeAction` | `0x005697ff` |
| 3 | 0 Holding | tick | `lookups_ok && held_level > 0 && !flag2` | 0 Holding | The victim stays locked up, but this peer does not handle the hostage. Without flags & 2 the handler returns without action. |  | `gm_FindBuildingOwner` | `0x005698c6` |
| 4 | 0 Holding | tick | `lookups_ok && held_level > 0 && flag2 && !owner_flag` | 0 Holding | The victim stays locked up, guarding costs the hideout owner 2 action points and the victim gets a message, but no ransom is demanded. he_RegisterApEvent(hideout owner index, [0x14b5280], -2, 0), where -2 is the change of action points, text 0x19c2 with kind 0x5f0 to the victim, then return. |  | `he_RegisterApEvent` `io_FormatTextBuffer` `he_PostEntityMessage` | `0x0056991e` |
| 5 | 0 Holding | tick | `lookups_ok && held_level > 0 && flag2 && owner_flag` | 0 Holding | The same 2 action points and message, then queues action kind 0x3e with amount = min([0x665ecc], gm_CalcPersonWealth(victim)) * share. | `ransom_demands++` | `he_RegisterApEvent` `he_PostEntityMessage` `gm_CalcPersonWealth` `cm_SendCopyEntityData` | `0x00569931` |
| 6 | -1 / -2 Cancelled | tick |  | Freed | The hostage case is dropped and the victim no longer counts as held. Clears victim byte +0x1b1 when the victim exists, then he_FreeAction. |  | `gm_LookupEntityRecordById` `he_FreeAction` | `0x00569a05` |
| 7 | 0 Holding | cancel |  | -1 / -2 Cancelled | Other code ends the captivity by writing -1 or -2. The next call releases the victim. |  |  | `0x0056977f` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunEntfuehrungHostage(action) | One call from he_RunQueuedActions through the handler table. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `lookups_ok` | input | bool | 1 |  | Victim entity (+0xac) and hideout building (+0xb0) were both found. |
| `held_level` | input | int | 1 | 0..4 | Victim byte +0x1b1. 0 means released. Selects the ransom share: 1 = 0.02, 2 = 0.04, 3 = 0.06, 4 or more = 0.1. |
| `flag2` | input | bool | 1 |  | Bit 2 (mask 2) of flags (+0x78). |
| `owner_flag` | input | bool | 1 |  | gm_FindBuildingOwner(building) is not 0 and bit 0 of its byte +0x1b4 is set (see character-script-flag). |
| `ransom_demands` | output | int | 0 |  | Number of kind 0x3e actions queued through cm_SendCopyEntityData. |
| `released` | output | bool | 0 |  | The release branch ran: message 0x19da, walk home, building +0x65 = -1. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunEntfuehrungHostage` | native disassembly | NEAR_MATCHING | GOLDTL `0x00569760` | [`he_RunEntfuehrungHostage.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunEntfuehrungHostage.c) |
| `he_InitAction0x3d` | C source | RELOC | GOLDTL `0x00569700` | [`he_InitAction0x3d.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitAction0x3d.c) |

## Notes

- Status is NEAR_MATCHING in GOLD (0x00561480), GOLDTL (0x00569760) and GOLDDETL (0x0054f7a0), all 723 bytes. The machine was read from the GOLDTL disassembly; the C body agrees with it.
- The handler does not change +0x52 in state 0. he_InitAction0x3d copies gm_GameTime to +0x52 and +0xb4 (he_InitAction0x3d.c:10), so how often the holding branch repeats depends on the scheduler and on who changes victim byte +0x1b1; both are outside this function.
- The writers of victim byte +0x1b1 (hostage counter) are not in this file. Kind 0x3e is handled by gm_HandleLoesegeld.
- If held_level were above 4 the share is 0.1 (unsigned compare jb at 0x569939). If it matched none of the cases the share local would be uninitialised; that cannot happen for a nonzero byte.
- Before the counter is tested, every state 0 call with both lookups ok writes the victim id into the local building field +0x65 when it holds -1 (0x005697e2, he_RunEntfuehrungHostage.c:59). This local write happens on the holding paths and on peers without flags & 2 as well.

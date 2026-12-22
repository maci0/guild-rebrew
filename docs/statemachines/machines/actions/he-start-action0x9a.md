# Action 0x9a: create decision

Generated from [`data/actions/he-start-action0x9a.json`](../../data/actions/he-start-action0x9a.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Create handler of action kind 0x9a. When he_HasNoActiveAction0x9a allows it the record is first requested into state 0 one day ahead; a cancel request is sent in every case.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-start-action0x9a)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 3 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Action 0x9a: create decision](../../svg/actions/he-start-action0x9a.svg)

```mermaid
stateDiagram-v2
    state "Record filled, action_state 0" as s0
    state "0 requested, due in 24 hours" as s1
    state "-1 Cancel requested" as s2
    [*] --> s0
    s0 --> s1: create [no_active_0x9a]
    s0 --> s2: create
    s1 --> s2
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record filled, action_state 0 |  | initial | The game has just accepted the request and reserved an action slot; nothing specific to this action has happened yet. he_CreateEventFromRequest has copied the request into a free slot, set action_state 0 and pending_command_id -1. |  |
| 0 requested, due in 24 hours | `0` | choice | The search did not reach any kind 0x9a record for the pair (not even this one), so this one is scheduled to live for a day. |  |
| -1 Cancel requested | `-1` | final | The handler always ends by asking for the action to be cancelled; the action has no behavior of its own beyond existing. pending_command_id and the return value are the id of the cancel command. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record filled, action_state 0 | create | `no_active_0x9a` | 0 requested, due in 24 hours | The search found no kind 0x9a record for this actor and target, so the record is first kept alive for one day. This happens only in the rare case described for no_active_0x9a. | `state0_sent = 1`<br>`requested_state = 0` | `gm_LookupEntityRecordById` `he_HasNoActiveAction0x9a` `gm_AddTime` `cm_SendSetHE` | `he_StartAction0x9a.c:16` |
| 1 | Record filled, action_state 0 | create |  | -1 Cancel requested | The search found a kind 0x9a record for the pair, normally the new record itself, so the record is cancelled with due time now and freed on its next dispatch. This is the usual outcome. | `requested_state = -1` | `gm_LookupEntityRecordById` `he_HasNoActiveAction0x9a` `cm_SendSetHE` | `he_StartAction0x9a.c:23` |
| 2 | 0 requested, due in 24 hours | automatic |  | -1 Cancel requested | The cancel request is also sent after the one day request; the record seems to serve only as a cooldown marker. | `requested_state = -1` | `cm_SendSetHE` | `he_StartAction0x9a.c:23` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | create handler call | he_CreateEventFromRequest calls the kind's create handler once, right after it fills the new record (he_CreateEventFromRequest.c:114). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `no_active_0x9a` | input | bool | 0 |  | he_HasNoActiveAction0x9a(f_ac, record of f_b0) != 0. The search walks all kind 0x9a records, including this new one, which already has kind 0x9a and the same f_ac and f_b0. It is therefore 0 unless the search never reaches the new record: he_fn_Handlung returns nothing at once when the first used slot is he_LastEventSlot, so only a new record that is the only one in slots 0 to he_LastEventSlot gives 1. |
| `state0_sent` | output | bool | 0 |  | 1 when cm_SendSetHE(0) was sent with due time now + 24 hours. |
| `requested_state` | output | int | 0 |  | action_state value requested with cm_SendSetHE or written directly. 0 is also the value he_CreateEventFromRequest stores before the create handler runs. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartAction0x9a` | C source | RELOC | GOLDTL `0x005776a0` | [`he_StartAction0x9a.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAction0x9a.c) |

## Findings

Native code differs from the recovered C source here.

- he_fn_Handlung.c (SIZE_MISMATCH): the C body never sets matched when only the kind filter is given, so a kind-only search would find nothing; native GOLDTL 0x00546342 sets bl = 1 on a kind match, so he_HasNoActiveAction0x9a does find kind 0x9a records, including the new one. A matched fix was tried on 2026-12-18: setting matched costs 2 bytes because the C keeps the kind filter in cl and e->kind in al, the reverse of native; about 40 orderings, qualifier and climb searches and a GA found no correct 252-byte shape. A second try (2026-12-18, flag and qualifier sweeps, climb, four GA runs) found no shape either: the function keeps only 1 byte of NEAR_MATCHING margin, so savings elsewhere misalign the rest, and every 252-byte GA candidate changed behaviour. A third try (2026-12-18) found the native compare pattern nowhere else in the binary, so no matched sibling exists to copy; a 192-variant declaration matrix, a 48-variant cursor matrix, the full 1153-compile flag sweep (no flag set beats the canonical one; every MSVC 6.0 service pack gives 254 bytes) and three behaviour-checked GA runs (best 253, 246, 254 bytes) did not produce a correct 252-byte shape.

## Notes

- Create handler registered for action kind 0x9a; the per-step handler is he_FreeActionEvent154Thunk, which owns the states after this decision.
- The cancel at line 23 is unconditional. With the per-step handler being a free thunk the action seems to exist only as a one day marker that he_HasNoActiveAction0x9a can find; how the two queued requests are ordered against the due time is decided outside this file.
- Not present in the GOLD function table.
- he_StartAction0x9a is the only caller of he_HasNoActiveAction0x9a. gm_LookupEntityRecordById(f_b0) is not checked for null before he_HasNoActiveAction0x9a reads entity_id.

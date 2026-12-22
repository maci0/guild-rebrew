# Group check for CHANGE_ATTRIBUTE

Generated from [`data/commands/cm-validate-attribute-delta.json`](../../data/commands/cm-validate-attribute-delta.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Client command pipeline](cm-client-command-pipeline.md) / [Command group hold and all-or-nothing check](cm-command-group-check.md) / [Group check handler dispatch](cm-chain-check-dispatch.md)

Precondition check for command 0x16 inside a group. Walks the same descriptor list as the handler and rejects writes to a Spieler record's id field and spouse links that point at a missing or already married partner.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-validate-attribute-delta)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 9 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Group check for CHANGE_ATTRIBUTE](../../svg/commands/cm-validate-attribute-delta.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Resolve target" as s1
    state "Next descriptor" as s2
    state "Descriptor accepted" as s3
    state "Rejected∶ unknown id" as s4
    state "Rejected∶ would change the entity id" as s5
    state "Rejected∶ partner does not exist" as s6
    state "Rejected∶ partner already married" as s7
    state "Accepted, returns 0" as s8
    [*] --> s0
    s0 --> s1: check
    s1 --> s4: [!found]
    s1 --> s2
    s2 --> s8: [i ≥ count]
    s2 --> s5: [is_spieler && field == 1]
    s2 --> s6: [is_spieler && field == 2 && !partner_exists]
    s2 --> s7: [is_spieler && field == 2 && !partner_free]
    s2 --> s3
    s3 --> s2: next
    s4 --> s0: return
    s5 --> s0: return
    s6 --> s0: return
    s7 --> s0: return
    s8 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No check is running. |  |
| Resolve target |  | choice | Finds the record the change is aimed at. |  |
| Next descriptor |  | choice | Looks at the next field of the list. |  |
| Descriptor accepted |  | normal | This field may be changed. The cursor skips count values of the descriptor's width. |  |
| Rejected: unknown id |  | normal | Server log: 'cm_ChkChangeAttribute() Invalid Id'. |  |
| Rejected: would change the entity id |  | normal | Server log: 'Invalid action on player <<Change ID>>'. |  |
| Rejected: partner does not exist |  | normal | The partner id is the delta in the packet plus the current spouse field. |  |
| Rejected: partner already married |  | normal | Server log: '<<PartnerID already set>>'. |  |
| Accepted, returns 0 |  | normal | The change is allowed. The group may go ahead as far as this command is concerned. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | check |  | Resolve target | An attribute change inside a group is tested in advance. | `i = 0` | `cm_ResolveSpecialEntityId` `gm_ResolveEntityById` | `cm_ValidateAttributeDelta.c:23` |
| 1 | Resolve target | automatic | `!found` | Rejected: unknown id | The person, building or object to change does not exist, so the group is refused. | `ret = 1` |  | `cm_ValidateAttributeDelta.c:25` |
| 2 | Resolve target | automatic |  | Next descriptor | The target exists. Inspect the listed fields. |  |  | `cm_ValidateAttributeDelta.c:36` |
| 3 | Next descriptor | automatic | `i >= count` | Accepted, returns 0 | No listed field is forbidden. | `ret = 0` |  | `cm_ValidateAttributeDelta.c:76` |
| 4 | Next descriptor | automatic | `is_spieler && field == 1` | Rejected: would change the entity id | The change would rewrite a person's id, which would corrupt every reference to that person. | `ret = 1` |  | `cm_ValidateAttributeDelta.c:44` |
| 5 | Next descriptor | automatic | `is_spieler && field == 2 && !partner_exists` | Rejected: partner does not exist | The change would marry the person to somebody who does not exist. | `ret = 1` | `gm_LookupEntityRecordById` | `cm_ValidateAttributeDelta.c:51` |
| 6 | Next descriptor | automatic | `is_spieler && field == 2 && !partner_free` | Rejected: partner already married | The change would marry the person to somebody who already has a spouse. | `ret = 1` | `gm_LookupEntityRecordById` | `cm_ValidateAttributeDelta.c:54` |
| 7 | Next descriptor | automatic |  | Descriptor accepted | This field may be changed freely; nothing special hangs on it. |  |  | `cm_ValidateAttributeDelta.c:58` |
| 8 | Descriptor accepted | next |  | Next descriptor | The field passed. The check moves on to the next field of the list. | `i++` |  | `cm_ValidateAttributeDelta.c:37` |
| 9 | Rejected: unknown id | return |  | Idle | The verdict goes back to the group check. |  |  | `cm_ValidateAttributeDelta.c:25` |
| 10 | Rejected: would change the entity id | return |  | Idle | The verdict goes back to the group check. |  |  | `cm_ValidateAttributeDelta.c:44` |
| 11 | Rejected: partner does not exist | return |  | Idle | The verdict goes back to the group check. |  |  | `cm_ValidateAttributeDelta.c:51` |
| 12 | Rejected: partner already married | return |  | Idle | The verdict goes back to the group check. |  |  | `cm_ValidateAttributeDelta.c:54` |
| 13 | Accepted, returns 0 | return |  | Idle | The verdict goes back to the group check. |  |  | `cm_ValidateAttributeDelta.c:76` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `check` | check handler called | cm_CheckCommandGroup tests the command as a member of a group, before any member runs. |
| `next` | descriptor accepted | The current step is finished and the loop moves on. |
| `return` | return to caller | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `found` | input | bool | 1 |  | gm_ResolveEntityById succeeded. |
| `is_spieler` | input | bool | 1 |  | The id resolved to a Spieler record. |
| `count` | input | int | 1 | 0..29 | Descriptor count. |
| `field` | input | int | 0 | 0 = any other field, 1 = record + 4 (entity id), 2 = record + 0x5c (spouse id) | Which field the current descriptor targets. |
| `partner_exists` | input | bool | 1 |  | The new spouse id resolves to a record. |
| `partner_free` | input | bool | 1 |  | The partner's spouse field is -1 or already this entity. |
| `i` | internal | int | 0 |  | Descriptor index. |
| `ret` | output | int | 0 |  | 1 rejects the whole group. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ValidateAttributeDelta` | C source | RELOC | GOLDTL `0x004c7140` | [`cm_ValidateAttributeDelta.c`](../../../../src/Develop/DieGildeAddOn/command/cm_ValidateAttributeDelta.c) |
| `cm_ChkChangeAttribute` | C source | EXACT | SERVER `0x1000cde0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- Server twin cm_ChkChangeAttribute: command.c:2594-2693, same tests with log lines at 0x243d, 0x2479, 0x249b and 0x24a5.
- The check only runs for members of a 5..6 group. A lone command 0x16 goes straight to the handler.

# Heir takes over (gm_ChangePlayerIdentityImpl)

Generated from [`data/game-core/gm-change-player-identity.json`](../../data/game-core/gm-change-player-identity.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Spieler (character) slot lifecycle](gm-spieler-slot-lifecycle.md)

Swaps two characters so that the heir continues in the slot, id and role of the old dynasty head. The old head's data moves to the heir's former slot with the heir's id, gets role 9 and is killed with its data kept.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-change-player-identity)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 12 | 12 |  |

Reviewed: a second reader compared every transition with the code.

![Heir takes over (gm_ChangePlayerIdentityImpl)](../../svg/game-core/gm-change-player-identity.svg)

```mermaid
stateDiagram-v2
    state "Find the old head" as s0
    state "Hand residences to the town" as s1
    state "Find the heir" as s2
    state "Clear offices" as s3
    state "Build both records" as s4
    state "Write both slots" as s5
    state "Fix inventory owners" as s6
    state "Swap family references" as s7
    state "Carry over kind 9 items" as s8
    state "Set wealth and retire the old head" as s9
    state "Slot index returned" as s10
    state "Error returned" as s11
    [*] --> s0
    s0 --> s11: step [!from_found]
    s0 --> s1: step
    s1 --> s2: step
    s2 --> s11: step [!to_found]
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s5: step
    s5 --> s6: step
    s6 --> s7: step
    s7 --> s8: step
    s8 --> s9: step
    s9 --> s10: step
    s10 --> [*]
    s11 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Find the old head |  | initial | The character to be replaced is looked up by id. |  |
| Hand residences to the town |  | normal | Every residence (category 2) bound to the old head's slot is given to the town entity. |  |
| Find the heir |  | normal | The heir is looked up by id. The head's total wealth is computed first so it can be carried over. |  |
| Clear offices |  | normal | The heir joins the head's family number if it differs, and the old head loses all offices (Aemter). |  |
| Build both records |  | normal | The continuing record is the heir's data under the head's id, slot index, role, rank byte and home pointer (+0x170). That pointer was zeroed by gm_AssignBuildingOwner if it named one of the residences just handed to the town. The occupation is kept from whichever of the two is further along in the same occupation group. The outgoing record is the head's data under the heir's id with role 9. |  |
| Write both slots |  | normal | Both prepared records are written into the slot table. |  |
| Fix inventory owners |  | normal | The belongings in both slots get the id of the slot they now sit in as parent. |  |
| Swap family references |  | normal | In every slot's eight relation ids the two ids are exchanged, so everybody's parent, spouse and child links follow the people. |  |
| Carry over kind 9 items |  | normal | Objects of kind 9 held by the old head are added to the continuing character. gm_SumTreasury sums the same kind as the treasury, so this is the money. |  |
| Set wealth and retire the old head |  | normal | The continuing slot gets the wealth computed earlier, 4 action points (+0x194) and cleared flags. The old head is killed with its record kept (gm_KillSpieler mode 0), which frees its object list, so belongings other than the kind 9 items copied before are lost. |  |
| Slot index returned |  | final | The dynasty continues under the heir. |  |
| Error returned |  | final | One of the two characters does not exist. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Find the old head | step | `!from_found` | Error returned | The old head is unknown, nothing is changed. | `ret = -1` |  | `gm_ChangePlayerIdentityImpl:27` |
| 1 | Find the old head | step |  | Hand residences to the town | The old head of the family is found, so the handover can begin with his houses. |  | `gm_LookupEntityRecordById` | `gm_ChangePlayerIdentityImpl:26` |
| 2 | Hand residences to the town | step |  | Find the heir | The residences are with the town for the moment. |  | `gm_GetBuildingTypeCategory` `gm_AssignBuildingOwner` `gm_CalcPersonWealth` | `gm_ChangePlayerIdentityImpl:33` |
| 3 | Find the heir | step | `!to_found` | Error returned | The heir is unknown. The residences have already gone to the town. | `ret = -2` |  | `gm_ChangePlayerIdentityImpl:50` |
| 4 | Find the heir | step |  | Clear offices | The heir is found and takes over from the old head. |  | `gm_LookupEntityRecordById` | `gm_ChangePlayerIdentityImpl:49` |
| 5 | Clear offices | step |  | Build both records | Offices do not pass to the heir. |  | `amt_ClearEntityOffices` | `gm_ChangePlayerIdentityImpl:57` |
| 6 | Build both records | step |  | Write both slots | Both records are ready in local buffers. |  | `gm_MapEntityStatRange` `gm_GetEntityTableEntry` `gm_CheckStatLevel` `gm_GetOppositeStatIndex` | `gm_ChangePlayerIdentityImpl:59` |
| 7 | Write both slots | step |  | Fix inventory owners | The two people have changed places in the table. |  |  | `gm_ChangePlayerIdentityImpl:90` |
| 8 | Fix inventory owners | step |  | Swap family references | Inventories point at the right owner again. |  |  | `gm_ChangePlayerIdentityImpl:93` |
| 9 | Swap family references | step |  | Carry over kind 9 items | Family links are consistent again. |  |  | `gm_ChangePlayerIdentityImpl:104` |
| 10 | Carry over kind 9 items | step |  | Set wealth and retire the old head | The heir has the old head's money. |  | `gm_AddObjekt` | `gm_ChangePlayerIdentityImpl:137` |
| 11 | Set wealth and retire the old head | step |  | Slot index returned | The old head is dead and kept in the family tree. | `ret = 1` | `gm_KillSpieler` | `gm_ChangePlayerIdentityImpl:148` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | next step | One step of the routine. The code runs all steps in one call, the event only lets the simulator walk them. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `from_found` | input | bool | 1 |  | The id of the old head resolves to a slot. |
| `to_found` | input | bool | 1 |  | The id of the heir resolves to a slot. |
| `ret` | output | int | 0 |  | Slot index of the continuing character (shown as 1), -1 or -2. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_ChangePlayerIdentityImpl` | C source | EXACT | SERVER `0x10018530` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_ChangePlayerIdentityImpl` | C source | EXACT |  | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Notes

- Only the servers have rows for this function. gm_ChangePlayerIdentityImpl is a second copy of the same body that addresses the tables through raw server addresses (0x100358a0 and neighbours). It has no row of its own.
- Field +0x194 = 4 gives the continuing character 4 action points.

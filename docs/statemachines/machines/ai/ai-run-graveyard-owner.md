# Run: graveyard owner powers

Generated from [`data/ai/ai-run-graveyard-owner.json`](../../data/ai/ai-run-graveyard-owner.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x3d for the owner of the graveyard. Field d of the first order selects one of four dark powers aimed at the building named in field c: Heimsuchung (haunting), necromancer fog, Hauch des Verfalls (breath of decay) or a death pact.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-graveyard-owner)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 6 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Run: graveyard owner powers](../../svg/ai/ai-run-graveyard-owner.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Rejected" as s1
    state "Heimsuchung sent" as s2
    state "Necromancer fog sent" as s3
    state "Hauch des Verfalls sent" as s4
    state "Death pact sent" as s5
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [!home_ok || power ＞ 3]
    any_state --> s2: run [power == 0]
    any_state --> s3: run [power == 1]
    any_state --> s4: run [power == 2]
    any_state --> s5: run [power == 3]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |
| Heimsuchung sent |  | normal | Ghosts are sent to haunt the building. Action message 0x88 (byte +0x36 = 2) aimed at the building. |  |
| Necromancer fog sent |  | normal | A necromancer's fog is laid on the building. Action message 0x90 aimed at the building. |  |
| Hauch des Verfalls sent |  | normal | The breath of decay is sent to the building. Action message 0x89 aimed at the building. |  |
| Death pact sent |  | normal | A death pact is sealed: action message 0x8a (byte +0x36 = 1) with the actor, the building named in field c of the first order (the same target as the other powers) and the id from field a of the second order. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `!home_ok \|\| power > 3` | Rejected | The target building is gone or the power is unknown. | `ret = 0`<br>returns `0` |  | `ai_RunGraveyardOwner.c:25` |
| 1 | any state | run | `power == 0` | Heimsuchung sent | The graveyard owner sends a haunting. | `ret = 0x3d`<br>`msg = 0x88`<br>returns `0x3d` | `ai_SendHeimsuchung` `cm_SendCopyEntityData` | `ai_RunGraveyardOwner.c:28` |
| 2 | any state | run | `power == 1` | Necromancer fog sent | The graveyard owner calls the fog. | `ret = 0x3d`<br>`msg = 0x90`<br>returns `0x3d` | `ai_SendNecromancerFog` `cm_SendCopyEntityData` | `ai_RunGraveyardOwner.c:30` |
| 3 | any state | run | `power == 2` | Hauch des Verfalls sent | The graveyard owner lets the building decay. | `ret = 0x3d`<br>`msg = 0x89`<br>returns `0x3d` | `ai_SendHauchDesVerfalls` `cm_SendCopyEntityData` | `ai_RunGraveyardOwner.c:32` |
| 4 | any state | run | `power == 3` | Death pact sent | The graveyard owner seals a death pact. This path cannot fail. | `ret = 0x3d`<br>`msg = 0x8a`<br>returns `0x3d` | `ai_RunDeathPact` `cm_SendCopyEntityData` | `ai_RunGraveyardOwner.c:34` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunGraveyardOwner() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `home_ok` | input | bool | 1 |  | The building named in the order resolves. |
| `power` | input | int | 0 | 0 = 0 Heimsuchung, 1 = 1 Necromancer fog, 2 = 2 Hauch des Verfalls, 3 = 3 Death pact | Field d of the first order. |
| `msg` | output | int | 0 |  | Kind byte (+4) of the action message sent with cm_SendCopyEntityData, 0 when none was sent. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunGraveyardOwner` | C source | RELOC | GOLDTL `0x0048fdd0` | [`ai_RunGraveyardOwner.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunGraveyardOwner.c) |
| `ai_RunDeathPact` | C source | RELOC | GOLDTL `0x0048fba0` | [`ai_RunDeathPact.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunDeathPact.c) |

## Notes

- ai_SendHeimsuchung, ai_SendNecromancerFog and ai_SendHauchDesVerfalls (GOLDTL 0x0048f660, 0x0048f850, 0x0048fa60, all RELOC) have no branch: each sends one action message (kinds 0x88, 0x90, 0x89) with cm_SendCopyEntityData and returns 0x3d. A resolved building with power 0 to 3 therefore always returns 0x3d.
- ai_RunDeathPact (GOLDTL 0x0048fba0) has no branch and is documented here.

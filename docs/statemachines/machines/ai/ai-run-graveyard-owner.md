# Run: graveyard owner powers

Generated from [`data/ai/ai-run-graveyard-owner.json`](../../data/ai/ai-run-graveyard-owner.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x3d for the owner of the graveyard. Field d of the first order selects one of four dark powers aimed at the building named in field c: Heimsuchung (haunting), necromancer fog, Hauch des Verfalls (breath of decay) or a death pact.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-graveyard-owner)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 6 | 6 |  |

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
    any_state --> s2: run [power == 0 && sent]
    any_state --> s3: run [power == 1 && sent]
    any_state --> s4: run [power == 2 && sent]
    any_state --> s5: run [power == 3]
    any_state --> s1: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |
| Heimsuchung sent |  | normal | Ghosts are sent to haunt the building. |  |
| Necromancer fog sent |  | normal | A necromancer's fog is laid on the building. |  |
| Hauch des Verfalls sent |  | normal | The breath of decay is sent to the building. |  |
| Death pact sent |  | normal | Action message 0x8a with actor, graveyard and the id from the second order. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `!home_ok \|\| power > 3` | Rejected | The target building is gone or the power is unknown. | `ret = 0`<br>returns `0` |  | `ai_RunGraveyardOwner.c:24` |
| 1 | any state | run | `power == 0 && sent` | Heimsuchung sent | The graveyard owner sends a haunting. | `ret = 0x3d`<br>`msg = 0`<br>returns `0x3d` | `ai_SendHeimsuchung` | `ai_RunGraveyardOwner.c:27` |
| 2 | any state | run | `power == 1 && sent` | Necromancer fog sent | The graveyard owner calls the fog. | `ret = 0x3d`<br>`msg = 0`<br>returns `0x3d` | `ai_SendNecromancerFog` | `ai_RunGraveyardOwner.c:29` |
| 3 | any state | run | `power == 2 && sent` | Hauch des Verfalls sent | The graveyard owner lets the building decay. | `ret = 0x3d`<br>`msg = 0`<br>returns `0x3d` | `ai_SendHauchDesVerfalls` | `ai_RunGraveyardOwner.c:31` |
| 4 | any state | run | `power == 3` | Death pact sent | The graveyard owner seals a death pact. This path cannot fail. | `ret = 0x3d`<br>`msg = 0x8a`<br>returns `0x3d` | `ai_RunDeathPact` `cm_SendCopyEntityData` | `ai_RunGraveyardOwner.c:33` |
| 5 | any state | run |  | Rejected | The dark power does not strike, because the routine that should send it refused. Nothing happens to the building. | `ret = 0`<br>returns `0` |  | `ai_RunGraveyardOwner.c:27` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunGraveyardOwner() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `home_ok` | input | bool | 1 |  | The building named in the order resolves. |
| `power` | input | int | 0 | 0 = 0 Heimsuchung, 1 = 1 Necromancer fog, 2 = 2 Hauch des Verfalls, 3 = 3 Death pact | Field d of the first order. |
| `sent` | input | bool | 1 |  | The selected send routine returned nonzero. |
| `msg` | output | int | 0 |  | Kind byte (+4) of the action message sent with cm_SendCopyEntityData, 0 when none was sent. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunGraveyardOwner` | C source | RELOC | GOLDTL `0x0048fdd0` | [`ai_RunGraveyardOwner.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunGraveyardOwner.c) |
| `ai_RunDeathPact` | C source | RELOC | GOLDTL `0x0048fba0` | [`ai_RunDeathPact.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunDeathPact.c) |

## Notes

- The return values of the three send routines are passed through unchanged; they are assumed to be 0x3d or 0 like ai_RunDeathPact. They are not covered by this machine.
- ai_RunDeathPact (GOLDTL 0x0048fba0) has no branch and is documented here.

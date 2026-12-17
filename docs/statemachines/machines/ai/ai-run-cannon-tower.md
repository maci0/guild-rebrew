# Run: Kanonenturm (fire cannon tower)

Generated from [`data/ai/ai-run-cannon-tower.json`](../../data/ai/ai-run-cannon-tower.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x42: the character fires its cannon tower at a building.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-cannon-tower)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 2 |  |

Reviewed: a second reader compared every transition with the code.

![Run: Kanonenturm (fire cannon tower)](../../svg/ai/ai-run-cannon-tower.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Volley fired" as s1
    state "Rejected" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [o1_kind == 4 && o2_kind == 4 && both_exist && f…]
    any_state --> s2: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Volley fired |  | normal | The tower shot at the target. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `o1_kind == 4 && o2_kind == 4 && both_exist && fired` | Volley fired | The character bombards a building with the cannon of its tower. ai_FireCannonVolley reports that the volley was fired. | `ret = 0x42`<br>returns `0x42` | `gm_ResolveEntityById` `ai_FireCannonVolley` | `ai_RunCannonTower.c:24` |
| 1 | any state | run |  | Rejected | Tower or target missing, or the tower could not fire. | `ret = 0`<br>returns `0` |  | `ai_RunCannonTower.c:13` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunCannonTower() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `o1_kind` | input | int | 4 | 0..32 | Kind of the first order: must be 4, the cannon tower. |
| `o2_kind` | input | int | 4 | 0..32 | Kind of the second order: must be 4, the target building. |
| `both_exist` | input | bool | 1 |  | Tower and target resolve. |
| `fired` | input | bool | 1 |  | ai_FireCannonVolley succeeded. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunCannonTower` | C source | RELOC | GOLDTL `0x0048e780` | [`ai_RunCannonTower.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunCannonTower.c) |

## Notes

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- ai_FireCannonVolley is called with the tower only; the resolved target is not passed on (ai_RunCannonTower.c:24).

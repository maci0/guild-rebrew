# Run: Verpruegeln (beat up)

Generated from [`data/ai/ai-run-beat-up.json`](../../data/ai/ai-run-beat-up.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x18: the character has a victim beaten up. An action message of kind 0x1a (HE_PRUEGEL) is sent with the victim at +0x60, a building picked by gm_SelectRandomEntityCandidate at +0x58 (the victim's home or current building, or a random building of a fixed type list) and the order's value +0x10 at +0x84.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-beat-up)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 2 |  |

Reviewed: a second reader compared every transition with the code.

![Run: Verpruegeln (beat up)](../../svg/ai/ai-run-beat-up.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Beating ordered" as s1
    state "Rejected" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [o1_kind == 7 && victim_ok]
    any_state --> s2: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Beating ordered |  | normal | The beating is on its way (log tag 'pruegel'). The method's drive effects are scaled by the factor in the order. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `o1_kind == 7 && victim_ok` | Beating ordered | The character sends thugs after the victim. | `ret = 0x18`<br>`msg = 0x1a`<br>returns `0x18` | `gm_LookupEntityRecordById` `gm_SelectRandomEntityCandidate` `cm_SendLogAction` `cm_SendCopyEntityData` `cm_SendTraceEnd` | `ai_RunBeatUp.c:34` |
| 1 | any state | run |  | Rejected | No victim named, or the victim is gone. | `ret = 0`<br>returns `0` |  | `ai_RunBeatUp.c:27` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunBeatUp() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `o1_kind` | input | int | 7 | 0..32 | Kind of the order: must be 7, the victim person. |
| `victim_ok` | input | bool | 1 |  | The victim still exists. |
| `msg` | output | int | 0 |  | Kind byte (+4) of the action message sent with cm_SendCopyEntityData, 0 when none was sent. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunBeatUp` | C source | RELOC | GOLDTL `0x00499950` | [`ai_RunBeatUp.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunBeatUp.c) |

## Notes

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- Exists only in the TL clients (GOLDTL 0x00499950, GOLDDETL 0x00488390).

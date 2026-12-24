# Run: Studium (university study)

Generated from [`data/ai/ai-run-studium.json`](../../data/ai/ai-run-studium.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x3b: a person is sent to study. Message kind 0x5f carries the payer, the stat to raise, the goal stat and the tuition. Bit 0x10000 of f_1c8 is set on the looked up entity.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-studium)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 2 |  |

Reviewed: a second reader compared every transition with the code.

![Run: Studium (university study)](../../svg/ai/ai-run-studium.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Study started" as s1
    state "Rejected" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [o1_kind == 7 && o2_kind == 0x0e && entity_ok]
    any_state --> s2: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Study started |  | normal | The study action was sent and the study flag set, both for the entity with id 0. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `o1_kind == 7 && o2_kind == 0x0e && entity_ok` | Study started | Action 0x5f (HE_UNI) is sent with the payer, the subject and the tuition from the orders. The student field is the entity found for id 0, not the ordered student (see notes). | `ret = 0x3b`<br>`msg = 0x5f`<br>returns `0x3b` | `cm_SendCopyEntityData` `cm_RequestChangeBits` | `ai_RunStudium:10` |
| 1 | any state | run |  | Rejected | The orders do not describe a student and a subject. | `ret = 0`<br>returns `0` |  | `ai_RunStudium:26` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunStudium() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `o1_kind` | input | int | 7 | 0..32 | Kind of the first order: must be 7, the student. |
| `o2_kind` | input | int | 14 | 0..32 | Kind of the second order: must be 0x0e, the study choice. |
| `entity_ok` | input | bool | 1 |  | gm_LookupEntityRecordById(0) returned a record. |
| `msg` | output | int | 0 |  | Kind byte (+4) of the action message sent with cm_SendCopyEntityData, 0 when none was sent. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunStudium` | C source | RELOC | GOLDTL `0x004a1080` | [`ai_RunStudium.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunStudium.c) |

## Notes

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- The lookup with id 0 is original behaviour: the native code pushes 0 before calling gm_LookupEntityRecordById (GOLDTL 0x004a10a5, RELOC match). gm_LookupEntityRecordById (gm_LookupEntityRecordById:1) returns the first live entity slot whose id field (+4) is 0, or 0 when there is none. The student id in the first order is not read, so the message and bit 0x10000 go to that slot's entity, not to the ordered student. Whether a live entity with id 0 exists in a game was not checked.

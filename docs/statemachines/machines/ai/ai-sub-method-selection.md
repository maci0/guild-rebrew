# Prerequisite method selection (ai_SelectBestMethod)

Generated from [`data/ai/ai-sub-method-selection.json`](../../data/ai/ai-sub-method-selection.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

A start routine that lacks something (an item, a building, money) describes the need in two order records and calls ai_SelectBestMethod. The function asks every other method whether it can satisfy that need and returns the method to execute first. The stack of active methods prevents a method from being asked while it is itself waiting for a prerequisite, which stops endless recursion.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-sub-method-selection)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Prerequisite method selection (ai_SelectBestMethod)](../../svg/ai/ai-sub-method-selection.svg)

```mermaid
stateDiagram-v2
    state "Not searching" as s0
    state "Asking the other methods" as s1
    state "Answer returned" as s2
    [*] --> s0
    s0 --> s2: call [caller_active]
    s0 --> s1: call
    s1 --> s1: next [index ＜ 73 && !usable]
    s1 --> s1: next [index ＜ 73 && s1 ＜ best1 && s2 ＜ best2]
    s1 --> s1: next [index ＜ 73 && plan == 0]
    s1 --> s1: next [index ＜ 73]
    s1 --> s2: finish [best1 != 0 && best1 ≥ best2]
    s1 --> s2: finish
    s2 --> s0: next
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not searching |  | initial | No prerequisite search is running. |  |
| Asking the other methods |  | normal | Each usable method is pushed on the active stack, rated with the caller's order records, asked for a plan and popped again. | [Active method stack](ai-active-method-stack.md) |
| Answer returned |  | normal | The search is over. After a scan the order records of the winning helper were copied into the caller's records and its plan id returned; when nobody could help, the caller's records are still overwritten with the empty second-channel records (type 0, other fields never set) and 0 is returned. A refused call leaves the records untouched. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not searching | call | `caller_active` | Answer returned | The caller is itself in the middle of being asked: refuse, otherwise two methods could ask each other forever. | `ret = 0`<br>returns `0` | `ai_IsMethodActive` | `ai_SelectBestMethod.c:45` |
| 1 | Not searching | call |  | Asking the other methods | The search starts with empty bests. | `mask = mask == 0 ? 1 : mask`<br>`index = 0`<br>`best1 = -1000000`<br>`best2 = -1000000`<br>`res1 = 0`<br>`res2 = 0` |  | `ai_SelectBestMethod.c:48` |
| 2 | Asking the other methods | next | `index < 73 && !usable` | Asking the other methods | Unregistered, already stored or currently active methods are not asked. | `index++` | `ai_IsMethodActive` | `ai_SelectBestMethod.c:53` |
| 3 | Asking the other methods | next | `index < 73 && s1 < best1 && s2 < best2` | Asking the other methods | The helper scores below both bests; it is popped without being asked for a plan. | `index++` | `ai_PushActiveMethod` `ai_PopActiveMethod` | `ai_SelectBestMethod.c:63` |
| 4 | Asking the other methods | next | `index < 73 && plan == 0` | Asking the other methods | The helper cannot satisfy the need. | `index++` | `ai_PushActiveMethod` `ai_PopActiveMethod` | `ai_SelectBestMethod.c:67` |
| 5 | Asking the other methods | next | `index < 73` | Asking the other methods | The helper can satisfy the need and is remembered as best in one or both channels. | `res1 = s1 >= best1 ? plan : res1`<br>`res2 = s2 >= best2 ? plan : res2`<br>`best1 = max(best1, s1)`<br>`best2 = max(best2, s2)`<br>`index++` | `ai_PushActiveMethod` `ai_PopActiveMethod` | `ai_SelectBestMethod.c:68` |
| 6 | Asking the other methods | finish | `best1 != 0 && best1 >= best2` | Answer returned | The first channel has a real winner; its plan is handed back. | `ret = res1`<br>returns `res1` |  | `ai_SelectBestMethod.c:85` |
| 7 | Asking the other methods | finish |  | Answer returned | Otherwise the best of the second channel is handed back, or 0. | `ret = res2`<br>returns `res2` |  | `ai_SelectBestMethod.c:90` |
| 8 | Answer returned | next |  | Not searching | The caller copies the records and returns to its own caller. |  |  | `ai_SelectBestMethod.c:92` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ai_SelectBestMethod(who, ...) | A start routine asks for a prerequisite. |
| `next` | examine next method | One loop iteration. |
| `finish` | loop done | All 73 records were examined. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `caller_active` | input | bool | 0 |  | The calling method is already on the active stack. |
| `mask` | internal | int | 1 |  | entity->method_eligibility_mask. A zero mask is replaced by 1 before the scan. |
| `index` | internal | int | 0 | 0..73 | Position in am_Methods. |
| `usable` | input | bool | 1 |  | The record is registered, is not the entity's saved_method and is not on the active stack. |
| `s1` | input | int | 10 | -1000..1000 | First score reported by the method for this need. |
| `s2` | input | int | 5 | -1000..1000 | Second score reported by the method for this need. |
| `plan` | input | int | 0 | 0..72 | Result of the method's start routine for this need, 0 if it cannot help. |
| `best1` | internal | int | -1000000 |  | Best first score. |
| `best2` | internal | int | -1000000 |  | Best second score. |
| `res1` | internal | int | 0 |  | Plan of the best first score. |
| `res2` | internal | int | 0 |  | Plan of the best second score. |
| `depth` | internal | int | 0 | 0..8 | ai_ActiveMethodCount while a candidate is being asked. |
| `ret` | output | int | 0 |  | Method the caller should execute first, 0 if nobody can help. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_SelectBestMethod` | C source | RELOC | GOLDTL `0x00495400` | [`ai_SelectBestMethod.c`](../../../../src/Develop/DieGildeAddOn/game/ai_SelectBestMethod.c) |
| `ai_IsMethodActive` | C source | RELOC | GOLDTL `0x00495150` | [`ai_IsMethodActive.c`](../../../../src/Develop/DieGildeAddOn/game/ai_IsMethodActive.c) |
| `ai_PushActiveMethod` | C source | RELOC | GOLDTL `0x00495120` | [`ai_PushActiveMethod.c`](../../../../src/Develop/DieGildeAddOn/game/ai_PushActiveMethod.c) |
| `ai_PopActiveMethod` | C source | RELOC | GOLDTL `0x00495140` | [`ai_PopActiveMethod.c`](../../../../src/Develop/DieGildeAddOn/game/ai_PopActiveMethod.c) |

## Sub-machines

- [Active method stack](ai-active-method-stack.md): A small global stack of method ids (ai_ActiveMethodStack with ai_ActiveMethodCount). A method is on the stack while ai_SelectBestMethod asks it for a prerequisite plan. ai_IsMethodActive scans it linearly.

## Notes

- If a method has no score routine, s1 and s2 keep the values of the previous iteration (ai_SelectBestMethod.c:59); the model treats them as inputs.
- The source header lists only the GOLDDETL address; functions.tsv gives GOLDTL 0x00495400.
- The file also contains ai_StartBeatUp and ai_StartAnschwaerzen, which belong to part 2 machines.

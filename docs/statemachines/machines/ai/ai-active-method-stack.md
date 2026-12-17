# Active method stack

Generated from [`data/ai/ai-active-method-stack.json`](../../data/ai/ai-active-method-stack.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md) / [Prerequisite method selection (ai_SelectBestMethod)](ai-sub-method-selection.md)

A small global stack of method ids (ai_ActiveMethodStack with ai_ActiveMethodCount). A method is on the stack while ai_SelectBestMethod asks it for a prerequisite plan. ai_IsMethodActive scans it linearly.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-active-method-stack)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 6 | `ai_ActiveMethodCount` |

Reviewed: a second reader compared every transition with the code.

![Active method stack](../../svg/ai/ai-active-method-stack.svg)

```mermaid
stateDiagram-v2
    state "Empty" as s0
    state "Methods being consulted" as s1
    [*] --> s0
    s0 --> s1: push
    s1 --> s1: push
    s1 --> s1: pop [count ＞ 1]
    s1 --> s0: pop
    s0 --> s0: query
    s1 --> s1: query
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Empty |  | initial | No method is being consulted; every method may be asked. |  |
| Methods being consulted |  | normal | One entry per nesting level of prerequisite planning. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Empty | push |  | Methods being consulted | The id is written at index count and the count grows. | `count++` |  | `ai_PushActiveMethod.c:21` |
| 1 | Methods being consulted | push |  | Methods being consulted | A helper asks for its own prerequisite: one level deeper. | `count++` |  | `ai_PushActiveMethod.c:21` |
| 2 | Methods being consulted | pop | `count > 1` | Methods being consulted | A nested helper has answered; the outer one is still active. | `count--` |  | `ai_PopActiveMethod.c:7` |
| 3 | Methods being consulted | pop |  | Empty | The outermost helper has answered. | `count--` |  | `ai_PopActiveMethod.c:7` |
| 4 | Empty | query |  | Empty | Nothing is active, the answer is always no. | `active = 0`<br>returns `0` |  | `ai_IsMethodActive.c:15` |
| 5 | Methods being consulted | query |  | Methods being consulted | The answer is yes when the id is on the stack. | `active = found`<br>returns `found` |  | `ai_IsMethodActive.c:16` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `push` | ai_PushActiveMethod(type) | A helper method is about to be rated and asked for a plan. |
| `pop` | ai_PopActiveMethod() | The helper has answered. |
| `query` | ai_IsMethodActive(type) | A caller asks whether a method is currently being consulted. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | internal | int | 0 | 0..16 | ai_ActiveMethodCount. |
| `found` | input | bool | 0 |  | The queried id is among the first count entries. |
| `active` | output | bool | 0 |  | Last answer of ai_IsMethodActive. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_PushActiveMethod` | C source | RELOC | GOLDTL `0x00495120` | [`ai_PushActiveMethod.c`](../../../../src/Develop/DieGildeAddOn/game/ai_PushActiveMethod.c) |
| `ai_PopActiveMethod` | C source | RELOC | GOLDTL `0x00495140` | [`ai_PopActiveMethod.c`](../../../../src/Develop/DieGildeAddOn/game/ai_PopActiveMethod.c) |
| `ai_IsMethodActive` | C source | RELOC | GOLDTL `0x00495150` | [`ai_IsMethodActive.c`](../../../../src/Develop/DieGildeAddOn/game/ai_IsMethodActive.c) |

## Notes

- Push and pop have no bounds check. Pop on an empty stack would make the count negative; the only caller pairs every push with a pop.
- The stack address differs per edition: GOLD 0xf86900, GOLDTL 0x100af80, GOLDDETL 0xfb2ac0.

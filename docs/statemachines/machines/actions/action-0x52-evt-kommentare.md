# Action 0x52 (HE_EVT_KOMMENTARE) 24 hour marker

Generated from [`data/actions/action-0x52-evt-kommentare.json`](../../data/actions/action-0x52-evt-kommentare.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Kind 0x52, HE_EVT_KOMMENTARE (comment event). The record carries no behavior of its own: it exists for 24 hours and other code tests for its presence (d2_UpdateHoverTooltip searches kind 0x52). The dispatch frees it when the state is 0 or -2 and leaves any other state alone.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x52-evt-kommentare)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 3 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Action 0x52 (HE_EVT_KOMMENTARE) 24 hour marker](../../svg/actions/action-0x52-evt-kommentare.svg)

```mermaid
stateDiagram-v2
    state "0 Active" as s0
    state "-2 Owner invalid" as s1
    state "Freed" as s2
    [*] --> s0
    s0 --> s2: tick
    s0 --> s1: cancel
    s1 --> s2: tick
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Active | `0` | initial | For one day the game remembers that this comment event took place, and the hover tooltip code looks for it. due_time = creation + 24 hours. The handler also stores +0xb0 = +0xac + 1; the meaning of these two values is unknown. |  |
| -2 Owner invalid | `-2` | normal | The character the marker belongs to no longer exists, so the marker goes early. Set by he_CancelInvalidBuildingAction. |  |
| Freed |  | final | The comment event is no longer remembered. he_FreeAction cleared the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Active | tick |  | Freed | The 24 hours are over and the marker disappears. Code that looked for it (the hover tooltip) no longer finds it. |  | `he_FreeAction` | `he_RunAction0x52:7` |
| 1 | 0 Active | cancel |  | -2 Owner invalid | The owner of this action no longer exists or its entity slot was reused. The framework marks the action as cancelled so the handler can clean up. Kind 0x52 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 2 | -2 Owner invalid | tick |  | Freed | The action is over. Its record is released and the slot can be reused. |  | `he_FreeAction` | `he_RunAction0x52:7` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunDueActions dispatch | One call of the dispatch handler, made when gm_GameTime has passed due_time (+0x52). |
| `cancel` | he_CancelInvalidBuildingAction | The owner entity slot no longer matches the record or is empty: the framework writes action_state = -2 and due_time = now before the next dispatch. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAction0x52` | C source | RELOC | GOLDTL `0x00550540` | [`he_RunAction0x52.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAction0x52.c) |
| `he_InitAction0x52` | C source | RELOC | GOLDTL `0x005504f0` | [`he_InitAction0x52.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitAction0x52.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- A record in any state other than 0 or -2 (for example -1) is never freed by this handler; no writer of such a state was found.

# Watch for Meisterpruefung (master's exam) readiness, kind 0x7c

Generated from [`data/actions/action-entity-fatigue.json`](../../data/actions/action-entity-fatigue.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Checks regularly whether a player character has been in its rank long enough to train for the next one. Runs action kind 0x7c, one record per dynasty slot (house); the kind has no name in he_ActionNames. While bit 31 of the slot field +0x1c8 is clear it polls gm_CalcActionCompletionTime every 20 minutes. When that reaches 1.0 it queues kind 0x25, HE_MEISTER_PRUEFUNG_MSG (master's exam message), for the dynasty and sets the bit. While the bit is set it only checks again every 4 hours. The function name EntityFatigue does not fit this behavior.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-entity-fatigue)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 7 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Watch for Meisterpruefung (master's exam) readiness, kind 0x7c](../../svg/actions/action-entity-fatigue.svg)

```mermaid
stateDiagram-v2
    state "0 Polling (bit 31 clear)" as s0
    state "0 Latched (bit 31 set)" as s1
    state "-1 / -2 Cancelled" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s0: tick [!ready]
    s0 --> s1: tick [ready]
    s1 --> s1: tick
    s1 --> s0: bit-cleared
    s2 --> s3: tick
    s0 --> s2: cancel
    s1 --> s2: cancel
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Polling (bit 31 clear) | `0` | initial | The character has no open notice and is checked regularly for readiness. action_state is 0 and bit 31 of g_slot_table[house] +0x1c8 is clear. |  |
| 0 Latched (bit 31 set) | `0` | normal | The notice has been sent and no second one follows while the mark stands. action_state is 0 and bit 31 is set. The handler only moves +0x52 ahead by 4 hours. |  |
| -1 / -2 Cancelled | `-1` | normal | The character is no longer watched. action_state is -1 or -2, written outside this function. The next call frees the record. |  |
| Freed |  | final | The watch over the character has ended. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Polling (bit 31 clear) | tick | `!ready` | 0 Polling (bit 31 clear) | The character is not ready yet, so the game checks again in 20 minutes. +0x52 = now, gm_AddTime(+0x52, 0, 0x14, 0). |  | `gm_CalcActionCompletionTime` `gm_AddTime` | `he_RunEntityFatigue.c:54` |
| 1 | 0 Polling (bit 31 clear) | tick | `ready` | 0 Latched (bit 31 set) | The character is ready and gets the follow-up action 0x25, which shows the Meisterpruefung (master's exam) notice. Builds a 0xf8 byte message with kind 0x25, target -1, byte +0x36 = 9, +0x60 = 2 and the dynasty entity id, sends it with cm_SendCopyEntityData, sets bit 31 of slot +0x1c8, +0x52 = now + 4 hours (gm_AddTime(t, 4, 0, 0)). | `sent++` | `gm_CalcActionCompletionTime` `cm_SendCopyEntityData` `gm_AddTime` | `he_RunEntityFatigue.c:49` |
| 2 | 0 Latched (bit 31 set) | tick |  | 0 Latched (bit 31 set) | The notice has already gone out, so it is not sent again and the game checks in 4 hours. +0x52 = now, gm_AddTime(+0x52, 4, 0, 0). |  | `gm_AddTime` | `he_RunEntityFatigue.c:36` |
| 3 | 0 Latched (bit 31 set) | bit-cleared |  | 0 Polling (bit 31 clear) | The character has passed and reached the next rank, so it is watched again for the one after it. he_RunMeisterpruefungPassed (kind 0x26) clears bit 31. |  |  | `he_RunEntityFatigue.c:35` |
| 4 | -1 / -2 Cancelled | tick |  | Freed | The cancelled action is released on its next call; nothing else happens. |  | `he_FreeAction` | `he_RunEntityFatigue.c:58` |
| 5 | 0 Polling (bit 31 clear) | cancel |  | -1 / -2 Cancelled | Code outside this handler cancels the action by writing -1 or -2 to action_state. |  |  | `he_RunEntityFatigue.c:28` |
| 6 | 0 Latched (bit 31 set) | cancel |  | -1 / -2 Cancelled | Code outside this handler cancels the action by writing -1 or -2 to action_state. |  |  | `he_RunEntityFatigue.c:28` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunEntityFatigue(action) | One call from he_RunQueuedActions through the handler table. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |
| `bit-cleared` | slot +0x1c8 bit 31 cleared | he_RunMeisterpruefungPassed clears the bit when the character has received the next rank (f_1c8 &= 0x7fffffff). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ready` | input | bool | 0 |  | gm_CalcActionCompletionTime(house, info) >= 1.0. |
| `sent` | output | int | 0 |  | Number of kind 0x25 actions queued. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunEntityFatigue` | C source | RELOC | GOLDTL `0x0056fcb0` | [`he_RunEntityFatigue.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunEntityFatigue.c) |
| `he_InitAction0x7c` | C source | RELOC | GOLDTL `0x0056fc70` | [`he_InitAction0x7c.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitAction0x7c.c) |

## Notes

- GOLDTL 0x0056fcb0 and GOLDDETL 0x00555c70 are RELOC. There is no GOLD row for this function in functions.tsv.
- The function is registered for kind 0x7c (he_RegisterActionHandlers.c:294). Kind 0x25 is registered to he_InitMeisterpruefungNotice / he_RunMeisterpruefungNotice (he_RegisterActionHandlers.c:202). The comment about dozing in the C file does not match the code.
- Bit 31 of slot +0x1c8 is cleared in he_RunMeisterpruefungPassed. The event bit-cleared stands for it.
- action_state values above 0 and below -2 make the handler return without doing anything. he_InitAction0x7c sets +0x52 to now + 20 minutes (he_InitAction0x7c.c:11).

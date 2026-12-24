# Action point change with clamp (command 0x5a)

Generated from [`data/commands/cm-health-clamp.json`](../../data/commands/cm-health-clamp.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Command 0x5a adds a signed amount to a character's action points at +0x194 and clamps the result to 0..50. The names cmdt_MODIFY_HEALTH, cm_ExModifyHealth and cm_RequestModifyHealth say health, but the life of a character is a different value (gm_ApplyEntityHealthDelta). The server handlers for 0x5b and 0x5d do the same for a 0..0xff byte and for one of five stat bytes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-health-clamp)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 4 | `*(int*) (entity + 0x194)` |

Reviewed: a second reader compared every transition with the code.

![Action point change with clamp (command 0x5a)](../../svg/commands/cm-health-clamp.svg)

```mermaid
stateDiagram-v2
    state "At maximum 0x32" as s0
    state "Clamp" as s1
    state "Between 1 and 0x31" as s2
    state "At 0" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: modify
    s1 --> s0: [action_points ≥ 0x32]
    s1 --> s3: [action_points ≤ 0]
    s1 --> s2
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| At maximum 0x32 | `0x32` | initial | The character has the most action points it can hold (50). |  |
| Clamp |  | choice | The new value is limited to the allowed range. |  |
| Between 1 and 0x31 |  | normal | The character has some action points left. |  |
| At 0 | `0` | normal | The character has no action points left and cannot pay for an action. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | modify |  | Clamp | An action is paid for, or the character gains action points, for example at the start of a round. | `action_points = min(max(action_points + delta, 0), 0x32)` |  | `SERVER.cm_ExModifyHealth:10` |
| 1 | Clamp | automatic | `action_points >= 0x32` | At maximum 0x32 | The gain stops at 50 points. |  |  | `SERVER.cm_ExModifyHealth:13` |
| 2 | Clamp | automatic | `action_points <= 0` | At 0 | A cost cannot push the points below zero. |  |  | `SERVER.cm_ExModifyHealth:11` |
| 3 | Clamp | automatic |  | Between 1 and 0x31 | The character ends up somewhere in between. |  |  | `SERVER.cm_ExModifyHealth:15` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `modify` | command 0x5a executes | A character pays action points for an action or receives points, for example at the start of a round (main_RundenBeginn). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `delta` | input | int | -10 | -100..100 | Dword at +0x14. |
| `action_points` | internal | int | 50 | 0..50 | Record dword +0x194, the action points the character can spend on actions. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExModifyHealth` | C source | RELOC | SERVER `0x1000ffc0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ExModifyStamina` | C source | EXACT | SERVER `0x10010010` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ExModifyStat` | C source | EXACT | SERVER `0x100100a0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- An unknown entity id returns 1 without a change (SERVER.cm_ExModifyHealth:8).
- Server 0x5b (cm_ExModifyStamina, cm_ExModifyStamina:1): byte +0x1b1 plus delta, clamped to 0..0xff, then amt_ReleaseEntityOffices. Server 0x5d (cm_ExModifyStat, cm_ExModifyStat:1): stat index 0..4 at +0x80, clamped to 0..gm_CharacterStatScale.
- The client handlers in those slots are cm_ExBlockCharacter (0x5b, GOLDTL 0x004cd690) and cm_ExModifyEntityLevel (0x5d, GOLDTL 0x004cd7a0), both RELOC. For 0x5b the client name fits and the server name cm_ExModifyStamina does not: byte +0x1b1 counts the terms a character is blocked (jailed). cut_ExecuteProzessPunishment sends +1, +2 and +3 for sentences 4, 6 and 8 and 0xff with office release for the death sentence (cut_ExecuteProzessPunishment:72-91), he_RunCaptiveReleaseOffer sends minus the current value to free a captive, and the office code skips characters whose +0x1b1 is nonzero (amt_HasIdleSuperior:18). For 0x5d the server name fits better: both handlers add a delta to one of the five skill bytes at +0x80 (senders gm_IncreaseEntitySkill, gm_HandleMsg3aBoostSkill, gm_HandleMsg3bReduceSkill); the client clamps to 0..252, the server to 0..gm_CharacterStatScale.
- Reading +0x194 as action points follows from main_RundenBeginn:118-119, which adds 4 plus a bonus plus the event values each round, and from d2_CheckActionBlocker, which compares the same field with the cost of an action.

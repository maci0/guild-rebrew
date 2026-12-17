# Script variable statement

Generated from [`data/events/script-variable-assignment.json`](../../data/events/script-variable-assignment.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md) / [Event script slot lifecycle](script-slot-lifecycle.md) / [Script statement interpreter](script-statement-dispatch.md)

evt_ParseVariableAssignment handles a statement that starts with a variable name. An optional index in square brackets selects an array element, then the delimiter decides: = assigns an expression, ++ adds one, -- subtracts one.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/script-variable-assignment)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 5 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Script variable statement](../../svg/events/script-variable-assignment.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "After the variable name" as s0
    state "Assign" as s1
    state "Increment" as s2
    state "Decrement" as s3
    state "No effect" as s4
    [*] --> s0
    s0 --> s4: [!is_delim]
    s0 --> s1: [delim == 2]
    s0 --> s2: [delim == 3 && (vtype == 1 || vtype == 2)]
    s0 --> s3: [delim == 5 && (vtype == 1 || vtype == 2)]
    s0 --> s4
    s1 --> [*]
    s2 --> [*]
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| After the variable name |  | initial, choice | The variable name was read. If the next delimiter is the opening bracket (id 0x1b) the index expression is evaluated first and the following delimiter is read. |  |
| Assign | `2` | final | The expression after = is evaluated and stored in the element. Integers and bytes store the value, floats store the integer converted to float, strings copy the text from evt_StringResult when the expression value is not 0. |  |
| Increment | `3` | final | The element is raised by one. Only int and byte variables react. |  |
| Decrement | `5` | final | The element is lowered by one. Only int and byte variables react. |  |
| No effect |  | final | The statement does nothing to the variable. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | After the variable name | automatic | `!is_delim` | No effect | The variable name is not followed by a delimiter, so there is nothing to do here. |  |  | `evt_ParseVariableAssignment.c:41` |
| 1 | After the variable name | automatic | `delim == 2` | Assign | An assignment: the right side is evaluated and written by variable type. |  | `evt_EvaluateExpression` | `evt_ParseVariableAssignment.c:48` |
| 2 | After the variable name | automatic | `delim == 3 && (vtype == 1 \|\| vtype == 2)` | Increment | The ++ operator on a counting variable. |  |  | `evt_ParseVariableAssignment.c:64` |
| 3 | After the variable name | automatic | `delim == 5 && (vtype == 1 \|\| vtype == 2)` | Decrement | The -- operator on a counting variable. |  |  | `evt_ParseVariableAssignment.c:72` |
| 4 | After the variable name | automatic |  | No effect | Another delimiter, or ++ and -- on a string or float variable, is ignored without an error. |  |  | `evt_ParseVariableAssignment.c:47` |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `delim` | input | int | 2 | 2 = =, 3 = ++, 5 = -- | Delimiter after the variable (after the index, if one was given). |
| `is_delim` | input | bool | 1 |  | The token after the variable name is a delimiter. |
| `vtype` | input | int | 1 | 1 = int, 2 = byte, 6 = string, 7 = float | Declared type of the script variable, which decides how the value is stored. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `evt_ParseVariableAssignment` | C source | RELOC | GOLDTL `0x00428d50` | [`evt_ParseVariableAssignment.c`](../../../../src/Develop/DieGildeAddOn/game/evt_ParseVariableAssignment.c) |

## Notes

- String elements are 0x60 bytes apart; the index is not range checked in this function.
- The function always returns 0.
- An = on a variable whose type is not 1, 2, 6 or 7 evaluates no expression; the right side is then read token by token by the statement loop (evt_ParseVariableAssignment.c:48-62).
- The type test after an index is not repeated: if the token after the closing bracket is not a delimiter, the switch still reads its number field (evt_ParseVariableAssignment.c:45-47).

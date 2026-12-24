# Incite hatred privilege check

Generated from [`data/lobby/lb-client-hatred-reply-check.json`](../../data/lobby/lb-client-hatred-reply-check.json). Do not edit.

[Atlas](../../README.md) / [lobby](README.md) / [All systems of the game](../app/game-systems.md) / [Multiplayer lobby overview](lobby-overview.md)

Client handler of privilege 37 (generate hatred between 2 people). It looks at a mode from 1 to 4 and at two characters, may open the 'inciting hatred' dialog, and returns a result code.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/lb-client-hatred-reply-check)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 5 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Incite hatred privilege check](../../svg/lobby/lb-client-hatred-reply-check.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Returns 1" as s1
    state "Returns 9" as s2
    state "Returns 2" as s3
    state "Returns 0xa" as s4
    [*] --> s0
    s0 --> s1: call [(mode == 1 || mode == 3) && !kind24]
    s0 --> s2: call [(mode == 1 || mode == 3) && flag200]
    s0 --> s3: call [mode == 1 || mode == 3]
    s0 --> s4: call [(mode == 2 || mode == 4) && flag100 && has_othe…]
    s0 --> s1: call
    s1 --> s0: return
    s2 --> s0: return
    s3 --> s0: return
    s4 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The function is not running. |  |
| Returns 1 | `1` | normal | The default answer: the mode is unknown or a precondition is missing. Game meaning unknown. |  |
| Returns 9 | `9` | normal | Modes 1 and 3 with flag 0x200 set on the character. Game meaning of the flag and the code unknown. |  |
| Returns 2 | `2` | normal | Modes 1 and 3 pass. In mode 3 the player is shown the 'inciting hatred' dialog first, which by its name belongs to the action of stirring up hatred against somebody. |  |
| Returns 0xa | `0xa` | normal | Modes 2 and 4 pass. In mode 4 the 'inciting hatred' dialog is shown first. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | call | `(mode == 1 \|\| mode == 3) && !kind24` | Returns 1 | The character's byte +0x166 is not 0x18. What that byte means is unknown. | `ret = 1` |  | `gm_HandleIncitingHatredPrivilege.c:22` |
| 1 | Idle | call | `(mode == 1 \|\| mode == 3) && flag200` | Returns 9 | The character has flag 0x200. Meaning unknown. | `ret = 9` |  | `gm_HandleIncitingHatredPrivilege.c:25` |
| 2 | Idle | call | `mode == 1 \|\| mode == 3` | Returns 2 | The checks pass. Only mode 3 opens the dialog (gm_HandleIncitingHatredPrivilege.c:27-29). | `ret = 2` | `d2_ShowIncitingHatredDialog` | `gm_HandleIncitingHatredPrivilege.c:30` |
| 3 | Idle | call | `(mode == 2 \|\| mode == 4) && flag100 && has_other && kind24` | Returns 0xa | The second character exists and passes the same byte test. Only mode 4 opens the dialog; mode 2 may format a text instead (gm_HandleIncitingHatredPrivilege.c:44-47). | `ret = 0xa` | `d2_ShowIncitingHatredDialog` | `gm_HandleIncitingHatredPrivilege.c:42` |
| 4 | Idle | call |  | Returns 1 | Any other case, including an unknown mode. | `ret = 1` |  | `gm_HandleIncitingHatredPrivilege.c:50` |
| 5 | Returns 1 | return |  | Idle | The caller gets the default answer 1; its game meaning is unknown. |  |  | `gm_HandleIncitingHatredPrivilege.c:52` |
| 6 | Returns 9 | return |  | Idle | The caller gets the answer 9 for a character with flag 0x200; its game meaning is unknown. |  |  | `gm_HandleIncitingHatredPrivilege.c:25` |
| 7 | Returns 2 | return |  | Idle | The caller gets the answer 2: modes 1 and 3 passed the checks. |  |  | `gm_HandleIncitingHatredPrivilege.c:30` |
| 8 | Returns 0xa | return |  | Idle | The caller gets the answer 0xa: modes 2 and 4 passed the checks. |  |  | `gm_HandleIncitingHatredPrivilege.c:47` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | function called | The caller is not known. |
| `return` | function returns | The result code goes back to the unknown caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 1 | 0..8 | First dword of the second argument. Meaning of 1 to 4 unknown. |
| `kind24` | input | bool | 1 |  | Byte +0x166 of the examined character record equals 0x18. |
| `flag200` | input | bool | 0 |  | Flag 0x200 in the first character's flag word +0x1c8. |
| `flag100` | input | bool | 1 |  | Flag 0x100 in the first character's flag word +0x1c8. |
| `has_other` | input | bool | 1 |  | The second argument holds a character pointer at +0x21c. |
| `ret` | output | int | 1 |  | Return value: 1, 2, 9 or 0xa. What the caller does with it is unknown. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandleIncitingHatredPrivilege` | C source | RELOC | GOLD `0x004f6f10` | [`gm_HandleIncitingHatredPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleIncitingHatredPrivilege.c) |

## Notes

- Addresses: GOLD 0x004f6f10, GOLDTL 0x004f9300, GOLDDETL 0x004e50e0, all RELOC. The privilege table calls it from slot 0x25, see privilege-dispatch.
- When the first character's byte +2 is 6, modes 1 and 3 and mode 2 also format the text at +0x14 of the second argument with text id 0x1dce (gm_HandleIncitingHatredPrivilege.c:18-20 and 44-46). It is the privilege's list entry "Generate hatred between 2 people" (key _PA_UNIQUE_HASS_ERZEUGEN_LISTE), read from the game's text data, so the field holds the menu label of the privilege.
- Unverified: the meaning of the modes, of byte +0x166 == 0x18, of flags 0x100 and 0x200 and of the return codes. The machine records the branch structure only.
- The machine sits in the lobby slice because the function was filed in lobbycommands.c under the name of a server function until 2026-12-25.

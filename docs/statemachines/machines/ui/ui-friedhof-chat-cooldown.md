# Friedhof bystander chat cooldown

Generated from [`data/ui/ui-friedhof-chat-cooldown.json`](../../data/ui/ui-friedhof-chat-cooldown.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md) / [Friedhof action menu](ui-d2-friedhof-actions.md)

While the Friedhof action menu or the Friedhof Kapelle menu is open, every frame calls d3_TriggerFriedhofChatScript. At most once per 4500 game ticks it may start a short chat: unless gm_AllEntitiesControllable is set it gives up in 90 percent of the attempts, then it picks one or two characters of type 0x14 standing in the active scene and calls function 3 of a gfx script with the first character's scene object and a voice code for each speaker.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-friedhof-chat-cooldown)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 5 | `d3_FriedhofChatLastTick` |

Reviewed: a second reader compared every transition with the code.

![Friedhof bystander chat cooldown](../../svg/ui/ui-friedhof-chat-cooldown.svg)

```mermaid
stateDiagram-v2
    state "Waiting" as s0
    state "Attempt" as s1
    [*] --> s0
    s0 --> s0: frame [elapsed ＜ 4500]
    s0 --> s1: frame [elapsed ≥ 4500]
    s1 --> s0: [!all_controllable && roll_skip]
    s1 --> s0: [speakers == 0]
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting |  | initial | Less than 4500 ticks passed since the last attempt, or an attempt just ended; nobody starts talking. |  |
| Attempt |  | choice | The cooldown ran out and the attempt time was stored. The roll and the speaker search decide whether a chat starts. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting | frame | `elapsed < 4500` | Waiting | The cooldown is still running. |  |  | `d3_TriggerFriedhofChatScript.c:33` |
| 1 | Waiting | frame | `elapsed >= 4500` | Attempt | The cooldown is over; the current tick is stored so the next attempt is 4500 ticks away whatever happens now. | `elapsed = 0` |  | `d3_TriggerFriedhofChatScript.c:36` |
| 2 | Attempt | automatic | `!all_controllable && roll_skip` | Waiting | The random roll skips this attempt. |  |  | `d3_TriggerFriedhofChatScript.c:37` |
| 3 | Attempt | automatic | `speakers == 0` | Waiting | No suitable character stands in the scene, so nobody talks. |  |  | `d3_TriggerFriedhofChatScript.c:47` |
| 4 | Attempt | automatic |  | Waiting | One or two different speakers are drawn at random and the chat script runs. A speaker with byte +9 equal to 1 gets voice code 3 or 4 from bit 0 of its id; others get id modulo 3. The second code is -1 when only one speaker exists. When evt_LoadGfxScript returns 0 the speakers are still drawn but no script function runs. |  | `gm_RandomMod` `evt_LoadGfxScript` `evt_CallScriptFunction(s, 3, object, va, vb)` | `d3_TriggerFriedhofChatScript.c:76` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d3_TriggerFriedhofChatScript() | One frame of d2_RunFriedhofActions or d2_RunFriedhofKapelleMenu. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `elapsed` | input | int | 0 | 0.. | gm_GameTicks minus d3_FriedhofChatLastTick, in game ticks. |
| `all_controllable` | input | bool | 0 |  | gm_AllEntitiesControllable: the debug mode where every entity can be controlled. It skips the random roll. |
| `roll_skip` | input | bool | 1 |  | gm_RandomFloat01() returned less than 0.9, which happens in 90 percent of the attempts. |
| `speakers` | input | int | 0 | 0..32 | Number of context characters (ch_ContextCharacters) of type 0x14 whose scene object is in the active scene. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_TriggerFriedhofChatScript` | C source | RELOC | GOLDDETL `0x005761b0` | [`d3_TriggerFriedhofChatScript.c`](../../../../src/Develop/Units/d3/d3_TriggerFriedhofChatScript.c) |

## Notes

- The script is locations\friedhof\gespraeche.esc (push 0x00653b68 at 0x005762ca in GOLDDETL). Counterparts (RELOC): GOLD 0x00587f60, GOLDTL 0x00590500.
- The 4500 tick compare is unsigned (d3_TriggerFriedhofChatScript.c:33).
- Both menu loops pass an argument that the function does not take; the C body has no parameters. The function is cdecl and ends with a plain ret (GOLDDETL 0x005762f9), so the caller removes the extra argument and it is ignored.

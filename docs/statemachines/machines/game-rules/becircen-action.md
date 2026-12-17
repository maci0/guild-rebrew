# Becircen action

Generated from [`data/game-rules/becircen-action.json`](../../data/game-rules/becircen-action.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Crimes, privileges and laws](map-game-rules-law.md) / [Privileg handler dispatch](privilege-dispatch.md) / [Privileg request protocol](privilege-request.md)

Becircen (charm) raises a target's favor toward the actor for 1 to 5 points. NPCs apply it from the request. The player opens a target picker whose callback d2_ShowBecircenDialog finishes the action.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/becircen-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 4 | 7 |  |

![Becircen action](../../svg/game-rules/becircen-action.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "NPC or player" as s1
    state "Target picker open" as s2
    state "Returned" as s3
    [*] --> s0
    s0 --> s1: start
    s1 --> s3: [!is_player && (ap ＜ amount || amount ＜ 1 || amo…]
    s1 --> s3: [!is_player && !target_found]
    s1 --> s3: [!is_player]
    s1 --> s2
    s2 --> s3: picked
    s2 --> s3: picker-cancelled
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The action has not been started. |  |
| NPC or player |  | choice | AI persons act at once from the request data. The human player is asked through the interface. |  |
| Target picker open |  | normal | The player chooses whom to charm. Query kind 6, mask gm_TargetPersonTypeMask, title text 0x1dae. |  |
| Returned |  | final | The action function has returned to the privilege handler. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | start |  | NPC or player | An office holder starts Becircen (charm). |  |  | `gm_HandleBecircen.c:25` |
| 1 | NPC or player | automatic | `!is_player && (ap < amount \|\| amount < 1 \|\| amount > 5)` | Returned | The AI asked for fewer than 1, more than 5, or more action points than the person has. The AI sent a request the action cannot carry out. Code 0x60 reports the rejection to the AI caller; the meaning of its two bits was not established. | `ret = 0x60` |  | `gm_HandleBecircen.c:35` |
| 2 | NPC or player | automatic | `!is_player && !target_found` | Returned | The person the AI wanted to charm no longer exists. The AI sent a request the action cannot carry out. Code 0x60 reports the rejection to the AI caller; the meaning of its two bits was not established. | `ret = 0x60` |  | `gm_HandleBecircen.c:39` |
| 3 | NPC or player | automatic | `!is_player` | Returned | The AI person charms the target: the points are spent and the target's favor toward the person rises by the computed amount. Code 0x10 tells the AI caller the action was carried out. | `ap -= amount`<br>`ret = 0x10` | `gm_CalcBecircenFavor` `cm_RequestModifyHealth` `cm_RequestCopyEntityData` | `gm_HandleBecircen.c:43` |
| 4 | NPC or player | automatic |  | Target picker open | The human player is shown the list of persons to pick a target. |  | `d2_OpenTargetPicker` | `gm_HandleBecircen.c:62` |
| 5 | Target picker open | picked |  | Returned | The player chose a target. The picker's callback d2_ShowBecircenDialog asks for the points and applies the favor gain. | `ret = 1` | `d2_ShowBecircenDialog` | `gm_HandleBecircen.c:63` |
| 6 | Target picker open | picker-cancelled |  | Returned | The player left the picker. Nothing happens. | `ret = 0` |  | `gm_HandleBecircen.c:66` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | gm_HandleBecircen(entity, request) | The Becircen privilege handler runs the action. |
| `picked` | target picked | d2_OpenTargetPicker returns nonzero: the player chose a person. |
| `picker-cancelled` | picker cancelled | The player left the target picker without a choice. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_player` | input | bool | 1 |  | Entity kind byte +2 is 6 or 7 (human player, local or remote). |
| `ap` | input | int | 9 | 0..20 | Entity field +0x194, action points. |
| `amount` | input | int | 1 | 0..8 | Request field +4, the action points the AI wants to spend. |
| `target_found` | input | bool | 1 |  | gm_LookupEntityRecordById(request +0x214) is not null: the person to charm exists. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandleBecircen` | C source | RELOC | GOLDTL `0x005d70c0` | [`gm_HandleBecircen.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleBecircen.c) |

## Notes

- d2_ShowBecircenDialog (the player side dialog and favor change) was not read.

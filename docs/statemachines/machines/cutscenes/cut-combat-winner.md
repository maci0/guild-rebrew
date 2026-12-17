# Deciding a battle

Generated from [`data/cutscenes/cut-combat-winner.json`](../../data/cutscenes/cut-combat-winner.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md) / [Battle screen loop](cut-combat-tactical-loop.md)

Finds the side that has lost a battle. A side loses when none of its fighters can stand, and the attacked side also loses when the aggressor holds every conquest point. The loser then gives up on all machines.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-combat-winner)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Deciding a battle](../../svg/cutscenes/cut-combat-winner.svg)

```mermaid
stateDiagram-v2
    state "Undecided" as s0
    state "Counting" as s1
    state "Surrender sent" as s2
    state "Decided" as s3
    [*] --> s0
    s0 --> s1: frame
    s1 --> s2: [flags_total != 0 && flags_held == flags_total]
    s1 --> s2: [raid_fighters ≤ 0]
    s1 --> s2: [own_fighters ≤ 0]
    s1 --> s0
    s2 --> s3: confirmed
    s0 --> s3: confirmed
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Undecided |  | initial | Both sides can still win. |  |
| Counting |  | choice | The host counts who is left. |  |
| Surrender sent |  | normal | The losing side is ordered to give up (slot order 5). Until cut_CombatCancelledEntity is set, the host counts again every frame and sends the order again. |  |
| Decided |  | final | The loser is known and stays the loser. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Undecided | frame |  | Counting | The host counts fighters and conquest points. |  |  | `cut_ResolveCombatWinner.c:62` |
| 1 | Counting | automatic | `flags_total != 0 && flags_held == flags_total` | Surrender sent | The aggressor has taken every conquest point. The building falls, whoever is still standing. | `loser = 2` | `cm_SendUpdateCutsceneEntitySlot` | `cut_ResolveCombatWinner.c:102` |
| 2 | Counting | automatic | `raid_fighters <= 0` | Surrender sent | No man of the aggressor is left standing. | `loser = 1` | `cm_SendUpdateCutsceneEntitySlot` | `cut_ResolveCombatWinner.c:82` |
| 3 | Counting | automatic | `own_fighters <= 0` | Surrender sent | No defender is left standing. | `loser = 2` | `cm_SendUpdateCutsceneEntitySlot` | `cut_ResolveCombatWinner.c:85` |
| 4 | Counting | automatic |  | Undecided | Both sides can go on fighting. |  |  | `cut_ResolveCombatWinner.c:107` |
| 5 | Surrender sent | confirmed |  | Decided | The surrender is carried out and the battle ends. |  |  | `cut_ResolveCombatWinner.c:58` |
| 6 | Undecided | confirmed |  | Decided | A surrender that arrives from elsewhere (cut_CancelActorActions, run by cutscene action 7) ends the battle too: once cut_CombatCancelledEntity is set, that entity is returned before any counting. |  |  | `cut_ResolveCombatWinner.c:58` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | Check | The host checks the battle, once per frame. |
| `confirmed` | Surrender received | The surrender order has reached the battle and the fighter task gives up. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `own_fighters` | input | int | 4 | 0..16 | Living, standing fighters of the attacked party (list +0x80). |
| `raid_fighters` | input | int | 4 | 0..16 | Living, standing fighters of the aggressor (list +0xc0). |
| `flags_total` | input | int | 0 | 0..16 | Conquest points (objects named sp_CONQUER) on the map. |
| `flags_held` | input | int | 0 | 0..16 | Conquest points held by men of the aggressor. |
| `loser` | output | int | 0 | 0 = nobody yet, 1 = aggressor, 2 = attacked party | The side that gives up. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_ResolveCombatWinner` | C source | RELOC | GOLDTL `0x004d4f30` | [`cut_ResolveCombatWinner.c`](../../../../src/Develop/DieGildeAddOn/game/cut_ResolveCombatWinner.c) |

## Notes

- The symbol names are reversed: cut_CombatDefenderEntity is the party that started the fight and cut_CombatAttackerEntity is the attacked one. The roles come from the combat start dialog and the arena setup.

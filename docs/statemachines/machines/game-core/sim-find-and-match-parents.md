# Random parent pair search

Generated from [`data/game-core/sim-find-and-match-parents.json`](../../data/game-core/sim-find-and-match-parents.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Spieler (character) slot lifecycle](gm-spieler-slot-lifecycle.md) / [Citizen creation by flags](sim-create-citizen.md)

Picks a mother and a father for a new citizen by trying random slots, up to 16 tries each. A candidate must be alive, adult and of a role below 6, and the more children it already has the less likely it is accepted. The child is then created from the pair.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/sim-find-and-match-parents)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 5 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Random parent pair search](../../svg/game-core/sim-find-and-match-parents.svg)

```mermaid
stateDiagram-v2
    state "Looking for first parent" as s0
    state "Looking for second parent" as s1
    state "Create the child" as s2
    state "Child slot returned" as s3
    state "No parent found" as s4
    [*] --> s0
    s0 --> s1: try [slot_used && eligible && roll_ok]
    s0 --> s4: try [attempts ≥ 0xf && slot_used && !eligible]
    s0 --> s1: try [attempts ≥ 0xf]
    s0 --> s0: try [!slot_used]
    s0 --> s0: try
    s1 --> s2: try [slot_used && eligible && roll_ok]
    s1 --> s4: try [attempts ≥ 0xf && slot_used && !eligible]
    s1 --> s2: try [attempts ≥ 0xf]
    s1 --> s1: try [!slot_used]
    s1 --> s1: try
    s2 --> s3
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Looking for first parent |  | initial | Random slots are tried for the first parent. |  |
| Looking for second parent |  | normal | Random slots are tried for the second parent, with the shrunken index bound carried over. |  |
| Create the child |  | choice | Both picks are made and the child is requested. |  |
| Child slot returned |  | final | The allocator was called with both parent ids, the wanted age and random gender. |  |
| No parent found |  | final | The search gave up and no child is created. The function returns 0, which its callers do not tell apart from slot 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Looking for first parent | try | `slot_used && eligible && roll_ok` | Looking for second parent | A suitable adult accepted by the family size roll becomes the first parent. | `attempts = 0` | `gm_RandomMod` | `sim_FindAndMatchParents:40` |
| 1 | Looking for first parent | try | `attempts >= 0xf && slot_used && !eligible` | No parent found | The sixteenth try hit an unsuitable person, so there is no first parent. |  | `gm_RandomMod` | `sim_FindAndMatchParents:49` |
| 2 | Looking for first parent | try | `attempts >= 0xf` | Looking for second parent | The tries ran out on an empty slot or a failed roll. The code keeps that last pick as first parent anyway, a quirk of the original. | `attempts = 0` | `gm_RandomMod` | `sim_FindAndMatchParents:22` |
| 3 | Looking for first parent | try | `!slot_used` | Looking for first parent | An empty slot: the search range shrinks towards the low, populated slots. | `attempts++`<br>`limit = limit * 3 / 4` | `gm_RandomMod` | `sim_FindAndMatchParents:26` |
| 4 | Looking for first parent | try |  | Looking for first parent | The candidate is unsuitable or lost the roll, try again. | `attempts++` | `gm_RandomMod` | `sim_FindAndMatchParents:44` |
| 5 | Looking for second parent | try | `slot_used && eligible && roll_ok` | Create the child | A suitable adult becomes the second parent. |  | `gm_RandomMod` | `sim_FindAndMatchParents:71` |
| 6 | Looking for second parent | try | `attempts >= 0xf && slot_used && !eligible` | No parent found | The sixteenth try hit an unsuitable person, so there is no second parent. |  | `gm_RandomMod` | `sim_FindAndMatchParents:80` |
| 7 | Looking for second parent | try | `attempts >= 0xf` | Create the child | The tries ran out. The last pick is used anyway. |  | `gm_RandomMod` | `sim_FindAndMatchParents:53` |
| 8 | Looking for second parent | try | `!slot_used` | Looking for second parent | An empty slot shrinks the search range. | `attempts++`<br>`limit = limit * 3 / 4` | `gm_RandomMod` | `sim_FindAndMatchParents:57` |
| 9 | Looking for second parent | try |  | Looking for second parent | The candidate is unsuitable or lost the roll, try again. | `attempts++` | `gm_RandomMod` | `sim_FindAndMatchParents:75` |
| 10 | Create the child | automatic |  | Child slot returned | The child is created. If a pick was an empty slot its id is -1 and the allocator falls back to a parentless person. | `ret = 1` | `gm_AllocClientSpieler` `gm_AllocSpieler` | `sim_FindAndMatchParents:84` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `try` | one random pick | One random slot is drawn and tested. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slot_used` | input | bool | 1 |  | The random slot holds a character. |
| `eligible` | input | bool | 1 |  | Role below 6, age at least the adult age (+0x20) and alive. |
| `roll_ok` | input | bool | 1 |  | A roll of 1..256 is below the weight for the candidate's number of children: 96, 75, 40, 23, 9, 0 for 0 to 5 children. |
| `attempts` | internal | int | 0 | 0..16 | Tries used in the current search. |
| `limit` | internal | int | 768 |  | Upper bound of the random slot index. Shrinks to three quarters on every empty slot hit. |
| `ret` | output | bool | 0 |  | 1 when a child was requested from the allocator. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `sim_FindAndMatchParents` | C source | RELOC | GOLDTL `0x004ffd90` | [`sim.c`](../../../../src/Develop/DieGildeAddOn/game/sim.c) |
| `sim_FindAndMatchParents` | C source | RELOC | SERVER `0x100151e0` | [`sim.c`](../../../../src/Develop/DieGildeAddOn/game/sim.c) |

## Notes

- Nothing prevents both picks from being the same slot, and gender is not tested.
- References are for the client body. The server body (SERVER.sim_FindAndMatchParents) differs only in calling gm_AllocSpieler.
- GoldTL reachability: the only direct caller of sim_CreateCitizen passes flags 6 at 0x004cbe8f. The parent branch requires bit 0 (0x00500585), so GoldTL employment bypasses it.

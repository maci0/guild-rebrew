# Citizen creation by flags

Generated from [`data/game-core/sim-create-citizen.json`](../../data/game-core/sim-create-citizen.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Spieler (character) slot lifecycle](gm-spieler-slot-lifecycle.md)

Creates a citizen for the simulation. Bit 0 of the flags asks for a child of two random existing citizens, otherwise a parentless person is generated. Bit 1 overrides occupation and worker role of the child. Bit 2, on the clients, also places the new figure in a building.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/sim-create-citizen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 12 |  |

Reviewed: a second reader compared every transition with the code.

![Citizen creation by flags](../../svg/game-core/sim-create-citizen.svg)

```mermaid
stateDiagram-v2
    state "Read flags" as s0
    state "Born to two citizens" as s1
    state "Generated without parents" as s2
    state "Force occupation and role" as s3
    state "Place figure in building" as s4
    state "Record returned" as s5
    state "Null returned" as s6
    [*] --> s0
    s0 --> s1: step [(flags & 1) != 0]
    s0 --> s2: step
    s1 --> s6: step [parents_found && !alloc_ok]
    s1 --> s3: step [(flags & 2) != 0]
    s1 --> s4: step [(flags & 4) != 0 && is_client]
    s1 --> s5: step
    s3 --> s4: step [(flags & 4) != 0 && is_client]
    s3 --> s5: step
    s2 --> s6: step [!alloc_ok]
    s2 --> s4: step [(flags & 4) != 0 && is_client]
    s2 --> s5: step
    s4 --> s5: step
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Read flags |  | initial | The caller wants a new citizen and says how it should come about. |  |
| Born to two citizens |  | normal | Two existing adults are picked at random as mother and father. | [Random parent pair search](sim-find-and-match-parents.md) |
| Generated without parents |  | normal | A person of the given role, age, occupation and worker role is generated, with random gender. |  |
| Force occupation and role |  | normal | The child gets the worker role and occupation the caller asked for, replacing what it was created with. |  |
| Place figure in building |  | normal | Client only. The citizen's figure is spawned in the given building at the building's main object. |  |
| Record returned |  | final | The citizen exists. |  |
| Null returned |  | final | No citizen was created. The servers log 'sim_CreateCitizen(): could not alloc spieler'. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Read flags | step | `(flags & 1) != 0` | Born to two citizens | The citizen is to be a child of residents. |  |  | `SERVER.sim_CreateCitizen:14` |
| 1 | Read flags | step |  | Generated without parents | The citizen is to be generated from scratch. |  |  | `SERVER.sim_CreateCitizen:25` |
| 2 | Born to two citizens | step | `parents_found && !alloc_ok` | Null returned | Both parents were found but no character slot is free. When no parents are found the routine does not fail: sim_FindAndMatchParents returns 0, and slot 0 takes the other exits as if it were the new child. |  | `sim_FindAndMatchParents` | `SERVER.sim_CreateCitizen:16` |
| 3 | Born to two citizens | step | `(flags & 2) != 0` | Force occupation and role | The child exists and the caller wants a specific job for it. |  | `sim_FindAndMatchParents` | `SERVER.sim_CreateCitizen:19` |
| 4 | Born to two citizens | step | `(flags & 4) != 0 && is_client` | Place figure in building | The child exists and is to appear in a building. |  | `sim_FindAndMatchParents` | `sim_CreateCitizen:30` |
| 5 | Born to two citizens | step |  | Record returned | The child is born and needs no special job or place. | `ret = 1` | `sim_FindAndMatchParents` | `SERVER.sim_CreateCitizen:40` |
| 6 | Force occupation and role | step | `(flags & 4) != 0 && is_client` | Place figure in building | Job set, the figure is to appear in a building. |  |  | `sim_CreateCitizen:30` |
| 7 | Force occupation and role | step |  | Record returned | The child has the requested job and is returned. | `ret = 1` |  | `SERVER.sim_CreateCitizen:40` |
| 8 | Generated without parents | step | `!alloc_ok` | Null returned | The town is full: no free character slot is left for a new person. |  | `gm_AllocSpieler` | `SERVER.sim_CreateCitizen:37` |
| 9 | Generated without parents | step | `(flags & 4) != 0 && is_client` | Place figure in building | The person exists and is to appear in a building. |  | `gm_AllocSpieler` | `sim_CreateCitizen:30` |
| 10 | Generated without parents | step |  | Record returned | The new person lives in the town and needs no special place. | `ret = 1` | `gm_AllocSpieler` | `SERVER.sim_CreateCitizen:40` |
| 11 | Place figure in building | step |  | Record returned | The figure stands in the building, if a building was given and it has a main object. | `ret = 1` | `sim_StartEntityQueryByType` `init_SpawnBuildingCharacter` | `sim_CreateCitizen:35` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | next step | One step of the routine. The code runs all steps in one call, the event only lets the simulator walk them. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `flags` | input | int | 0 | 0..7 | Bit 0 from parents, bit 1 set role and occupation, bit 2 spawn in building. |
| `is_client` | input | bool | 1 |  | Client build. |
| `alloc_ok` | input | bool | 1 |  | The allocator returns a slot (not 0xffff). |
| `parents_found` | input | bool | 1 |  | sim_FindAndMatchParents found both parents within its 16 tries each. When it did not, it returns 0, not 0xffff, so the caller goes on with slot 0. |
| `ret` | output | bool | 0 |  | 1 when a slot record is returned. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `sim_CreateCitizen` | C source | RELOC | SERVER `0x10015500` | [`sim.c`](../../../../src/Develop/DieGildeAddOn/game/sim.c) |
| `sim_CreateCitizen` | C source | RELOC | GOLDTL `0x00500580` | [`sim.c`](../../../../src/Develop/DieGildeAddOn/game/sim.c) |
| `sim_CreateCitizen` | C source | RELOC | GOLD `0x004fddb0` | [`sim.c`](../../../../src/Develop/DieGildeAddOn/game/sim.c) |

## Sub-machines

- [Random parent pair search](sim-find-and-match-parents.md): Picks a mother and a father for a new citizen by trying random slots, up to 16 tries each. A candidate must be alive, adult and of a role below 6, and the more children it already has the less likely it is accepted. The child is then created from the pair.

## Notes

- The server version ignores its workplace argument and bit 2 (SERVER.sim_CreateCitizen:12).
- sim_FindAndMatchParents returns 0 when it finds no mother or no father (SERVER.sim_FindAndMatchParents:47, SERVER.sim_FindAndMatchParents:76, sim_FindAndMatchParents:49, sim_FindAndMatchParents:80), and the callers test only for 0xffff. The record of slot 0 is then returned as the new citizen, and with bit 1 set its worker role and occupation are overwritten.
- The clients allocate through gm_AllocClientSpieler. The flag handling is the same in all three bodies.
- GoldTL reachability: the only direct caller of sim_CreateCitizen passes flags 6 at 0x004cbe8f. The parent branch requires bit 0 (0x00500585), so GoldTL employment bypasses it.

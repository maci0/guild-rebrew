# Ambient animal slot

Generated from [`data/game-rules/ambient-animal-slot.json`](../../data/game-rules/ambient-animal-slot.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md)

Life of one of the 32 decorative animals in the city view (dogs, cats, cows, sheep, other livestock, birds). gm_UpdateAmbientAnimals spawns at most one animal every 350 ticks and updates one slot per call in rotation. An animal is marked for removal in winter or once it is old enough, and a marked animal is removed when it is not visible, in winter, or while more animals exist than the detail setting allows.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ambient-animal-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 4 | 8 | `gm_AmbientAnimals[i].objekt, .done` |

Reviewed: a second reader compared every transition with the code.

![Ambient animal slot](../../svg/game-rules/ambient-animal-slot.svg)

```mermaid
stateDiagram-v2
    state "Free" as s0
    state "Roaming" as s1
    state "Removal check" as s2
    state "Marked for removal" as s3
    [*] --> s0
    s0 --> s1: tick [spawn_due && spawn_roll ＞ active && season != 3…]
    s0 --> s0: tick
    s1 --> s2: cursor [season == 3]
    s1 --> s2: cursor [age ＞ 0x834 && retire_roll]
    s1 --> s1: cursor
    s2 --> s0: [off_screen || season == 3 || active ＞ limit]
    s2 --> s3
    s3 --> s2: cursor
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Free | `objekt == 0` | initial | The slot holds no animal. |  |
| Roaming | `objekt != 0, done == 0` | normal | The animal walks around the city. Cats and dogs use anm_UpdateCat, farm animals anm_UpdateSheep, birds gm_InitAmbientBirds. |  |
| Removal check |  | choice | Same cursor visit: a marked animal is tested for removal right after it was marked or updated. |  |
| Marked for removal | `done == 1` | normal | The animal should go but is still on screen; it is removed when the player cannot see it pop out. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Free | tick | `spawn_due && spawn_roll > active && season != 3 && kind != 5 && kind != 2` | Roaming | A new animal appears. The spawn roll gets harder the more animals already exist, and nothing spawns in winter. | `active++` | `gm_AllocAmbientAnimalSlot` `gm_SpawnAmbientCat` `ch_SpawnAmbientDog` `gm_SpawnAmbientSheep` `ch_SpawnAmbientCow` `ch_SpawnAmbientLivestock` | `gm_UpdateAmbientAnimals.c:47` |
| 1 | Free | tick |  | Free | No spawn this call: not due, unlucky roll, winter, or kind 5 was rolled. |  |  | `gm_UpdateAmbientAnimals.c:71` |
| 2 | Roaming | cursor | `season == 3` | Removal check | The animal gets its movement update and is marked to leave because it is winter. |  | `anm_UpdateCat` `anm_UpdateSheep` `gm_InitAmbientBirds` | `gm_UpdateAmbientAnimals.c:92` |
| 3 | Roaming | cursor | `age > 0x834 && retire_roll` | Removal check | The animal gets its movement update and is marked to leave because the game clock has passed twice its creation tick plus 2100 ticks (the formula looks like a random test but the integer division makes it a fixed threshold). |  | `anm_UpdateCat` `anm_UpdateSheep` `gm_InitAmbientBirds` | `gm_UpdateAmbientAnimals.c:98` |
| 4 | Roaming | cursor |  | Roaming | The animal gets its movement update and stays. |  | `anm_UpdateCat` `anm_UpdateSheep` `gm_InitAmbientBirds` | `gm_UpdateAmbientAnimals.c:75` |
| 5 | Removal check | automatic | `off_screen \|\| season == 3 \|\| active > limit` | Free | The marked animal is removed: it is not visible, it is winter, or there are more animals than the detail setting allows. | `active--` | `gm_DestroyAmbientAnimal` `ch_DestroyCharacter` | `gm_UpdateAmbientAnimals.c:110` |
| 6 | Removal check | automatic |  | Marked for removal | The marked animal is still visible and within the budget, so it stays until a later cursor visit. |  |  | `gm_UpdateAmbientAnimals.c:101` |
| 7 | Marked for removal | cursor |  | Removal check | A marked animal still gets its movement update on each cursor visit, then the removal test runs again. |  | `anm_UpdateCat` `anm_UpdateSheep` `gm_InitAmbientBirds` | `gm_UpdateAmbientAnimals.c:75` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | gm_UpdateAmbientAnimals(), spawn part | Called from the city view update; may spawn into this slot. |
| `cursor` | Retire cursor reaches this slot | Every call handles the slot at gm_AmbientAnimalRetireCursor and then moves the cursor on. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `season` | input | int | 0 | 0..3 | gm_GetSeason(gm_GameTime); 3 is winter. |
| `limit` | input | int | 32 | 0 = details off, 16 = medium, 32 = high | Animal budget from the graphics detail setting: 0, 16 or 32. |
| `spawn_due` | input | bool | 0 |  | More than 0x15e (350) ticks passed since the last spawn attempt. |
| `spawn_roll` | input | int | 0 | -32..31 | gm_RandomMod(limit * 2) - limit; must exceed the active count. |
| `kind` | input | int | 0 | 0 = dog, 1 = cat, 2 = birds, 3 = cow, 4 = sheep, 5 = none, 6 = livestock 6, 7 = livestock 7 | Rolled kind: when gm_RandomMod(100) > 30 (69 of 100 values) gm_RandomMod(5) + 3 gives 3 to 7, else gm_RandomMod(2) gives 0 or 1. |
| `age` | input | int | 0 | 0..100000 | Ticks since the slot was allocated. |
| `retire_roll` | input | bool | 0 |  | The retirement test gm_RandomFloat01() > (created + 0x834) / (now - (created + 0x834)) passed. The quotient is an unsigned integer division, so the test fails while now <= 2 * (created + 0x834) and passes (unless rand() returned 0) once now is larger. created and now are absolute gm_GameTicks values, so the test is a time threshold, not a chance. |
| `off_screen` | input | bool | 0 |  | Bit 0x40 of the render node flags of the animal is set. Read as "not visible"; the bit name is not established. |
| `active` | internal | int | 0 | 0..64 | gm_ActiveAmbientAnimalCount. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UpdateAmbientAnimals` | C source | RELOC | GOLDTL `0x004bbd70` | [`gm_UpdateAmbientAnimals.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateAmbientAnimals.c) |
| `gm_AllocAmbientAnimalSlot` | C source | RELOC | GOLDTL `0x004bc010` | [`gm_AllocAmbientAnimalSlot.c`](../../../../src/Develop/DieGildeAddOn/game/gm_AllocAmbientAnimalSlot.c) |
| `gm_DestroyAmbientAnimal` | C source | RELOC | GOLDTL `0x004bc060` | [`gm_DestroyAmbientAnimal.c`](../../../../src/Develop/DieGildeAddOn/game/gm_DestroyAmbientAnimal.c) |

## Notes

- Kind 5 has no spawn case. gm_AllocAmbientAnimalSlot has already counted the slot by then, so the active count goes up by one without an animal (the slot itself stays free because objekt is still 0).
- Kind 2 (birds) is never produced by the spawn roll in this function; the update switch handles it, so birds are created elsewhere.
- The retirement test is rand01 > (created + 0x834) / (now - (created + 0x834)) in unsigned integer division.
- The render flag byte is at node +0x163d in GoldTL and GOLDDETL and +0x096d in Gold.
- The scene context is switched to the city (context 0) for the call and restored afterwards.
- Lowering the detail setting does not mark animals; it only stops spawning and lets already marked animals go without waiting until they are out of view.

# Queued animal models

Generated from [`data/engine3d/anm-queued-animal-models.json`](../../data/engine3d/anm-queued-animal-models.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md)

Animal models (dog, cat, cow, horse, sheep, pig) are acquired into a queue and handed to gv_SpawnIfPending later. The queue count only grows. In GOLDTL none of the three functions is reached from outside this file.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/anm-queued-animal-models)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 5 | `gm_QueuedAnimalModelCount` |

Not yet reviewed by a second reader.

![Queued animal models](../../svg/engine3d/anm-queued-animal-models.svg)

```mermaid
stateDiagram-v2
    state "Nothing queued" as s0
    state "Models waiting" as s1
    state "Handed over" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: queue
    s1 --> s2: spawn
    s0 --> s0: spawn
    s2 --> s2: spawn
    any_state --> s1: queue-defaults
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Nothing queued |  | initial | No animal model was acquired yet. |  |
| Models waiting |  | normal | The queue holds acquired models that were not handed over yet. |  |
| Handed over |  | normal | All entries were passed on and zeroed, but the count still covers them. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | queue |  | Models waiting | One model is acquired by name and appended at the current count. | `count += 1` | `d3_AcquireModel` | `anm_animal_queue.c:20` |
| 1 | Models waiting | spawn |  | Handed over | Every non-null entry is passed to gv_SpawnIfPending and then set to 0. |  | `gv_SpawnIfPending` | `anm_animal_queue.c:31` |
| 2 | Nothing queued | spawn |  | Nothing queued | With a count of 0 the loop does nothing. |  |  | `anm_animal_queue.c:29` |
| 3 | Handed over | spawn |  | Handed over | The loop walks the zeroed entries and passes nothing on. |  |  | `anm_animal_queue.c:29` |
| 4 | any state | queue-defaults |  | Models waiting | Earlier entries are handed over first when the count is not 0, then seven models are queued: dog (Hund), cat (Katze), cow (Kuh), horse (Pferd), sheep (Schaf), horse again and pig (Schwein). | `count += 7` | `anm_SpawnQueuedAnimals` `anm_QueueAnimalModel` | `anm_animal_queue.c:43` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `queue` | anm_QueueAnimalModel(name) | One animal model is requested by name. |
| `spawn` | anm_SpawnQueuedAnimals() | The queued models are handed to the code that places pending animals. |
| `queue-defaults` | anm_QueueDefaultAnimalModels() | The standard set of farm and pet animals is requested. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | internal | int | 0 | 0..64 | gm_QueuedAnimalModelCount. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `anm_QueueAnimalModel` | C source | RELOC | GOLDTL `0x004bcab0` | [`anm_animal_queue.c`](../../../../src/Develop/Units/d3/anm_animal_queue.c) |
| `anm_SpawnQueuedAnimals` | C source | RELOC | GOLDTL `0x004bcae0` | [`anm_animal_queue.c`](../../../../src/Develop/Units/d3/anm_animal_queue.c) |
| `anm_QueueDefaultAnimalModels` | C source | RELOC | GOLDTL `0x004bcb20` | [`anm_animal_queue.c`](../../../../src/Develop/Units/d3/anm_animal_queue.c) |

## Notes

- The only store to gm_QueuedAnimalModelCount (0x007728f4) in GOLDTL is the increment at 0x004bcad3, so nothing resets the count and each call of anm_QueueDefaultAnimalModels appends 7 more entries behind the zeroed ones. gm_QueuedAnimalModels (0x01006920) is char *[32] (128 bytes), so a fifth call of anm_QueueDefaultAnimalModels would write past its end. No call or stored pointer to anm_QueueDefaultAnimalModels (0x004bcb20) exists in the GOLDTL image, and the other two functions are called only from it, so the queue is unreached code in GOLDTL.
- The three functions have GOLDTL addresses only.

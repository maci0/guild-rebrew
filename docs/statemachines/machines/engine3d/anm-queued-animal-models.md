# Queued animal models

Generated from [`data/engine3d/anm-queued-animal-models.json`](../../data/engine3d/anm-queued-animal-models.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md)

Animal models (dog, cat, cow, horse, sheep, pig) are acquired into a queue, which keeps them in the model cache, and later released again through gv_SpawnIfPending, which calls d3_ReleaseAGFMesh. The queue count only grows. In GOLDTL none of the three functions is reached from outside this file.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/anm-queued-animal-models)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 5 | `gm_QueuedAnimalModelCount` |

Reviewed: a second reader compared every transition with the code.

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
| Handed over |  | normal | All entries were released and zeroed, but the count still covers them. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | queue |  | Models waiting | One model is acquired by name and appended at the current count. | `count += 1` | `d3_AcquireModel` | `anm_animal_queue.c:20` |
| 1 | Models waiting | spawn |  | Handed over | Every non-null entry is passed to gv_SpawnIfPending, which drops one model reference (d3_ReleaseAGFMesh, freeing the model at 0) when the count at +0x1e0 is above 0, and the entry is then set to 0. |  | `gv_SpawnIfPending` `d3_ReleaseAGFMesh` | `anm_animal_queue.c:31` |
| 2 | Nothing queued | spawn |  | Nothing queued | With a count of 0 the loop does nothing. |  |  | `anm_animal_queue.c:29` |
| 3 | Handed over | spawn |  | Handed over | The loop walks the zeroed entries and passes nothing on. |  |  | `anm_animal_queue.c:29` |
| 4 | any state | queue-defaults |  | Models waiting | Earlier entries are released first when the count is not 0, then seven models are queued: dog (Hund), cat (Katze), cow (Kuh), horse (Pferd), sheep (Schaf), horse again and pig (Schwein). | `count += 7` | `anm_SpawnQueuedAnimals` `anm_QueueAnimalModel` | `anm_animal_queue.c:43` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `queue` | anm_QueueAnimalModel(name) | One animal model is requested by name. |
| `spawn` | anm_SpawnQueuedAnimals() | The queued model references are released: each non-null entry whose reference count is above 0 goes to d3_ReleaseAGFMesh. Despite the names nothing is spawned. |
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

## Findings

Native code differs from the recovered C source here.

- gv_SpawnIfPending.c:12 calls gv_SpawnEntities (a SERVER function), but GOLDTL native 0x0044c456 jumps to d3_ReleaseAGFMesh (0x0044a120); the RELOC status hides the wrong call target.

## Notes

- The only store to gm_QueuedAnimalModelCount (0x007728f4) in GOLDTL is the increment at 0x004bcad3, so nothing resets the count and each call of anm_QueueDefaultAnimalModels appends 7 more entries behind the zeroed ones. gm_QueuedAnimalModels (0x01006920) is char *[32] (128 bytes), so a fifth call of anm_QueueDefaultAnimalModels would write past its end. No call or stored pointer to anm_QueueDefaultAnimalModels (0x004bcb20) exists in the GOLDTL image, and the other two functions are called only from it, so the queue is unreached code in GOLDTL.
- The three functions have GOLDTL addresses only.
- d3_AcquireModel raises the model reference count only when it loads the model; a cache hit returns it unchanged (see d3-cached-model-refcount), so releasing a queued model that was already cached drops a reference the queue did not add.

# Scene object binding to a game entity

Generated from [`data/engine3d/d3-bind-entity-scene-object.json`](../../data/engine3d/d3-bind-entity-scene-object.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md)

d3_BindEntitySceneObject names a scene object after its game entity and sets its scene kind. The kind argument selects the Gebaeude (building) or Objekt (object) path; other kinds only link the entity.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-bind-entity-scene-object)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 5 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Scene object binding to a game entity](../../svg/engine3d/d3-bind-entity-scene-object.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not bound" as s0
    state "Bound building (scene_kind 3)" as s1
    state "Bound category 10 building (scene_kind 0)" as s2
    state "Bound Objekt (scene_kind 4)" as s3
    state "Linked without kind change" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: bind [kind == 2 && category != 10 && hidden && !ent_f…]
    any_state --> s1: bind [kind == 2 && category != 10]
    any_state --> s2: bind [kind == 2]
    any_state --> s3: bind [kind == 1]
    any_state --> s4: bind
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not bound |  | initial | The scene object is not yet tied to a game building or item. |  |
| Bound building (scene_kind 3) | `3` | normal | Name 'gb_<prototype name>'. The building record stores the object at +0x61. |  |
| Bound category 10 building (scene_kind 0) | `0` | normal | A building of category 10 is only scenery: the player cannot click it. scene_kind is 0 and pick_mask is cleared. |  |
| Bound Objekt (scene_kind 4) | `4` | normal | Name 'ob_<prototype name>'. |  |
| Linked without kind change |  | normal | The object knows its game entity, but its scene kind was left as loaded because the kind argument was neither building nor item. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | bind | `kind == 2 && category != 10 && hidden && !ent_flag` | Bound building (scene_kind 3) | A building model that was loaded hidden, and whose building flag bit 0 is clear, is made visible with its subtree and becomes a clickable building. | `scene_kind = 3` | `d3_SetSubtreeVisible` `d3_ResolveSceneObjectProtoId` | `d3_BindEntitySceneObject.c:31` |
| 1 | any state | bind | `kind == 2 && category != 10` | Bound building (scene_kind 3) | The model becomes a clickable building named after its building prototype. Its visibility is left as loaded. | `scene_kind = 3` | `d3_ResolveSceneObjectProtoId` | `d3_BindEntitySceneObject.c:28` |
| 2 | any state | bind | `kind == 2` | Bound category 10 building (scene_kind 0) | Category 10 buildings are scenery: they are shown but can never be clicked, so the pick mask is cleared. | `scene_kind = 0` | `d3_ResolveSceneObjectProtoId` | `d3_BindEntitySceneObject.c:34` |
| 3 | any state | bind | `kind == 1` | Bound Objekt (scene_kind 4) | The model becomes a clickable item (Objekt) named after its item prototype. | `scene_kind = 4` | `d3_ResolveSceneObjectProtoId` | `d3_BindEntitySceneObject.c:40` |
| 4 | any state | bind |  | Linked without kind change | Any other kind only records which game entity the model belongs to. |  | `d3_ResolveSceneObjectProtoId` | `d3_BindEntitySceneObject.c:43` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `bind` | d3_BindEntitySceneObject(obj, ent, kind) | A freshly created scene object is tied to the game entity (building, character, cart) it shows. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 2 | 1 = Objekt, 2 = Gebaeude | Third argument. |
| `category` | input | int | 0 |  | Building prototype category. |
| `hidden` | input | bool | 0 |  | Object field +0x218 equals d3_OBJECT_HIDDEN. |
| `ent_flag` | input | bool | 0 |  | Bit 0 (mask 1) of the building byte +0x5a. While set, a hidden model stays hidden. |
| `scene_kind` | output | int | 0 |  | D3_OBJECT.scene_kind after the call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_BindEntitySceneObject` | C source | RELOC | GOLDTL `0x00510820` | [`d3_BindEntitySceneObject.c`](../../../../src/Develop/Units/d3/d3_BindEntitySceneObject.c) |

## Notes

- Every path stores the entity pointer at object +0x204 and, when the +0x1ec block exists, installs d3_DetachEntitySceneSubtree as its first callback. d3_DisposeObject calls that slot.
- No GOLD address is recorded for this function.

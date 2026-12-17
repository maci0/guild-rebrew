# Battle flag point marker

Generated from [`data/engine3d/d3-conquer-flag.json`](../../data/engine3d/d3-conquer-flag.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md)

In battles a flag point is a scene object named in an order record. d3_UpdateConquerFlag keeps a flag model on it in step with the unit that holds the point: a new holder gets a fresh ub_FLUCHTFLAGGE (Fluchtflagge, escape flag) model with a waving animation and the colours of the holder's home building, and a point without holder loses its flag.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-conquer-flag)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 2 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Battle flag point marker](../../svg/engine3d/d3-conquer-flag.svg)

```mermaid
stateDiagram-v2
    state "No flag" as s0
    state "Flag standing" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> any_state: update [!active]
    s1 --> s1: update [has_unit && same_owner]
    any_state --> s1: update [has_unit]
    s1 --> s0: update
    s0 --> s0: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No flag | `+0x208 = 0` | initial | Nobody holds the point and no flag model stands on it. |  |
| Flag standing | `+0x208 = object` | normal | A flag named CONQUER_FLAG waves on the point and can be picked with the mouse. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | update | `!active` | same state | An unused order record is ignored. |  |  | `0x004d87f0` |
| 1 | Flag standing | update | `has_unit && same_owner` | Flag standing | The same unit still holds the point. The status banner text 0x11b8 with the unit's name is shown again, but the flag model is kept. |  | `d3_FindSceneObject` `gm_LookupEntityRecordIn32SlotTable` `io_FormatTextBuffer` `d2_ShowStatusBanner` | `0x004d885e` |
| 2 | any state | update | `has_unit` | Flag standing | A new unit took the point. The old flag is destroyed and a new one is raised at the point, textured by the holder's home building when that is of type 5, 6 or 7. The player sees a banner naming the unit. | `flags_made++` | `d3_FindSceneObject` `gm_LookupEntityRecordIn32SlotTable` `io_FormatTextBuffer` `d2_ShowStatusBanner` `d3_DestroyObject` `d3_TransformPoint` `d3_CreateSceneModelObject` `d3_ApplyObjectAnimation` `SelectTextureSet` | `0x004d88c7` |
| 3 | Flag standing | update |  | No flag | The point is no longer held by anyone, so its flag is removed. |  | `d3_DestroyObject` | `0x004d899c` |
| 4 | No flag | update |  | No flag | Nobody holds the point, so it still shows no flag. |  |  | `0x004d89a6` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateConquerFlag(orderRecord) | Called by the battle code when a flag order is processed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `active` | input | bool | 1 |  | orderRecord[1] is nonzero: the record is in use. |
| `has_unit` | input | bool | 0 |  | orderRecord[0] is not -1: a unit holds the point. |
| `same_owner` | input | bool | 0 |  | The unit equals the owner stored at +0x204 of the point object. |
| `flags_made` | output | int | 0 |  | Flag models created. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateConquerFlag` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004d87f0` | [`d3_UpdateConquerFlag.c`](../../../../src/Develop/Units/d3/d3_UpdateConquerFlag.c) |

## Notes

- C status SIZE_MISMATCH in all editions (GOLD 0x004d7190, GOLDDETL 0x004c54e0). Read from GOLDTL bytes: the point lookup at 0x004d8815, the unit lookup at 0x004d8827, the banner calls at 0x004d884c and 0x004d8856, the owner compare at 0x004d885e, the old flag destroy at 0x004d8875, both object creations at 0x004d88c7 and 0x004d88df, the animation at 0x004d88f9, the texture set at 0x004d8940 and the owner and flag writes at 0x004d8986, 0x004d898c, 0x004d899c and 0x004d89a6.
- The function also ORs 4 into byte +0x8d of the holder's character instance (0x004d883a) and creates a second scene object with an empty model name (string 0x006b5c60) at the same position and rotation (0x004d88df), stored in d3_CombatFlagObjects[cut_CombatUnitCount] (0x009b9e40 indexed by 0x00772f08, 0x004d88f2) without raising cut_CombatUnitCount. The readers of that table (cut_ResolveCombatWinner, gm_LookupEntityRecordIn32SlotTable) loop only below cut_CombatUnitCount and look for "sp_CONQUER" in the object name, so they never see this entry, and the next d3_SpawnCombatFlagObjects call overwrites it. No reader of the value 4 in byte +0x8d was found by grep over src/Develop for byte and word accesses at +0x8c/+0x8d; access through a bitfield struct was not searched, so the purpose of that bit stays open.
- The reading of the record as a flag point held by a unit comes from the names CONQUER_FLAG and FLUCHTFLAGGE and the banner; which battle rule fills the record is not covered by this machine.
- The animation file is sonstiges/anim_FLUCHTFLAGGE.baf.

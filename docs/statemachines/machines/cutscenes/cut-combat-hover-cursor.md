# Mouse pointer on the battle map

Generated from [`data/cutscenes/cut-combat-hover-cursor.json`](../../data/cutscenes/cut-combat-hover-cursor.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md) / [Battle screen loop](cut-combat-tactical-loop.md)

The mouse pointer shows what a click would do with the selected fighters. It is worked out anew every frame.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-combat-hover-cursor)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 5 | 9 | `d2_CursorStateId` |

Reviewed: a second reader compared every transition with the code.

![Mouse pointer on the battle map](../../svg/cutscenes/cut-combat-hover-cursor.svg)

```mermaid
stateDiagram-v2
    state "Normal pointer" as s0
    state "Escape pointer" as s1
    state "Conquest pointer" as s2
    state "Goods pointer" as s3
    state "Weapon pointer" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: ground
    any_state --> s1: exit [selected ＞ 0 && over_button == 0]
    any_state --> s2: point [selected ＞ 0 && over_button == 0]
    any_state --> s3: goods [selected ＞ 0 && over_button == 0]
    any_state --> s4: person [selected ＞ 0 && over_button == 0 && attackable]
    any_state --> s0: exit
    any_state --> s0: point
    any_state --> s0: goods
    any_state --> s0: person
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Normal pointer | `0` | initial | A click orders nothing special. Entry: `cursor = 0`. |  |
| Escape pointer | `28` | normal | A click sends the fighters to the exit. Entry: `cursor = 28`. |  |
| Conquest pointer | `27` | normal | A click lets the fighters take the point. Entry: `cursor = 27`. |  |
| Goods pointer | `14` | normal | A click lets the fighters carry off the goods. Entry: `cursor = 14`. |  |
| Weapon pointer |  | normal | A click attacks the person. The picture shows the weapon. Entry: `cursor = selected > 1 ? 35 : weapon_cursor`. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | ground |  | Normal pointer | The pointer leaves all targets. |  |  | `cut_UpdateCombatHoverTarget.c:79` |
| 1 | any state | exit | `selected > 0 && over_button == 0` | Escape pointer | The selected fighters could leave the battle here. |  |  | `cut_UpdateCombatHoverTarget.c:130` |
| 2 | any state | point | `selected > 0 && over_button == 0` | Conquest pointer | The selected fighters could take this point. |  |  | `cut_UpdateCombatHoverTarget.c:133` |
| 3 | any state | goods | `selected > 0 && over_button == 0` | Goods pointer | The selected fighters could take these goods. |  |  | `cut_UpdateCombatHoverTarget.c:136` |
| 4 | any state | person | `selected > 0 && over_button == 0 && attackable` | Weapon pointer | The selected fighters could attack this person. |  |  | `cut_UpdateCombatHoverTarget.c:145` |
| 5 | any state | exit |  | Normal pointer | Nobody is selected, or a button lies in between. |  |  | `cut_UpdateCombatHoverTarget.c:125` |
| 6 | any state | point |  | Normal pointer | Nobody is selected, or a button lies in between. |  |  | `cut_UpdateCombatHoverTarget.c:125` |
| 7 | any state | goods |  | Normal pointer | Nobody is selected, or a button lies in between. |  |  | `cut_UpdateCombatHoverTarget.c:125` |
| 8 | any state | person |  | Normal pointer | The person is one of the own men, or nobody is selected. |  |  | `cut_UpdateCombatHoverTarget.c:143` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `ground` | Over the ground | Nothing lies under the pointer. |
| `exit` | Over an exit | The pointer is over an object named sp_ESCAPE. |
| `point` | Over a conquest point | The pointer is over an object named sp_CONQUER. |
| `goods` | Over goods | The pointer is over an object named WARE. |
| `person` | Over a person | The pointer is over a character. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `selected` | input | int | 1 | 0..32 | Selected fighters the player may command. Zero while the right shift key is held, because the code does not count them then. |
| `weapon_cursor` | input | int | 35 | 0 = normal pointer, 14 = goods, 24 = Crossbow 0x160, 25 = Bomb 0x174, 26 = Dagger 0x154, 27 = conquest point, 28 = exit, 30 = Poison Dagger 0x16e (lingering damage), 31 = Long Sword 0x158, 33 = Pistol 0x15e, 35 = Rapier 0x156, no weapon, or several fighters, 37 = Pot Grenade 0x176 | Pointer picture of the weapon carried by the last selected fighter. |
| `over_button` | input | bool | 0 |  | The pointer is over a button of the battle display. |
| `attackable` | input | bool | 1 |  | The person under the pointer is not under the control of the player. |
| `cursor` | output | int | 0 | 0 = normal pointer, 14 = goods, 24 = Crossbow 0x160, 25 = Bomb 0x174, 26 = Dagger 0x154, 27 = conquest point, 28 = exit, 30 = Poison Dagger 0x16e (lingering damage), 31 = Long Sword 0x158, 33 = Pistol 0x15e, 35 = Rapier 0x156, no weapon, or several fighters, 37 = Pot Grenade 0x176 | Pointer picture shown (d2_CursorStateId). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_UpdateCombatHoverTarget` | C source | RELOC | GOLDTL `0x004d06d0` | [`cut_UpdateCombatHoverTarget.c`](../../../../src/Develop/DieGildeAddOn/game/cut_UpdateCombatHoverTarget.c) |

## Notes

- Weapon names are from the object prototype data (A_Obj.dat, English name text id * 2 + 0x9a8, read from the game's text data).
- Line 144 would show the weapon pointer over own men with the right shift key, but line 88 counts no selected fighter while the key is held, so that case cannot occur.
- The GOLDDETL build of this function is NEAR_MATCHING; the GOLDTL build used here matches.

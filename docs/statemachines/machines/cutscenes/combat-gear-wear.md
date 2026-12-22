# Combat gear wear

Generated from [`data/cutscenes/combat-gear-wear.json`](../../data/cutscenes/combat-gear-wear.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md)

A fighter's weapons wear out over battles. Attacking sets the fought bit 0x20000000 in +0x1c8. When the combat ends, gm_CheckCombatGearWear rolls 0..9 against the wear counter byte +0x1c5: below it the weapons break and are removed and the counter returns to 0; otherwise the counter rises by one and the fought bit is cleared.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/combat-gear-wear)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 5 | `entity + 0x1c8 & 0x20000000` |

Reviewed: a second reader compared every transition with the code.

![Combat gear wear](../../svg/cutscenes/combat-gear-wear.svg)

```mermaid
stateDiagram-v2
    state "Not fought" as s0
    state "Fought" as s1
    [*] --> s0
    s0 --> s1: attack
    s1 --> s1: attack
    s0 --> s0: combat-end
    s1 --> s1: combat-end [roll ＜ wear]
    s1 --> s0: combat-end [roll ≥ wear]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not fought | `0` | initial | The fighter has not attacked since the last check, so the end of a combat leaves the gear alone. |  |
| Fought | `0x20000000` | normal | The fighter attacked in this combat; the gear is checked when the combat ends. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not fought | attack |  | Fought | Every attack order marks the fighter as having fought. |  | `cm_RequestChangeBits` | `0x004d8c56` |
| 1 | Fought | attack |  | Fought | The combat task step sets the same bit again for its attacks (three call sites, 0x004d93bc, 0x004d95d5, 0x004d9696). |  | `cm_RequestChangeBits` | `0x004d93bc` |
| 2 | Not fought | combat-end |  | Not fought | A fighter who did not attack keeps his gear and his wear counter. | returns `0` |  | `gm_CheckCombatGearWear.c:40` |
| 3 | Fought | combat-end | `roll < wear` | Fought | The gear breaks: every weapon item is removed from the inventory and the counter is reset. A player owner gets message 0x1bca naming the broken weapon. The fought bit stays set. | `wear = 0`<br>returns `1` | `gm_RemoveSpecialTableItems` `cm_RequestChangeAttribute` `gm_GetEquippedCombatGear` `io_FormatTextBuffer` `he_PostEntityMessage` | `gm_CheckCombatGearWear.c:44` |
| 4 | Fought | combat-end | `roll >= wear` | Not fought | The gear holds but wears a little more, and the fighter is marked as not having fought. | `wear = wear + 1`<br>returns `0` | `cm_RequestChangeAttribute` `cm_RequestChangeBits` | `gm_CheckCombatGearWear.c:74` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `attack` | Fighter attacks | cut_ExecuteCombatAttack or the combat task step in gm_UpdateTaskProgress issues an attack for the fighter. |
| `combat-end` | gm_CheckCombatGearWear(fighter) | Run when a combat ends. After a shown fight d2_ShowCombatEndCutscene checks both teams (+0x80, then +0xc0), but only on the machine that owns the cutscene (0x004d6203, calls 0x004d6231 and 0x004d625f). After an auto-resolved fight cut_RunCombatCutscene checks party two and then looks up party two's fighter again for each used slot of party one, so party one's gear is not checked there (cut_RunCombatCutscene.c:236-245). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `wear` | internal | int | 0 | 0..255 | Wear counter byte +0x1c5 of the fighter, saved with the game. Each battle survived without breakage adds one, so the chance of breaking is wear in 10 per battle. |
| `roll` | input | int | 0 | 0..9 | gm_RandomMod(10) drawn once per check. |
| `owner_is_player` | input | bool | 1 |  | The fighter's home building has an owner slot of kind 6 or 7 (a player dynasty). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_CheckCombatGearWear` | C source | RELOC | GOLDTL `0x004ce740` | [`gm_CheckCombatGearWear.c`](../../../../src/Develop/DieGildeAddOn/game/gm_CheckCombatGearWear.c) |
| `cut_ExecuteCombatAttack` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004d89c0` | [`cut_ExecuteCombatAttack.c`](../../../../src/Develop/DieGildeAddOn/game/cut_ExecuteCombatAttack.c) |
| `gm_UpdateTaskProgress` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004d8d00` | [`gm_UpdateTaskProgress.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateTaskProgress.c) |

## Notes

- The counter update is a packet field delta: the break path adds -wear and the survive path adds 1.
- On breakage the fought bit 0x20000000 is not cleared, so the next combat end checks the gear again even without a new attack, now with wear 0, which cannot break.
- gm_RemoveSpecialTableItems sends every inventory item that has a weapon spec away with cm_SendSellObjekt(-1, entity, id, quantity).
- The message is sent only when gm_GetEquippedCombatGear still returns a spec with a nonzero id at +0; text id is id * 2 + 0x9a8.

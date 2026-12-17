# Gear 0x172 visibility

Generated from [`data/characters/ch-context-stealth-visibility.json`](../../data/characters/ch-context-stealth-visibility.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Context character update (Gold combat scene)](ch-context-characters-update.md)

A context character whose equipped combat gear has kind 0x172 is drawn half transparent for a player who controls it, fades in for others as an opposing character comes closer than 100 units, and is invisible otherwise. The state is recomputed on every call.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-context-stealth-visibility)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Gear 0x172 visibility](../../svg/characters/ch-context-stealth-visibility.svg)

```mermaid
stateDiagram-v2
    state "No gear effect" as s0
    state "Half transparent for the controlling player" as s1
    state "Revealed by a close opponent" as s2
    state "Invisible" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: update [!has_gear]
    any_state --> s1: update [controlled]
    any_state --> s2: update [nearest ＜ 100]
    any_state --> s3: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No gear effect |  | initial | Characters without the gear are not touched. |  |
| Half transparent for the controlling player | `alpha 0x80` | normal | The player who controls the character sees it half transparent. |  |
| Revealed by a close opponent | `alpha 255 - distance * 2.55` | normal | An opposing character is close, so the wearer shows through more the closer the opponent is. |  |
| Invisible | `subtree hidden` | normal | Other players do not see the character at all. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | update | `!has_gear` | No gear effect | The character does not wear the special gear and is drawn as usual. |  |  | `0x004cf0d4` |
| 1 | any state | update | `controlled` | Half transparent for the controlling player | The viewing player controls the wearer, so it stays visible as a half transparent figure. | `alpha = 128` | `gm_GetEntityControlMask` `d3_SetSubtreeVisible` `d3_ChangeObjectTransparency` | `0x004cf12a` |
| 2 | any state | update | `nearest < 100` | Revealed by a close opponent | An opponent came close enough to notice the wearer, so it fades into view. | `alpha = 255 - nearest * 255 / 100` | `gm_EntitiesDifferByOwnerPtr` `gm_GetCharacterDistFromTarget` `d3_SetSubtreeVisible` `d3_ChangeObjectTransparency` | `0x004cf247` |
| 3 | any state | update |  | Invisible | No opponent is close, so the wearer is invisible to players who do not control it. |  | `d3_SetSubtreeVisible` | `0x004cf1e1` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | ch_UpdateContextCharacters() pass | The per frame context character update recomputes how the gear wearer is drawn. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_gear` | input | bool | 1 |  | gm_GetEquippedCombatGear returned gear of kind 0x172. |
| `controlled` | input | bool | 0 |  | gm_GetEntityControlMask of the active player has bit 0x800. |
| `nearest` | input | int | 999 | 0.. | Distance to the nearest living character with a different owner. |
| `alpha` | output | int | 255 | 0..255 | Alpha passed to d3_ChangeObjectTransparency. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_UpdateContextCharacters` | native disassembly | SIZE_MISMATCH | GOLD `0x004cf000` | [`ch_UpdateContextCharacters.c`](../../../../src/Develop/DieGildeAddOn/game/ch_UpdateContextCharacters.c) |
| `cut_UpdateCombatEffects` | native disassembly | RELOC | GOLDTL `0x004d0070` | [`cut_UpdateCombatEffects.c`](../../../../src/Develop/DieGildeAddOn/game/cut_UpdateCombatEffects.c) |

## Notes

- The feature is not GOLD only. GOLDTL cut_UpdateCombatEffects (0x004d0070, 877 bytes) has the same instruction sequence and callees, with gm_CalcEntityFlatDistance in place of gm_GetCharacterDistFromTarget and a tail call to d2_UpdateFloatingStatTexts. GOLDDETL has it at 0x004bd360 (877 bytes, not compared). The cutscenes slice documents that body as cut-combat-cloak-visibility.
- In the two visible states mask 2 of the node byte +0x212 is cleared before the transparency call and set again after it (0x004cf141, 0x004cf22b, 0x004cf258).
- The meaning of gear kind 0x172 is not named in the code.

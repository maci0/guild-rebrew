# Social deed cooldown bits (+0x1e8)

Generated from [`data/ai/ai-social-cooldown-flags.json`](../../data/ai/ai-social-cooldown-flags.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md) / [Run: social attacks and office powers (thin wrappers)](ai-run-social-methods.md)

Three bits of the word at entity +0x1e8 remember that the character recently printed pamphlets (0x100), denounced someone (0x200) or paid a bribe (0x400). The start routines of the same methods read them: a marked character goes on with pamphlets in one of four attempts, and with another denunciation or bribe in one of eight; the bribe test applies only to characters inside a building (+0x170).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-social-cooldown-flags)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 6 | `entity +0x1e8` |

Reviewed: a second reader compared every transition with the code.

![Social deed cooldown bits (+0x1e8)](../../svg/ai/ai-social-cooldown-flags.svg)

```mermaid
stateDiagram-v2
    state "No such deed yet" as s0
    state "Marked by an earlier deed" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: pamphlet-done
    any_state --> s1: denounce-done
    any_state --> s1: bribe-done
    any_state --> any_state: plan-pamphlet
    any_state --> any_state: plan-denounce
    any_state --> any_state: plan-bribe
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No such deed yet |  | initial | None of the three bits is set; nothing holds the character back. |  |
| Marked by an earlier deed |  | normal | At least one bit is set. The character hesitates before repeating the deed whose bit is set. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | pamphlet-done |  | Marked by an earlier deed | The character is remembered as a pamphleteer. | `bits \|= 0x100` | `cm_RequestChangeBits` | `ai_RunPamphlete.c:12` |
| 1 | any state | denounce-done |  | Marked by an earlier deed | The character is remembered as a denouncer. | `bits \|= 0x200` | `cm_RequestChangeBits` | `ai_RunAnschwaerzen.c:10` |
| 2 | any state | bribe-done |  | Marked by an earlier deed | The character is remembered as a briber. | `bits \|= 0x400` | `cm_RequestChangeBits` | `ai_RunBestechung.c:52` |
| 3 | any state | plan-pamphlet |  | same state | A recent pamphleteer goes on only when the roll is 0 (1 in 4). | `allowed = (bits & 0x100) == 0 \|\| roll4 == 0` | `gm_RandomMod` | `ai_StartPamphlete.c:35` |
| 4 | any state | plan-denounce |  | same state | A denouncer tries again only when the roll is 0 (1 in 8). | `allowed = (bits & 0x200) == 0 \|\| roll8 == 0` | `gm_RandomMod` | `ai_SelectBestMethod.c:289` |
| 5 | any state | plan-bribe |  | same state | A briber who is inside a building tries again only when the roll is 0 (1 in 8). A character in no building (and not of kind 3) skips this test and is handed to ai_SelectBestMethod(9) instead. | `allowed = no_home \|\| (bits & 0x400) == 0 \|\| roll8 == 0` | `gm_RandomMod` | `ai_StartBestechung.c:51` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `pamphlet-done` | ai_RunPamphlete succeeded | Pamphlets were printed. |
| `denounce-done` | ai_RunAnschwaerzen succeeded | A denunciation was made. |
| `bribe-done` | ai_RunBestechung ran | A bribe was paid. |
| `plan-pamphlet` | ai_StartPamphlete() | The selector asks whether pamphlets can be planned. |
| `plan-denounce` | ai_StartAnschwaerzen() | The selector asks whether a denunciation can be planned. |
| `plan-bribe` | ai_StartBestechung() | The selector asks whether a bribe can be planned. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `bits` | internal | int | 0 | 0..1792 | The three bits of +0x1e8. |
| `roll8` | input | int | 1 | 0..7 | gm_RandomMod(8) drawn by the start routine. |
| `roll4` | input | int | 1 | 0..3 | gm_RandomMod(4) drawn by ai_StartPamphlete. |
| `no_home` | input | bool | 0 |  | Entity +0x170 (current building pointer) is 0, so the character is in no building, and kind byte +2 is not 3. ai_StartBestechung then goes straight to ai_SelectBestMethod(9) and never tests the bribe bit. |
| `allowed` | output | bool | 1 |  | The start routine did not stop at the cooldown test. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunPamphlete` | C source | RELOC | GOLDTL `0x0049ccb0` | [`ai_RunPamphlete.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunPamphlete.c) |
| `ai_RunAnschwaerzen` | C source | RELOC | GOLDTL `0x0049ce90` | [`ai_RunAnschwaerzen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunAnschwaerzen.c) |
| `ai_RunBestechung` | C source | RELOC | GOLDTL `0x00496ca0` | [`ai_RunBestechung.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunBestechung.c) |
| `ai_StartPamphlete` | C source | RELOC | GOLDTL `0x0049cb20` | [`ai_StartPamphlete.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartPamphlete.c) |
| `ai_StartAnschwaerzen` | C source | RELOC | GOLDTL `0x0049cd00` | [`ai_SelectBestMethod.c`](../../../../src/Develop/DieGildeAddOn/game/ai_SelectBestMethod.c) |
| `ai_StartBestechung` | C source | RELOC | GOLDTL `0x00496810` | [`ai_StartBestechung.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartBestechung.c) |

## Notes

- No code that clears these bits was found. The round change (gm_RunRoundUpdate) resets the words at +0x1c8 and +0x1cc but not +0x1e8, and no cm_RequestChangeBits call clears bits there, so the bits appear to last for the rest of the character's life. A write through another view of the record was not ruled out.
- ai_StartCannonTower sets bit 0x80000000 of the same word (ai_StartCannonTower.c:80).

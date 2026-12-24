# Method selection for one entity

Generated from [`data/ai/ai-method-selection.json`](../../data/ai/ai-method-selection.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

ai_SelectEntityMethod walks all 73 method records. Each eligible method rates itself with two scores (sum of its effects weighted by the character's drive levels, once for the direct effects and once for the 'other' effects). A method that beats one of the two running bests must also produce a plan through its start routine. The first channel wins when it is nonzero and at least as high as the second. The winner's goal method, the method to execute now and both order records are stored in the entity.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-method-selection)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 9 | `entity->saved_method` |

Reviewed: a second reader compared every transition with the code.

![Method selection for one entity](../../svg/ai/ai-method-selection.svg)

```mermaid
stateDiagram-v2
    state "Scanning methods" as s0
    state "Stored∶ best direct effect" as s1
    state "Stored∶ best other effect" as s2
    [*] --> s0
    s0 --> s0: next [index ＜ 73 && !eligible]
    s0 --> s0: next [index ＜ 73 && !rated]
    s0 --> s0: next [index ＜ 73 && s1 ＜ best1 && s2 ＜ best2]
    s0 --> s0: next [index ＜ 73 && plan == 0]
    s0 --> s0: next [index ＜ 73]
    s0 --> s1: finish [best1 != 0 && best1 ≥ best2]
    s0 --> s2: finish
    s1 --> s0: next
    s2 --> s0: next
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Scanning methods |  | initial | The loop is examining method records one by one and keeps the two running bests. |  |
| Stored: best direct effect |  | normal | The plan with the best first score was written to the entity (current_method, saved_method, order records at +0x134 and +0x14c). |  |
| Stored: best other effect |  | normal | The first channel was zero or lower than the second, so the plan with the best second score was written. If nothing qualified this stores method 0, which means 'no plan'. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Scanning methods | next | `index < 73 && !eligible` | Scanning methods | Empty slot, the method just used, a method this character type may not use, or one without a rate routine: skipped. | `index++` |  | `ai_SelectEntityMethod.c:71` |
| 1 | Scanning methods | next | `index < 73 && !rated` | Scanning methods | The method does nothing for the character's current drives: skipped. | `index++` |  | `ai_SelectEntityMethod.c:91` |
| 2 | Scanning methods | next | `index < 73 && s1 < best1 && s2 < best2` | Scanning methods | The method scores below both running bests, so its start routine is not even asked. | `index++` |  | `ai_SelectEntityMethod.c:95` |
| 3 | Scanning methods | next | `index < 73 && plan == 0` | Scanning methods | The method would be attractive but its start routine found no way to do it now (no money, no target, cooldown). | `index++` |  | `ai_SelectEntityMethod.c:100` |
| 4 | Scanning methods | next | `index < 73` | Scanning methods | The method has a plan and becomes the new best in one or both channels. | `goal1 = s1 >= best1 ? index : goal1`<br>`step1 = s1 >= best1 ? plan : step1`<br>`goal2 = s2 >= best2 ? index : goal2`<br>`step2 = s2 >= best2 ? plan : step2`<br>`best1 = max(best1, s1)`<br>`best2 = max(best2, s2)`<br>`index++` |  | `ai_SelectEntityMethod.c:103` |
| 5 | Scanning methods | finish | `best1 != 0 && best1 >= best2` | Stored: best direct effect | The direct effect channel has a real winner; the character commits to it. | `current_method = goal1`<br>`saved_method = step1`<br>returns `saved_method` |  | `ai_SelectEntityMethod.c:122` |
| 6 | Scanning methods | finish |  | Stored: best other effect | Otherwise the character commits to the best 'other effects' plan, or to nothing. | `current_method = goal2`<br>`saved_method = step2`<br>returns `saved_method` |  | `ai_SelectEntityMethod.c:128` |
| 7 | Stored: best direct effect | next |  | Scanning methods | The next turn starts a fresh scan. | `index = 0`<br>`best1 = -1000000`<br>`best2 = -1000000`<br>`goal1 = 0`<br>`step1 = 0`<br>`goal2 = 0`<br>`step2 = 0` |  | `ai_SelectEntityMethod.c:57` |
| 8 | Stored: best other effect | next |  | Scanning methods | The next turn starts a fresh scan. | `index = 0`<br>`best1 = -1000000`<br>`best2 = -1000000`<br>`goal1 = 0`<br>`step1 = 0`<br>`goal2 = 0`<br>`step2 = 0` |  | `ai_SelectEntityMethod.c:57` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `next` | examine next method | One iteration of the loop over am_Methods. |
| `finish` | loop done | All 73 records were examined. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `index` | internal | int | 0 | 0..73 | Position in am_Methods (0..72). |
| `eligible` | input | bool | 1 |  | The slot holds a registered method, it is not the method already stored in saved_method, its flags intersect the entity's method_eligibility_mask and it has a rate routine. |
| `rated` | input | bool | 1 |  | The rate routine returned nonzero (the method has an effect on a drive the character cares about). |
| `s1` | input | int | 10 | -1000..1000 | First score of the method (direct effects), scaled to an integer. |
| `s2` | input | int | 5 | -1000..1000 | Second score of the method (other effects), scaled to an integer. |
| `plan` | input | int | 0 | 0..72 | Return value of the start routine: the id of the method to execute now. It can differ from the rated method when a prerequisite has to be done first. 0 means no plan. |
| `best1` | internal | int | -1000000 |  | Best first score so far (starts at -1e30). |
| `best2` | internal | int | -1000000 |  | Best second score so far (starts at -1e30). |
| `goal1` | internal | int | 0 |  | Goal method of the best first score. |
| `step1` | internal | int | 0 |  | Method to execute for the best first score. |
| `goal2` | internal | int | 0 |  | Goal method of the best second score. |
| `step2` | internal | int | 0 |  | Method to execute for the best second score. |
| `current_method` | output | int | 0 |  | Goal method stored in the entity. |
| `saved_method` | output | int | 0 |  | Method to execute now, stored in the entity. Also the return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_SelectEntityMethod` | C source | RELOC | GOLDTL `0x00495180` | [`ai_SelectEntityMethod.c`](../../../../src/Develop/DieGildeAddOn/game/ai_SelectEntityMethod.c) |
| `ai_ComputeBaseActionScore` | C source | RELOC | GOLDTL `0x004a4410` | [`ai_ComputeBaseActionScore.c`](../../../../src/Develop/DieGildeAddOn/game/ai_ComputeBaseActionScore.c) |

## Notes

- The stored goal is the method kind byte, the model uses the table index; both are equal for registered methods as far as the registration code shows (am_Methods[type]).
- ai_ComputeBaseActionScore: a method whose flags match the character's eligibility mask divides its effects by 40 (effect on the current drive) or 50 (other drives); other methods use 50 and 100 and must have a positive effect on the current drive to be rated at all.
- Line 91 adds the zero result to the index, which changes nothing. ai_SelectEntityMethod: GOLD 0x004957c0, GOLDDE 0x004957d0, GOLDTL 0x00495180 and GOLDDETL 0x00483c40.
- Start routines may call ai_SelectBestMethod to plan a prerequisite; see ai-sub-method-selection.

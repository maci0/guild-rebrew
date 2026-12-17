# Run: use a special object (six methods)

Generated from [`data/ai/ai-run-use-special-object.json`](../../data/ai/ai-run-use-special-object.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Six run routines share one body: find the object named in the first order in the character's inventory, look up its special object definition, call gm_UseSpecialObject and scale the method's stored effect by the object's strength (field 3 of the definition). They differ in the method id returned, in whether a target from the second order is passed, and in the factor used when the use backfires.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-use-special-object)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 30 |  |

Not yet reviewed by a second reader.

![Run: use a special object (six methods)](../../svg/ai/ai-run-use-special-object.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Object used" as s1
    state "Object backfired" as s2
    state "Rejected" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s3: use-education [!owned]
    any_state --> s1: use-education [use_ok && direction == 1]
    any_state --> s2: use-education [use_ok && direction == -1]
    any_state --> s1: use-education [use_ok]
    any_state --> s3: use-education
    any_state --> s3: use-security [!owned]
    any_state --> s1: use-security [use_ok && direction == 1]
    any_state --> s2: use-security [use_ok && direction == -1]
    any_state --> s1: use-security [use_ok]
    any_state --> s3: use-security
    any_state --> s3: use-dynasty [!owned]
    any_state --> s1: use-dynasty [use_ok && direction == 1]
    any_state --> s2: use-dynasty [use_ok && direction == -1]
    any_state --> s1: use-dynasty [use_ok]
    any_state --> s3: use-dynasty
    any_state --> s3: use-ansehen [!owned]
    any_state --> s1: use-ansehen [use_ok && direction == 1]
    any_state --> s2: use-ansehen [use_ok && direction == -1]
    any_state --> s1: use-ansehen [use_ok]
    any_state --> s3: use-ansehen
    any_state --> s3: use-gemeinheit [!owned]
    any_state --> s1: use-gemeinheit [use_ok && direction == 1]
    any_state --> s2: use-gemeinheit [use_ok && direction == -1]
    any_state --> s1: use-gemeinheit [use_ok]
    any_state --> s3: use-gemeinheit
    any_state --> s3: use-military [!owned]
    any_state --> s1: use-military [use_ok && direction == 1]
    any_state --> s2: use-military [use_ok && direction == -1]
    any_state --> s1: use-military [use_ok]
    any_state --> s3: use-military
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Object used |  | normal | The object took effect. The player may see its result on the target. |  |
| Object backfired |  | normal | The object was used up but harmed its user's aims. |  |
| Rejected |  | normal | The object is gone or could not be used. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | use-education | `!owned` | Rejected | The character no longer owns the object, or it is not a special object. | `ret = 0`<br>`scale = 0`<br>returns `0` |  | `ai_RunEducationObject.c:27` |
| 1 | any state | use-education | `use_ok && direction == 1` | Object used | The character uses an education object (Bildung) and it works as intended. The method's stored effect is scaled by the object's strength. | `ret = 0x1e`<br>`scale = 2`<br>returns `0x1e` | `gm_LookupSpecialObject` `gm_UseSpecialObject` | `ai_RunEducationObject.c:38` |
| 2 | any state | use-education | `use_ok && direction == -1` | Object backfired | The use backfires. The stored effect is multiplied by -1, so the character's drives react the opposite way. | `ret = 0x1e`<br>`scale = -1`<br>returns `0x1e` | `gm_UseSpecialObject` | `ai_RunEducationObject.c:42` |
| 3 | any state | use-education | `use_ok` | Object used | The object was used without a rated outcome; the stored effect stays as it is. | `ret = 0x1e`<br>`scale = 0`<br>returns `0x1e` | `gm_UseSpecialObject` | `ai_RunEducationObject.c:45` |
| 4 | any state | use-education |  | Rejected | The character keeps its education object, because it cannot be used now. gm_UseSpecialObject refused (wrong target or object not usable). | `ret = 0`<br>`scale = 0`<br>returns `0` |  | `ai_RunEducationObject.c:48` |
| 5 | any state | use-security | `!owned` | Rejected | The character no longer owns the object, or it is not a special object. | `ret = 0`<br>`scale = 0`<br>returns `0` |  | `ai_RunSecurityObject.c:27` |
| 6 | any state | use-security | `use_ok && direction == 1` | Object used | The character uses a security object (Sicherheit) and it works as intended. The method's stored effect is scaled by the object's strength. | `ret = 0x22`<br>`scale = 2`<br>returns `0x22` | `gm_LookupSpecialObject` `gm_UseSpecialObject` | `ai_RunSecurityObject.c:38` |
| 7 | any state | use-security | `use_ok && direction == -1` | Object backfired | The use backfires. The stored effect is multiplied by -0.5, so the character's drives react the opposite way. | `ret = 0x22`<br>`scale = -1`<br>returns `0x22` | `gm_UseSpecialObject` | `ai_RunSecurityObject.c:42` |
| 8 | any state | use-security | `use_ok` | Object used | The object was used without a rated outcome; the stored effect stays as it is. | `ret = 0x22`<br>`scale = 0`<br>returns `0x22` | `gm_UseSpecialObject` | `ai_RunSecurityObject.c:45` |
| 9 | any state | use-security |  | Rejected | The character gains no safety, because its object cannot be used now. gm_UseSpecialObject refused (wrong target or object not usable). | `ret = 0`<br>`scale = 0`<br>returns `0` |  | `ai_RunSecurityObject.c:48` |
| 10 | any state | use-dynasty | `!owned` | Rejected | The character no longer owns the object, or it is not a special object. | `ret = 0`<br>`scale = 0`<br>returns `0` |  | `ai_RunUseDynastyObject.c:27` |
| 11 | any state | use-dynasty | `use_ok && direction == 1` | Object used | The character uses a dynasty object, applied to a target and it works as intended. The method's stored effect is scaled by the object's strength. | `ret = 0x20`<br>`scale = 2`<br>returns `0x20` | `gm_LookupSpecialObject` `gm_UseSpecialObject` | `ai_RunUseDynastyObject.c:38` |
| 12 | any state | use-dynasty | `use_ok && direction == -1` | Object backfired | The use backfires. The stored effect is multiplied by -0.5, so the character's drives react the opposite way. | `ret = 0x20`<br>`scale = -1`<br>returns `0x20` | `gm_UseSpecialObject` | `ai_RunUseDynastyObject.c:42` |
| 13 | any state | use-dynasty | `use_ok` | Object used | The object was used without a rated outcome; the stored effect stays as it is. | `ret = 0x20`<br>`scale = 0`<br>returns `0x20` | `gm_UseSpecialObject` | `ai_RunUseDynastyObject.c:45` |
| 14 | any state | use-dynasty |  | Rejected | The dynasty object has no effect on the chosen person, because it cannot be used now. gm_UseSpecialObject refused (wrong target or object not usable). | `ret = 0`<br>`scale = 0`<br>returns `0` |  | `ai_RunUseDynastyObject.c:48` |
| 15 | any state | use-ansehen | `!owned` | Rejected | The character no longer owns the object, or it is not a special object. | `ret = 0`<br>`scale = 0`<br>returns `0` |  | `ai_RunUseObjectAnsehen.c:27` |
| 16 | any state | use-ansehen | `use_ok && direction == 1` | Object used | The character uses a reputation object (Ansehen), applied to a target and it works as intended. The method's stored effect is scaled by the object's strength. | `ret = 0x1c`<br>`scale = 2`<br>returns `0x1c` | `gm_LookupSpecialObject` `gm_UseSpecialObject` | `ai_RunUseObjectAnsehen.c:38` |
| 17 | any state | use-ansehen | `use_ok && direction == -1` | Object backfired | The use backfires. The stored effect is multiplied by -0.5, so the character's drives react the opposite way. | `ret = 0x1c`<br>`scale = -1`<br>returns `0x1c` | `gm_UseSpecialObject` | `ai_RunUseObjectAnsehen.c:42` |
| 18 | any state | use-ansehen | `use_ok` | Object used | The object was used without a rated outcome; the stored effect stays as it is. | `ret = 0x1c`<br>`scale = 0`<br>returns `0x1c` | `gm_UseSpecialObject` | `ai_RunUseObjectAnsehen.c:45` |
| 19 | any state | use-ansehen |  | Rejected | The character gains no reputation (Ansehen), because its object cannot be used now. gm_UseSpecialObject refused (wrong target or object not usable). | `ret = 0`<br>`scale = 0`<br>returns `0` |  | `ai_RunUseObjectAnsehen.c:48` |
| 20 | any state | use-gemeinheit | `!owned` | Rejected | The character no longer owns the object, or it is not a special object. | `ret = 0`<br>`scale = 0`<br>returns `0` |  | `ai_RunUseObjectGemeinheit.c:26` |
| 21 | any state | use-gemeinheit | `use_ok && direction == 1` | Object used | The character uses a dirty trick object (Gemeinheit), applied to a victim and it works as intended. The method's stored effect is scaled by the object's strength. | `ret = 0x21`<br>`scale = 2`<br>returns `0x21` | `gm_LookupSpecialObject` `gm_UseSpecialObject` | `ai_RunUseObjectGemeinheit.c:37` |
| 22 | any state | use-gemeinheit | `use_ok && direction == -1` | Object backfired | The use backfires. The stored effect is multiplied by -0.5, so the character's drives react the opposite way. | `ret = 0x21`<br>`scale = -1`<br>returns `0x21` | `gm_UseSpecialObject` | `ai_RunUseObjectGemeinheit.c:41` |
| 23 | any state | use-gemeinheit | `use_ok` | Object used | The object was used without a rated outcome; the stored effect stays as it is. | `ret = 0x21`<br>`scale = 0`<br>returns `0x21` | `gm_UseSpecialObject` | `ai_RunUseObjectGemeinheit.c:44` |
| 24 | any state | use-gemeinheit |  | Rejected | The victim is spared the mean trick (Gemeinheit), because the object cannot be used now. gm_UseSpecialObject refused (wrong target or object not usable). | `ret = 0`<br>`scale = 0`<br>returns `0` |  | `ai_RunUseObjectGemeinheit.c:47` |
| 25 | any state | use-military | `!owned` | Rejected | The character no longer owns the object, or it is not a special object. | `ret = 0`<br>`scale = 0`<br>returns `0` |  | `ai_RunUseObjectMilitary.c:27` |
| 26 | any state | use-military | `use_ok && direction == 1` | Object used | The character uses a military object, applied to a target and it works as intended. The method's stored effect is scaled by the object's strength. | `ret = 0x1b`<br>`scale = 2`<br>returns `0x1b` | `gm_LookupSpecialObject` `gm_UseSpecialObject` | `ai_RunUseObjectMilitary.c:38` |
| 27 | any state | use-military | `use_ok && direction == -1` | Object backfired | The use backfires. The stored effect is multiplied by -0.5, so the character's drives react the opposite way. | `ret = 0x1b`<br>`scale = -1`<br>returns `0x1b` | `gm_UseSpecialObject` | `ai_RunUseObjectMilitary.c:42` |
| 28 | any state | use-military | `use_ok` | Object used | The object was used without a rated outcome; the stored effect stays as it is. | `ret = 0x1b`<br>`scale = 0`<br>returns `0x1b` | `gm_UseSpecialObject` | `ai_RunUseObjectMilitary.c:45` |
| 29 | any state | use-military |  | Rejected | The military object does not help the building, because it cannot be used now. gm_UseSpecialObject refused (wrong target or object not usable). | `ret = 0`<br>`scale = 0`<br>returns `0` |  | `ai_RunUseObjectMilitary.c:48` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `use-education` | ai_RunEducationObject() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |
| `use-security` | ai_RunSecurityObject() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |
| `use-dynasty` | ai_RunUseDynastyObject() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |
| `use-ansehen` | ai_RunUseObjectAnsehen() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |
| `use-gemeinheit` | ai_RunUseObjectGemeinheit() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |
| `use-military` | ai_RunUseObjectMilitary() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owned` | input | bool | 1 |  | The object is in the inventory (list at entity +0x178) and has a special object definition. |
| `use_ok` | input | bool | 1 |  | gm_UseSpecialObject returned 1. |
| `direction` | input | int | 1 | -1..1 | effect_direction set by the use: 1 success, -1 backfire, 0 neither. |
| `scale` | output | int | 0 |  | How the stored method effect was rescaled: 2 by strength, -1 negative, 0 untouched. |
| `ret` | output | int | 0 |  | Executed method id or 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunEducationObject` | C source | RELOC | GOLDTL `0x0049aa80` | [`ai_RunEducationObject.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunEducationObject.c) |
| `ai_RunSecurityObject` | C source | RELOC | GOLDTL `0x0049ba30` | [`ai_RunSecurityObject.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunSecurityObject.c) |
| `ai_RunUseDynastyObject` | C source | RELOC | GOLDTL `0x0049b120` | [`ai_RunUseDynastyObject.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunUseDynastyObject.c) |
| `ai_RunUseObjectAnsehen` | C source | RELOC | GOLDTL `0x0049a4b0` | [`ai_RunUseObjectAnsehen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunUseObjectAnsehen.c) |
| `ai_RunUseObjectGemeinheit` | C source | RELOC | GOLDTL `0x0049b680` | [`ai_RunUseObjectGemeinheit.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunUseObjectGemeinheit.c) |
| `ai_RunUseObjectMilitary` | C source | RELOC | GOLDTL `0x00499fe0` | [`ai_RunUseObjectMilitary.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunUseObjectMilitary.c) |

## Notes

- Method ids: 0x1e education, 0x22 security, 0x20 dynasty, 0x1c Ansehen, 0x21 Gemeinheit, 0x1b military.
- Targets: education and security pass no target (-1, -1); dynasty and military pass the id from the second order; Ansehen and Gemeinheit pass two ids from the second order.
- ai_RunUseDynastyObject and ai_RunUseObjectGemeinheit do not clear effect_direction before the call (ai_RunUseDynastyObject.c:32, ai_RunUseObjectGemeinheit.c:31); the other four do.
- ai_RunUseObjectGemeinheit scales four effect slots, the others one.
- ai_RunAlchemistryItems contains a seventh copy of this body; see ai-run-alchemistry-items.
- ai_RunUseObjectGemeinheit has no GOLD address in the source header (functions.tsv: GOLD 0x0049bc40).

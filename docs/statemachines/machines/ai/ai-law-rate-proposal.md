# AI proposal for the tax rate laws 9 and 10

Generated from [`data/ai/ai-law-rate-proposal.json`](../../data/ai/ai-law-rate-proposal.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md)

ai_EvaluateLaw0x09 and ai_EvaluateLaw0x0a let an AI office holder decide whether a tax rate should be changed. A target value is placed at 22, 44 or 66 percent of the law's allowed range depending on how developed the town's buildings are, shifted by the character's class and raised when the town treasury is short of the office salaries. A new value is proposed only when the current one is more than 3 away from the target.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-law-rate-proposal)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 4 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![AI proposal for the tax rate laws 9 and 10](../../svg/ai/ai-law-rate-proposal.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not evaluated" as s0
    state "Keep the law" as s1
    state "Propose a lower value" as s2
    state "Propose a higher value" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: eval-9 [year ＜ 4]
    any_state --> s2: eval-9 [value - 3 ＞ lo + (hi - lo) * (22 + 22 * ratio_b…]
    any_state --> s3: eval-9 [value + 3 ＜ lo + (hi - lo) * (22 + 22 * ratio_b…]
    any_state --> s1: eval-9
    any_state --> s1: eval-10 [year ＜ 10 || buildings == 0]
    any_state --> s2: eval-10 [value - 3 ＞ lo + (hi - lo) * (22 + 22 * ratio_b…]
    any_state --> s3: eval-10 [value + 3 ＜ lo + (hi - lo) * (22 + 22 * ratio_b…]
    any_state --> s1: eval-10
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | No proposal is pending. |  |
| Keep the law |  | normal | The law is close enough to the target, or it is too early in the game. |  |
| Propose a lower value |  | normal | The AI proposes to reduce the value by 1 to 3 (law 9) or 1 to 2 (law 10), not below the minimum. |  |
| Propose a higher value |  | normal | The AI proposes to raise the value, not above the maximum. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | eval-9 | `year < 4` | Keep the law | In the first three years law 9 is left alone. | `ret = 0`<br>returns `0` |  | `ai_EvaluateLaw0x09.c:31` |
| 1 | any state | eval-9 | `value - 3 > lo + (hi - lo) * (22 + 22 * ratio_band) / 100 - (class_special ? 0 : 1) + (treasury_low ? 1 + rnd : 0)` | Propose a lower value | The current value is well above what the town needs. | `target = lo + (hi - lo) * (22 + 22 * ratio_band) / 100 - (class_special ? 0 : 1) + (treasury_low ? 1 + rnd : 0)`<br>`proposal = max(lo, value - rnd - 1)`<br>`ret = 1`<br>returns `1` | `gm_GetLawEntry` `gm_GetBuildingLevelRatio` `amt_CalcTotalOfficeSalaries` `gm_RandomMod` | `ai_EvaluateLaw0x09.c:54` |
| 2 | any state | eval-9 | `value + 3 < lo + (hi - lo) * (22 + 22 * ratio_band) / 100 - (class_special ? 0 : 1) + (treasury_low ? 1 + rnd : 0)` | Propose a higher value | The current value is well below what the town needs, for example because the treasury cannot pay the salaries. | `target = lo + (hi - lo) * (22 + 22 * ratio_band) / 100 - (class_special ? 0 : 1) + (treasury_low ? 1 + rnd : 0)`<br>`proposal = min(hi, value + rnd + 1)`<br>`ret = 1`<br>returns `1` | `gm_GetLawEntry` `gm_RandomMod` | `ai_EvaluateLaw0x09.c:59` |
| 3 | any state | eval-9 |  | Keep the law | Law 9 is within 3 of the target. | `ret = 0`<br>returns `0` |  | `ai_EvaluateLaw0x09.c:65` |
| 4 | any state | eval-10 | `year < 10 \|\| buildings == 0` | Keep the law | Law 10 is not touched before year 10 or while none of the four building types exists. | `ret = 0`<br>returns `0` |  | `ai_EvaluateLaw0x0a.c:35` |
| 5 | any state | eval-10 | `value - 3 > lo + (hi - lo) * (22 + 22 * ratio_band) / 100 - (class_special ? 1 : 0) + (treasury_low ? 1 + rnd : 0)` | Propose a lower value | The current value is well above the target. | `target = lo + (hi - lo) * (22 + 22 * ratio_band) / 100 - (class_special ? 1 : 0) + (treasury_low ? 1 + rnd : 0)`<br>`proposal = max(lo, value - rnd - 1)`<br>`ret = 1`<br>returns `1` | `gm_GetLawEntry` `gm_GetBuildingLevelRatio` `amt_CalcTotalOfficeSalaries` `gm_RandomMod` | `ai_EvaluateLaw0x0a.c:70` |
| 6 | any state | eval-10 | `value + 3 < lo + (hi - lo) * (22 + 22 * ratio_band) / 100 - (class_special ? 1 : 0) + (treasury_low ? 1 + rnd : 0)` | Propose a higher value | The current value is well below the target. | `target = lo + (hi - lo) * (22 + 22 * ratio_band) / 100 - (class_special ? 1 : 0) + (treasury_low ? 1 + rnd : 0)`<br>`proposal = min(hi, value + rnd + 1)`<br>`ret = 1`<br>returns `1` | `gm_GetLawEntry` `gm_RandomMod` | `ai_EvaluateLaw0x0a.c:75` |
| 7 | any state | eval-10 |  | Keep the law | Law 10 is within 3 of the target. | `ret = 0`<br>returns `0` |  | `ai_EvaluateLaw0x0a.c:82` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `eval-9` | ai_EvaluateLaw0x09() | The AI considers law 9. |
| `eval-10` | ai_EvaluateLaw0x0a() | The AI considers law 10. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `year` | input | int | 5 | 0..50 | First field of gm_GameTime (game year or round). |
| `buildings` | input | int | 1 | 0..4 | Law 10 only: how many of the building types 0x17 to 0x1a exist. |
| `ratio_band` | input | int | 1 | 0..2 | Band of gm_GetBuildingLevelRatio: 0 below 0.33, 1 below 0.66, 2 above. |
| `lo` | input | int | 0 | 0..100 | Minimum of the law. |
| `hi` | input | int | 30 | 0..100 | Maximum of the law. |
| `value` | input | int | 10 | 0..100 | Current value of the law. |
| `class_special` | input | bool | 0 |  | gm_MapEntityStatRange of the character's class byte is 1, 2, 3 or 5. |
| `treasury_low` | input | bool | 0 |  | The town treasury holds less than three times the office salary sum (law 9: three times a quarter of it). |
| `rnd` | input | int | 1 | 0..2 | Random number. The treasury raise of the target draws 0..2 for both laws; the proposal step draws 0..2 for law 9 and 0..1 for law 10 (ai_EvaluateLaw0x0a.c:68, 71, 76). |
| `target` | internal | int | 0 |  | Value the AI considers right. |
| `proposal` | output | int | 0 |  | Proposed new value. |
| `ret` | output | bool | 0 |  | 1 when a change is proposed. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_EvaluateLaw0x09` | C source | RELOC | GOLDTL `0x00490c90` | [`ai_EvaluateLaw0x09.c`](../../../../src/Develop/DieGildeAddOn/game/ai_EvaluateLaw0x09.c) |
| `ai_EvaluateLaw0x0a` | C source | RELOC | GOLDTL `0x00490e20` | [`ai_EvaluateLaw0x0a.c`](../../../../src/Develop/DieGildeAddOn/game/ai_EvaluateLaw0x0a.c) |

## Notes

- Law 9 is the Sales Tax (Umsatzsteuer) and law 10 the Guild Tax (Gildensteuer), both in percent of field +0x19c of a person. gm_FormatLawName (RELOC, GOLDTL 0x004f5110) names law n with text id n * 5 + 0x13fd, and in the English textbin_english.bin archive (Gesetze/Text_G1_Gesetze_Stadt.res) 0x142a is _STADTGESETZE_UMSATZSTEUER_NAME "Sales Tax" ("must be paid on every sale if the seller is not a member of a guild or fraternity") and 0x142f is _STADTGESETZE_GILDENSTEUER_NAME "Guild Tax" ("levied against all revenue earned through guild or fraternity trade"). This matches the code: gm_CalcEntityTaxSlots charges law 10 (gm_ApplySteuerLaw0aToSlots) when amt_CheckZunftTaxLaw accepts the person's class and law 9 (gm_CollectCityTaxOffers) otherwise, and the taxes go into the town treasury (object 0x115). Both are the first entries of the Gesetzbuch tax book (laws 9 to 0x10, d2_RunGesetzbuchDialog.c:65).
- The class shift has opposite sign in the two functions: law 9 lowers the target by 1 for classes other than 1, 2, 3, 5; law 10 lowers it by 1 for exactly those classes.
- The random number used in the guard and in the proposal are separate draws in the code; the model uses one input.
- Callers: the two functions are the check pointers (+0x20) of rows 9 and 10 of the law table gm_LawEntries (GOLDTL 0x0068ff68, rows of 0x24 bytes; pointers stored at 0x006900cc and 0x006900f0). ai_CheckLawActionPredicate (GOLDTL 0x004a8b70, RELOC) copies the row with gm_GetLawEntry and calls st.check(actor, st.id, &value); a proposal is made when the returned value differs from the current one and lies within the row's minimum and maximum. No direct call exists.
- ai_EvaluateLaw0x09: GOLD 0x004916c0, GOLDDE 0x004916d0, GOLDTL 0x00490c90 and GOLDDETL 0x0047fb40.

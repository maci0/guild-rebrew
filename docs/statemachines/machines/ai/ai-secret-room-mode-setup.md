# Secret room mode setup (modes 1 to 3)

Generated from [`data/ai/ai-secret-room-mode-setup.json`](../../data/ai/ai-secret-room-mode-setup.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md) / [AI method 0x41 Secret Room (pick)](ai-start-secret-room.md)

Three setup routines for secret room actions. Each picks a tier 0..2 from thresholds and writes the mode number (1, 2 or 3) to the first record at +0x10 and the tier to the second record at +0x10.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-secret-room-mode-setup)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 8 | 23 |  |

Reviewed: a second reader compared every transition with the code.

![Secret room mode setup (modes 1 to 3)](../../svg/ai/ai-secret-room-mode-setup.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Returns 0" as s1
    state "Returns 1" as s2
    state "Mode" as s3
    state "Mode 1∶ tier from action points" as s4
    state "Mode 2∶ tier from action points" as s5
    state "Mode 2∶ tier from combined wealth" as s6
    state "Mode 3∶ tier from stock value" as s7
    [*] --> s0
    s0 --> s3: call
    s1 --> s3: call
    s2 --> s3: call
    s3 --> s7: [mode == 3]
    s3 --> s1: [!target_found]
    s3 --> s4: [mode == 1]
    s3 --> s5
    s4 --> s2: [x194 ≥ n + 8]
    s4 --> s2: [x194 ≥ n + 5]
    s4 --> s2: [x194 ≥ n + 3]
    s4 --> s1
    s5 --> s6: [x194 ≥ n * 2]
    s5 --> s6: [x194 ≥ n * 3 / 2]
    s5 --> s6: [x194 ≥ n]
    s5 --> s1
    s6 --> s2: [wealth ≥ n * 2]
    s6 --> s2: [wealth ≥ n * 3 / 2]
    s6 --> s2: [wealth ≥ n]
    s6 --> s1
    s7 --> s2: [stock / 4 ＞ wealth * 2 / 100]
    s7 --> s2: [stock / 4 ＞ wealth * 15 / 1000]
    s7 --> s2: [stock / 4 ＞ wealth / 100]
    s7 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Returns 0 |  | normal | The actor cannot meet the conditions of this secret room action, so the caller drops the method. |  |
| Returns 1 |  | normal | The action is affordable. The mode number, the tier and its price are written to the two request records. |  |
| Mode |  | choice | Modes 1 and 2 first need a disliked rival as target. Mode 3 has no target. |  |
| Mode 1: tier from action points |  | choice | Thresholds n+3, n+5, n+8. |  |
| Mode 2: tier from action points |  | choice | Thresholds n, 1.5 n, 2 n. |  |
| Mode 2: tier from combined wealth |  | choice | The code compares the wealth sum with the same thresholds n, 1.5 n, 2 n, then caps the tier at k. |  |
| Mode 3: tier from stock value |  | choice | v = 0.25 * stock against 1%, 1.5% and 2% of wealth. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | call |  | Mode | The routine is called and its outputs are reset. | `ret = 0`<br>`tier = -1`<br>`threshold = 0`<br>`n = role_level / 3 + 2` |  | `ai_StartSecretRoom.c:60` |
| 1 | Returns 0 | call |  | Mode | The routine is called and its outputs are reset. | `ret = 0`<br>`tier = -1`<br>`threshold = 0`<br>`n = role_level / 3 + 2` |  | `ai_StartSecretRoom.c:60` |
| 2 | Returns 1 | call |  | Mode | The routine is called and its outputs are reset. | `ret = 0`<br>`tier = -1`<br>`threshold = 0`<br>`n = role_level / 3 + 2` |  | `ai_StartSecretRoom.c:60` |
| 3 | Mode | automatic | `mode == 3` | Mode 3: tier from stock value | The secret plan is aimed at nobody in particular. Mode 3 is priced only from the actor's own wealth and stock value. |  | `gm_CalcPersonWealth` `gm_SumQueryEntryValues` | `ai_SetupSecretRoomMode3.c:27` |
| 4 | Mode | automatic | `!target_found` | Returns 0 | No disliked rival exists for a targeted secret room action. | returns `0` | `ai_SelectRankedCandidates` `gm_RandomMod` | `ai_SetupSecretRoomMode1.c:25` |
| 5 | Mode | automatic | `mode == 1` | Mode 1: tier from action points | The secret plan is aimed at a disliked rival, and a rival in a higher office costs more. Mode 1 is paid from the actor's action points (+0x194). |  | `amt_GetRoleLevel` | `ai_SetupSecretRoomMode1.c:28` |
| 6 | Mode | automatic |  | Mode 2: tier from action points | The secret plan is aimed at a disliked rival and costs more when the two are rich. In mode 2 the price depends on the target's office level and on both parties' wealth. |  | `amt_GetRoleLevel` | `ai_SetupSecretRoomMode2.c:38` |
| 7 | Mode 1: tier from action points | automatic | `x194 >= n + 8` | Returns 1 | The actor can pay the highest tier (tier 2). | `tier = 2`<br>`threshold = n + 8`<br>`ret = 1`<br>returns `1` |  | `ai_SetupSecretRoomMode1.c:33` |
| 8 | Mode 1: tier from action points | automatic | `x194 >= n + 5` | Returns 1 | The actor can pay the middle tier (tier 1). | `tier = 1`<br>`threshold = n + 5`<br>`ret = 1`<br>returns `1` |  | `ai_SetupSecretRoomMode1.c:36` |
| 9 | Mode 1: tier from action points | automatic | `x194 >= n + 3` | Returns 1 | The actor can pay only the lowest tier (tier 0). | `tier = 0`<br>`threshold = n + 3`<br>`ret = 1`<br>returns `1` |  | `ai_SetupSecretRoomMode1.c:39` |
| 10 | Mode 1: tier from action points | automatic |  | Returns 0 | The actor cannot pay even the lowest tier. | returns `0` |  | `ai_SetupSecretRoomMode1.c:42` |
| 11 | Mode 2: tier from action points | automatic | `x194 >= n * 2` | Mode 2: tier from combined wealth | The actor's points allow the highest tier. | `k = 2` |  | `ai_SetupSecretRoomMode2.c:43` |
| 12 | Mode 2: tier from action points | automatic | `x194 >= n * 3 / 2` | Mode 2: tier from combined wealth | The actor's points allow the middle tier. | `k = 1` |  | `ai_SetupSecretRoomMode2.c:46` |
| 13 | Mode 2: tier from action points | automatic | `x194 >= n` | Mode 2: tier from combined wealth | The actor's points allow the lowest tier. | `k = 0` |  | `ai_SetupSecretRoomMode2.c:49` |
| 14 | Mode 2: tier from action points | automatic |  | Returns 0 | The actor's points do not reach the lowest tier. | returns `0` |  | `ai_SetupSecretRoomMode2.c:52` |
| 15 | Mode 2: tier from combined wealth | automatic | `wealth >= n * 2` | Returns 1 | The combined wealth allows the highest tier, limited by the tier the points allow. | `tier = min(2, k)`<br>`threshold = tier == 2 ? n * 2 : (tier == 1 ? n * 3 / 2 : n)`<br>`ret = 1`<br>returns `1` |  | `ai_SetupSecretRoomMode2.c:61` |
| 16 | Mode 2: tier from combined wealth | automatic | `wealth >= n * 3 / 2` | Returns 1 | The combined wealth allows the middle tier, limited by the tier the points allow. | `tier = min(1, k)`<br>`threshold = tier == 1 ? n * 3 / 2 : n`<br>`ret = 1`<br>returns `1` |  | `ai_SetupSecretRoomMode2.c:64` |
| 17 | Mode 2: tier from combined wealth | automatic | `wealth >= n` | Returns 1 | The combined wealth allows only the lowest tier. | `tier = 0`<br>`threshold = n`<br>`ret = 1`<br>returns `1` |  | `ai_SetupSecretRoomMode2.c:67` |
| 18 | Mode 2: tier from combined wealth | automatic |  | Returns 0 | The combined wealth is below the lowest threshold. | returns `0` |  | `ai_SetupSecretRoomMode2.c:70` |
| 19 | Mode 3: tier from stock value | automatic | `stock / 4 > wealth * 2 / 100` | Returns 1 | A quarter of the stock value exceeds 2% of the actor's wealth: highest tier. | `tier = 2`<br>`threshold = wealth * 2 / 100`<br>`ret = 1`<br>returns `1` |  | `ai_SetupSecretRoomMode3.c:34` |
| 20 | Mode 3: tier from stock value | automatic | `stock / 4 > wealth * 15 / 1000` | Returns 1 | It exceeds 1.5% of the wealth: middle tier. | `tier = 1`<br>`threshold = wealth * 15 / 1000`<br>`ret = 1`<br>returns `1` |  | `ai_SetupSecretRoomMode3.c:37` |
| 21 | Mode 3: tier from stock value | automatic | `stock / 4 > wealth / 100` | Returns 1 | It exceeds 1% of the wealth: lowest tier. | `tier = 0`<br>`threshold = wealth / 100`<br>`ret = 1`<br>returns `1` |  | `ai_SetupSecretRoomMode3.c:40` |
| 22 | Mode 3: tier from stock value | automatic |  | Returns 0 | The stock value is too small compared with the actor's wealth. | returns `0` |  | `ai_SetupSecretRoomMode3.c:43` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ai_SetupSecretRoomMode<mode>() | The routine is called by its caller in the AI turn. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 1 | 1..3 | Which routine is called. |
| `target_found` | input | bool | 1 |  | Modes 1 and 2: ai_SelectRankedCandidates(mask 0xf00500) finds a target. Threshold is gm_RandomMod(0x20)+25 in mode 1 and +32 in mode 2. |
| `role_level` | input | int | 3 | 0.. | amt_GetRoleLevel(target.role_flags[1]). |
| `x194` | input | int | 10 |  | Action points of the actor (field +0x194). |
| `wealth` | input | int | 10000 |  | Mode 2: gm_CalcPersonWealth(actor) + gm_CalcPersonWealth(target). Mode 3: gm_CalcPersonWealth(actor). |
| `stock` | input | int | 4000 |  | Mode 3: gm_SumQueryEntryValues(actor+0x178, active town). |
| `n` | internal | int | 0 |  | role_level / 3 + 2. |
| `k` | internal | int | 0 |  | Tier chosen from the actor's action points. |
| `tier` | output | int | -1 |  | Tier written to second+0x10. |
| `threshold` | output | int | 0 |  | Value written to first+8 (modes 1, 2) or second+8 (mode 3). |
| `ret` | output | int | 0 |  | Return value: 1 on success, 0 otherwise. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_SetupSecretRoomMode1` | C source | RELOC | GOLDTL `0x0048dcd0` | [`ai_SetupSecretRoomMode1.c`](../../../../src/Develop/DieGildeAddOn/game/ai_SetupSecretRoomMode1.c) |
| `ai_SetupSecretRoomMode2` | C source | RELOC | GOLDTL `0x0048ddd0` | [`ai_SetupSecretRoomMode2.c`](../../../../src/Develop/DieGildeAddOn/game/ai_SetupSecretRoomMode2.c) |
| `ai_SetupSecretRoomMode3` | C source | RELOC | GOLDTL `0x0048df90` | [`ai_SetupSecretRoomMode3.c`](../../../../src/Develop/DieGildeAddOn/game/ai_SetupSecretRoomMode3.c) |

## Notes

- Mode 2 also writes a wealth share (1%, 1.5% or 2% of the combined wealth) to second+8 and the target entity id to second+0xc. Mode 1 writes the target entity id to second+0xc.
- Mode 0 is ai_PrepareSecretRoomAction0, outside this slice part.
- Float thresholds are shown with integer arithmetic.

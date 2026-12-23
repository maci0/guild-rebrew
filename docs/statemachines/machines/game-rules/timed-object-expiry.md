# Timed special object expiry

Generated from [`data/game-rules/timed-object-expiry.json`](../../data/game-rules/timed-object-expiry.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md)

Special objects with a duration (potions, scents, protective items in use) carry a minute counter. gm_TickStampedItems visits 32 character slots per call, subtracts the elapsed game minutes and, when the time is up, switches the object off, tells the player and removes it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/timed-object-expiry)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 4 | `object + 0x21 (active), object + 0x1c (minutes left)` |

Reviewed: a second reader compared every transition with the code.

![Timed special object expiry](../../svg/game-rules/timed-object-expiry.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Effect running" as s1
    state "Expired" as s2
    [*] --> s0
    s0 --> s1: use
    s1 --> s0: sweep [!has_duration]
    s1 --> s2: sweep [left - elapsed ＜ 0]
    s1 --> s1: sweep
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running | `+0x21 == 0` | initial | The object is in the inventory but its effect is not running. |  |
| Effect running | `+0x21 != 0` | normal | The effect is active and the minutes are counted down. |  |
| Expired |  | normal | The time is up. The object was switched off and, on the machine that simulates the owner, removed from the inventory. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | use |  | Effect running | The owner uses the object (outside this file). | `active = 1` |  | `gm_TickStampedItems.c:59` |
| 1 | Effect running | sweep | `!has_duration` | Not running | The object type has no duration at all, so a stray active flag is cleared. | `active = 0` |  | `gm_TickStampedItems.c:102` |
| 2 | Effect running | sweep | `left - elapsed < 0` | Expired | Time is up. An owner of kind 6 gets the message "the effect of ... has ended" (text 0x1bc9), object 0x178 (Stink Bomb) also clears mask 0x20 of the 2-byte field +0x5a of its target building, and the object is sold off (removed) only when the owner is simulated on this machine and is not of kind 7. | `left -= elapsed`<br>`active = 0` | `gm_GetElapsedMinutes` `io_FormatTextBuffer` `he_PostEntityMessage` `gm_StartFilteredEntitySearch` `cm_RequestChangeBits` `gm_IsLocalSimEntity` `cm_SendSellObjekt` | `gm_TickStampedItems.c:67` |
| 3 | Effect running | sweep |  | Effect running | The elapsed minutes are subtracted and the stamp is set to now. | `left -= elapsed` | `gm_GetElapsedMinutes` | `gm_TickStampedItems.c:62` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `use` | Object put to use | Some other code sets +0x21, the minutes and the time stamp when the object is used. |
| `sweep` | gm_TickStampedItems reaches the owner | The rotating sweep (32 of 768 slots per call) reaches the character that holds the object. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `elapsed` | input | int | 10 | 0..10000 | Game minutes since the stamp at object +0x2d. |
| `has_duration` | input | bool | 1 |  | The special object definition has a duration above 0 (definition +4). |
| `left` | internal | int | 60 | -10000..10000 | Object +0x1c: minutes left. |
| `active` | output | bool | 1 |  | Object +0x21 is nonzero: the effect is running. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_TickStampedItems` | C source | RELOC | GOLDTL `0x005c6310` | [`gm_TickStampedItems.c`](../../../../src/Develop/DieGildeAddOn/game/gm_TickStampedItems.c) |

## Notes

- The sweep visits 32 slots per call and then sets the cursor g_6f2f78 to (last + 1) mod 768, so it advances by 33 and skips one slot per call; when the window reaches slot 768 it stops there and the cursor becomes 1, skipping slot 0. The skipped slots shift from pass to pass, so every character is still reached, roughly every 23 calls but not at a fixed interval.
- The whole function is skipped while the word at g_6f25b8 is 0x300 or more.
- An object is timed when its entry in gm_SpecialObjectOffers (offer_tables.c:26, 66 entries, looked up by gm_LookupSpecialObject) has a positive second field. 39 entries do, with 90 to 8640 minutes: 0x155, 0x157, 0x159 to 0x15d, 0x15f, 0x165, 0x166, 0x16b, 0x16f, 0x171, 0x177 (180), 0x178 (180), 0x17b to 0x17d, 0x22a, 0x22c, 0x22e, 0x297, 0x299 (90), 0x29a to 0x29c, 0x2b3 to 0x2b7, 0x2b9, 0x2ba, 0x2be, 0x2c0, 0x2c1, 0x2c4 to 0x2c6. The other 26 have 0 and are never timed.
- Object 0x178 (table entry offer_tables.c:55: 180 minutes, crime kind 24, text 0x1060, effect gm_UseSmokeOrUnkendunkEffect) sets mask 0x20 of the 2-byte field +0x5a on a building the user picks on the city map (gm_UseSmokeOrUnkendunkEffect.c:146, GoldTL 0x005dc8f7) and clears it here on expiry. Object 0x178 is the Stink Bomb (Unkendunk), read from the object prototype data and the game's text data; text 0x1060 is its use explanation, which says a bomb placed at a competitor's business has a 33 percent chance to drive all employees out. Flag 0x20 therefore marks the stinking building. The reader is he_RunProduktion (test at GoldTL 0x00571e16): while the flag is set and object 0x178 is still active on the building (gm_HasActiveSpecialObjectOnEntity), production runs at half rate (factor 0.5 at 0x00571e3a). The same use also sends actions 0x76 and 0x77 for the building (gm_UseSmokeOrUnkendunkEffect.c:120-140): 0x76 is the smoke effect and 0x77 sends home the staff who are inside, each on a random draw above 0.5 (maintainer's reading, not traced here).

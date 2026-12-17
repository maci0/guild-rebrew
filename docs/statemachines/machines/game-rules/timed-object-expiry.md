# Timed special object expiry

Generated from [`data/game-rules/timed-object-expiry.json`](../../data/game-rules/timed-object-expiry.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md)

Special objects with a duration (potions, scents, protective items in use) carry a minute counter. gm_TickStampedItems visits 32 character slots per call, subtracts the elapsed game minutes and, when the time is up, switches the object off, tells the player and removes it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/timed-object-expiry)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 4 | `object + 0x21 (active), object + 0x1c (minutes left)` |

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
| 0 | Not running | use |  | Effect running | The owner uses the object (outside this file). | `active = 1` |  | `gm_TickStampedItems.c:58` |
| 1 | Effect running | sweep | `!has_duration` | Not running | The object type has no duration at all, so a stray active flag is cleared. | `active = 0` |  | `gm_TickStampedItems.c:101` |
| 2 | Effect running | sweep | `left - elapsed < 0` | Expired | Time is up. A local human owner gets the message "the effect of ... has ended" (text 0x1bc9), object 0x178 also clears bit 0x20 on its target building, and the object is removed unless the owner is a remote player. | `left -= elapsed`<br>`active = 0` | `he_PostEntityMessage` `cm_RequestChangeBits` `cm_SendSellObjekt` | `gm_TickStampedItems.c:66` |
| 3 | Effect running | sweep |  | Effect running | The elapsed minutes are subtracted and the stamp is set to now. | `left -= elapsed` |  | `gm_TickStampedItems.c:61` |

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

- The sweep cursor g_6f2f78 advances by 33 slots per call modulo 768, so each character is visited about every 23 calls.
- The whole function is skipped while the word at g_6f25b8 is 0x300 or more.
- Which objects are timed is decided by the special object table (gm_LookupSpecialObject); the list was not read here.
- Object 0x178 clears flag 0x20 of building byte +0x5a on expiry. The name of that object and flag is not established here.

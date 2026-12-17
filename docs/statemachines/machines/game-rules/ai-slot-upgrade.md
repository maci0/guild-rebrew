# AI building slot upgrade

Generated from [`data/game-rules/ai-slot-upgrade.json`](../../data/game-rules/ai-slot-upgrade.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Buildings, goods and the market](map-game-rules-economy.md)

gm_TryAutoUpgradeBuildingSlots lets a computer dynasty enlarge its residence at most once per round: if a roll succeeds, the home still has room for more slots and the spending budget is at least 24000, it starts an extension action, pays 8000 and tells the home owner.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-slot-upgrade)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 5 |  |

Not yet reviewed by a second reader.

![AI building slot upgrade](../../svg/game-rules/ai-slot-upgrade.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "May it upgrade?" as s1
    state "Extension ordered" as s2
    [*] --> s0
    s0 --> s1: try
    s2 --> s1: try
    s1 --> s0: [!has_building || used || roll ＜ chance]
    s1 --> s0: [(room_x ≤ 0 && room_y ≤ 0) || budget ＜ 24000]
    s1 --> s2
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No upgrade is being considered. |  |
| May it upgrade? |  | choice | Once per round, a random roll, free room and enough budget are all required. |  |
| Extension ordered |  | normal | The extension action (kind 0x12) was sent and paid, and the owner got a message with a jump link to the building. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | try |  | May it upgrade? | A computer dynasty wants more room in its home, and the conditions for that are checked. |  |  | `gm_TryAutoUpgradeBuildingSlots.c:45` |
| 1 | Extension ordered | try |  | May it upgrade? | The AI asks again, for the same or another building. |  |  | `gm_TryAutoUpgradeBuildingSlots.c:45` |
| 2 | May it upgrade? | automatic | `!has_building \|\| used \|\| roll < chance` | Idle | No building, already upgraded this round, or the roll failed. |  |  | `gm_TryAutoUpgradeBuildingSlots.c:64` |
| 3 | May it upgrade? | automatic | `(room_x <= 0 && room_y <= 0) \|\| budget < 24000` | Idle | The home is at its size limit, counting extensions already under way, or the dynasty cannot afford it. |  |  | `gm_TryAutoUpgradeBuildingSlots.c:81` |
| 4 | May it upgrade? | automatic |  | Extension ordered | The extension is ordered in each direction that has room. 0x1f40 (8000) is moved from the home owner, the budget drops by 8000 per direction and the round latch is set. | `bought = (room_x != 0) + (room_y != 0)`<br>`budget -= bought * 8000`<br>`used = 1` | `cm_SendCopyEntityData` `cm_RequestMoveCredits` `he_MessageBoxQuickjump` | `gm_TryAutoUpgradeBuildingSlots.c:138` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `try` | gm_TryAutoUpgradeBuildingSlots(building, owner, chance) | The AI considers an extension for one of its buildings. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_building` | input | bool | 1 |  | The building argument is not null. |
| `used` | internal | bool | 0 |  | Bit 8 of owner +0x1c8: an upgrade was already bought this round. |
| `roll` | input | int | 50 | 0..99 | gm_RandomMod(100). |
| `chance` | input | int | 50 | 0..100 | Threshold passed by the caller; the upgrade goes on only when roll >= chance. |
| `room_x` | input | int | 1 | -8..8 | Free slot columns: prototype limit +0x240 minus current and already ordered columns. |
| `room_y` | input | int | 0 | -8..8 | Free slot rows: prototype limit +0x241 minus current and already ordered rows. |
| `budget` | internal | int | 30000 | 0..1000000 | owner->ai_spending_budget. |
| `bought` | output | int | 0 | 0..2 | Number of directions extended (1 or 2). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_TryAutoUpgradeBuildingSlots` | C source | RELOC | GOLDTL `0x00487970` | [`gm_TryAutoUpgradeBuildingSlots.c`](../../../../src/Develop/DieGildeAddOn/game/gm_TryAutoUpgradeBuildingSlots.c) |

## Notes

- The latch bit 8 of +0x1c8 is cleared by the round change mask; see round-entity-flag-reset.
- cm_RequestMoveCredits moves 8000 once even when two directions are bought, while the internal budget is reduced by 8000 per direction.
- Texts 0x1bbc (one direction) and 0x1bbd (several) are used for both language cases of the switch.
- dx != 0 is also true for a negative remainder; the guard before only excludes the case where both are zero or negative.

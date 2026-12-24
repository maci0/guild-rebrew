# Guild master selection (amt_calc_zuenfte)

Generated from [`data/offices/amt-zunft-master-selection.json`](../../data/offices/amt-zunft-master-selection.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md) / [Round update of the council offices](amt-council-office-reconcile.md)

Fills one guild master office (Zunftmeister, roles 0x1e to 0x21). It needs at least three buildings of the guild trade. If the guild house does not exist yet it orders its construction for the city. Otherwise the richest eligible building owner replaces the current master when richer.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-zunft-master-selection)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Guild master selection (amt_calc_zuenfte)](../../svg/offices/amt-zunft-master-selection.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Parameters by role" as s1
    state "Count buildings and candidates" as s2
    state "Guild house" as s3
    state "Order guild house" as s4
    state "Compare wealth" as s5
    state "Done" as s6
    [*] --> s0
    s0 --> s1: run
    s1 --> s6: [kind ＜ 0x1e || kind ＞ 0x21]
    s1 --> s2
    s2 --> s6: [!any_building]
    s2 --> s6: [total ＜ 3 || candidates == 0]
    s2 --> s3
    s3 --> s4: [guild_house == 0]
    s3 --> s6: [guild_house == 2]
    s3 --> s5
    s4 --> s6: [plot_found]
    s4 --> s6
    s5 --> s6: [richer_candidate && has_master]
    s5 --> s6: [richer_candidate]
    s5 --> s6
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No guild is being reviewed. |  |
| Parameters by role |  | choice | 0x1e: trade 0xe, house 0x17, professions 0x22 to 0x27, prototype 0x38. 0x1f: 0x12, 0x18, 0x2e to 0x33, 0x3b. 0x20: 0x14, 0x19, 0x3a to 0x3f, 0x3e. 0x21: 0x15, 0x1a, 0x40 to 0x45, 0x41. |  |
| Count buildings and candidates |  | choice | Counts the workshops of the guild's trade and their owners with a matching profession. |  |
| Guild house |  | choice | Checks whether the guild already has its guild house. |  |
| Order guild house |  | choice | The guild has members but no guild house, so the city is asked to build one. |  |
| Compare wealth |  | choice | The richest member is compared with the current guild master. |  |
| Done |  | final | The review of this guild is finished. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | run |  | Parameters by role | The review of one guild starts. | `outcome = 0` |  | `amt_calc_zuenfte:34` |
| 1 | Parameters by role | automatic | `kind < 0x1e \|\| kind > 0x21` | Done | The office is not that of a guild master, so there is nothing to choose. |  |  | `amt_calc_zuenfte:63` |
| 2 | Parameters by role | automatic |  | Count buildings and candidates | The trade, guild house type and profession range of the guild are chosen from its office role. | `trade_category = kind == 0x1e ? 0xe : (kind == 0x1f ? 0x12 : (kind == 0x20 ? 0x14 : 0x15))`<br>`house_category = kind - 7`<br>`house_proto = kind == 0x1e ? 0x38 : (kind == 0x1f ? 0x3b : (kind == 0x20 ? 0x3e : 0x41))` | `gm_StartFilteredEntitySearch` `gm_FindNextFilteredEntity` | `amt_calc_zuenfte:34` |
| 3 | Count buildings and candidates | automatic | `!any_building` | Done | The town has no workshop of this trade, so there is no guild. |  |  | `amt_calc_zuenfte:69` |
| 4 | Count buildings and candidates | automatic | `total < 3 \|\| candidates == 0` | Done | Fewer than three workshops or no owner of the right profession: the guild is too small for a master. |  |  | `amt_calc_zuenfte:93` |
| 5 | Count buildings and candidates | automatic |  | Guild house | The guild is large enough. Its guild house is looked for. |  | `gm_StartFilteredEntitySearch` | `amt_calc_zuenfte:94` |
| 6 | Guild house | automatic | `guild_house == 0` | Order guild house | No guild house stands yet, so one is ordered before a master can be named. |  |  | `amt_calc_zuenfte:95` |
| 7 | Guild house | automatic | `guild_house == 2` | Done | The guild house exists but is still under construction, so no master is named. |  |  | `amt_calc_zuenfte:141` |
| 8 | Guild house | automatic |  | Compare wealth | The guild house stands. The master is chosen by wealth. |  | `gm_CalcPersonWealth` | `amt_calc_zuenfte:143` |
| 9 | Order guild house | automatic | `plot_found` | Done | A random unused plot is taken, falling back to the first nonzero entry. A message of type 0xd asks to build the prototype for the city character at the plot position and yaw. | `outcome = 1` | `lc_GetBauplatzPrefix` `d3_CollectUnusedSceneObjects` `cm_SendCopyEntityData` | `amt_calc_zuenfte:134` |
| 10 | Order guild house | automatic |  | Done | Text: amt_calc_zuenfte(): could not find a free place... | `outcome = 2` | `ReportMessage` | `amt_calc_zuenfte:137` |
| 11 | Compare wealth | automatic | `richer_candidate && has_master` | Done | A richer member replaces the current guild master. Players are told who lost and who got the office. | `outcome = 3` | `amt_SendOfficeCommand` `amt_NotifyOfficeLost` `amt_NotifyOfficeAppointed` | `amt_calc_zuenfte:173` |
| 12 | Compare wealth | automatic | `richer_candidate` | Done | The seat was empty and the richest member becomes guild master. Players are told. | `outcome = 3` | `amt_SendOfficeCommand` `amt_NotifyOfficeAppointed` | `amt_calc_zuenfte:178` |
| 13 | Compare wealth | automatic |  | Done | The current guild master is still the richest member, so nothing changes. |  |  | `amt_calc_zuenfte:171` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | amt_calc_zuenfte(kind) | The guild master seat of one guild is reviewed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 30 | 28..34 | Office role passed in. |
| `any_building` | input | bool | 1 |  | The search for trade buildings returned at least one building. |
| `total` | input | int | 3 | 0..64 | Trade buildings with an owner and mask 1 of +0x5a clear (not under construction). |
| `candidates` | input | int | 1 | 0..16 | Distinct owners whose profession byte +0x164 lies in the range of the guild. |
| `guild_house` | input | int | 1 | 0 = none, 1 = exists, 2 = exists, mask 1 of +0x5a set (under construction) | Whether the guild house (Zunfthaus) of this guild stands in town, and whether mask 1 of its byte +0x5a (under construction) is set. |
| `plot_found` | input | bool | 1 |  | A free building plot object was found. |
| `richer_candidate` | input | bool | 1 |  | A candidate is richer than the current master (or has wealth above 0 when there is none) and is not the master. |
| `has_master` | input | bool | 0 |  | The guild master seat currently has a holder. |
| `trade_category` | output | int | 0 |  | Building category searched for members. |
| `house_category` | output | int | 0 |  | Building category of the guild house. |
| `house_proto` | output | int | 0 |  | Building prototype row built as guild house. |
| `outcome` | output | int | 0 | 0 = nothing, 1 = guild house ordered, 2 = no plot, 3 = master appointed | What the call did: nothing, ordered the guild house, found no building plot, or appointed a guild master. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_calc_zuenfte` | C source | RELOC | GOLDTL `0x004eab40` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Notes

- The candidate list holds at most 16 owners. The building scan stops once 16 candidates are collected, so total can undercount in large towns.
- The appointment is a status 1 system command for the council slot of the role. The function does not wait for it.
- The slot of the role is found by scanning slots 36 down to 0.
- Bit 1 (value 1) of building word +0x5a marks a building under construction. gm_HandleHausbau clears it when the construction finishes (gm_HandleHausbau:457, cm_RequestChangeBits(id, 0x5a, 2, 0, 1)); the building is created with the flag word taken from the allocation packet (cm_ExAllocRaum:38). Buildings still under construction are ignored as members, and a guild house still under construction blocks the selection.

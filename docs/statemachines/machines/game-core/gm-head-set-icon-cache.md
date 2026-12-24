# Head set portrait icon cache

Generated from [`data/game-core/gm-head-set-icon-cache.json`](../../data/game-core/gm-head-set-icon-cache.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Game world tables lifecycle](gm-world-tables-lifecycle.md) / [Character name table lifecycle](gm-head-icon-table.md)

Each head set (a character model name such as handwerker_MANN) caches the indexes of up to four portrait icons in head[0..3]. The static tables start every slot at 255. The first lookup searches the head icon table for <base>_HEAD<i>_<kind>_ICON.bmp and stores the hits; a portrait then picks one of the found icons by the character's seed. A set whose first icon is missing stays at 255 and is searched again on every lookup.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-head-set-icon-cache)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 6 | `HEAD_SET.head[0] (255 = not resolved)` |

Reviewed: a second reader compared every transition with the code.

![Head set portrait icon cache](../../svg/game-core/gm-head-set-icon-cache.svg)

```mermaid
stateDiagram-v2
    state "head[0] = 255" as s0
    state "Searching icon names" as s1
    state "head[0] ＜ 255" as s2
    [*] --> s0
    s0 --> s1: lookup
    s0 --> s1: resolve
    s1 --> s2: [found_count ＞ 0]
    s1 --> s0: [found_count == 0]
    s2 --> s2: lookup [n ＞ 0]
    s2 --> s2: resolve
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| head[0] = 255 | `255` | initial | The set's portrait icons have not been looked up yet, or the first one does not exist. |  |
| Searching icon names |  | choice | The four icon file names of the set are compared with every entry of the head icon table. |  |
| head[0] < 255 |  | normal | The set's icon indexes are cached; later lookups only pick one of them. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | head[0] = 255 | lookup |  | Searching icon names | The first portrait request for this set starts the search. ch_AssignHeadIcon builds one name per head, or the shorter _HEAD<i>_ICON.bmp form for the zigeunermeister set. |  |  | `ch_AssignHeadIcon:57` |
| 1 | head[0] = 255 | resolve |  | Searching icon names | Head set selection starts the search. This routine tries the long name first and the short name second for every head. |  |  | `gm_ResolveHeadSetIcons:11` |
| 2 | Searching icon names | automatic | `found_count > 0` | head[0] < 255 | At least the first head icon exists, so the set is marked as resolved with its found icons. | `head0 = 0`<br>`n = found_count` |  | `ch_AssignHeadIcon:76` |
| 3 | Searching icon names | automatic | `found_count == 0` | head[0] = 255 | The first head icon is missing, so the set stays unresolved and is searched again next time; a portrait request then gets the default portrait 0x639 (ch_AssignHeadIcon:92). | `head0 = 255`<br>`n = 0`<br>`icon = 0x639` |  | `ch_AssignHeadIcon:70` |
| 4 | head[0] < 255 | lookup | `n > 0` | head[0] < 255 | The person gets one of the cached faces, chosen by his seed. The model shows table index head[seed % n]; the action uses the slot number as a stand-in for that index. | `icon = 0x639 + seed % n` |  | `ch_AssignHeadIcon:88` |
| 5 | head[0] < 255 | resolve |  | head[0] < 255 | The icons are already known, so nothing is searched. |  |  | `gm_ResolveHeadSetIcons:12` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `lookup` | ch_AssignHeadIcon (head set path) | A character without a loaded model, or before the head icon table exists, gets its portrait from its head set. |
| `resolve` | gm_ResolveHeadSetIcons() | Head set selection (gm_SelectEntityHeadSet, gm_FindOrAllocHeadSet) makes sure the set's icons are known, without assigning a portrait. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `head0` | internal | int | 255 | 255 = not resolved or first icon missing | head[0] of the head set: index of the first portrait icon in gm_HeadIconEntries, or 255. |
| `found_count` | input | int | 2 | 0..4 | How many of the four icon names <base>_HEAD0.._HEAD3 exist in the icon table, counted from head 0 without gaps; a search fills exactly these slots, the rest get 255. |
| `n` | internal | int | 0 | 0..4 | Number of leading head slots that are not 255 after the search; the portrait chooses among these. |
| `seed` | input | int | 0 | 0.. | Field +4 of the character figure, used to pick one of the n icons so a person keeps the same face. |
| `icon` | output | int | 0 |  | Portrait id written to the figure (+0x188): 0x639 plus the chosen table index, or 0x639 alone when no icon was found. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_AssignHeadIcon` | C source | RELOC | GOLDTL `0x004fdfe0` | [`ch_AssignHeadIcon.c`](../../../../src/Develop/DieGildeAddOn/game/ch_AssignHeadIcon.c) |
| `gm_ResolveHeadSetIcons` | C source | RELOC | GOLDTL `0x004fdd70` | [`gm_ResolveHeadSetIcons.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ResolveHeadSetIcons.c) |

## Notes

- The searching state resolves in the same call; in the code the outcome is just the value left in head[0] after the loop over four heads (ch_AssignHeadIcon:66-80, gm_ResolveHeadSetIcons:21-42). Heads 1 to 3 are resolved in the same call; only head 0 decides whether the next call returns early.
- ch_AssignHeadIcon sets head[0] = 0 before the loop (ch_AssignHeadIcon:64) and then overwrites it with 255 or the found index, so 0 is never left as a marker.
- After a lookup that ends unresolved, ch_AssignHeadIcon still counts leading slots that are not 255 (ch_AssignHeadIcon:82-86); with head[0] = 255 that count is 0 and the figure gets icon 0x639 (ch_AssignHeadIcon:92).
- ch_AssignHeadIcon has a second path, used when the figure has a model and gm_HeadIconEntries exists: it searches the model's mesh names for kopf or head and uses <mesh>_ICON.bmp directly (ch_AssignHeadIcon:12-46); that path does not touch the head set cache. If no mesh icon matches, the figure gets 0x639 (ch_AssignHeadIcon:92) and the head set is not consulted. A model in the first universe (d3_Universes) returns without setting an icon.
- The initial 255 values come from the static tables gm_WorkerMaleHeadSets, gm_WorkerFemaleHeadSets, gm_MaleHeadSets, gm_FemaleHeadSets and gm_SpyHeadSets in client_tables.c.
- The two routines build the icon names differently: ch_AssignHeadIcon uses only the short form for zigeunermeister and only the long form otherwise; gm_ResolveHeadSetIcons tries the long form and then the short form for every set.
- The icon = 0x639 action on the searching to unresolved exit belongs to the lookup path only; gm_ResolveHeadSetIcons writes no portrait.
- head0 = 0 in the simulator stands for any found icon index; the real value is the index in gm_HeadIconEntries.

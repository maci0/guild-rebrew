# Grid path search

Generated from [`data/game-rules/grid-path-search.json`](../../data/game-rules/grid-path-search.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Fights and movement](map-game-rules-combat.md)

RunBidirectionalPathSearch finds a walking route for a character on the town path grid. It expands one node from the start side and one from the goal side in turn until the two fronts meet, one side reaches the other end, or a side runs out of nodes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/grid-path-search)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 14 | `ch_PathForwardFlag (4 while the start side expands, 8 while the goal side expands)` |

![Grid path search](../../svg/game-rules/grid-path-search.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Set up search" as s1
    state "Expanding from start" as s2
    state "Expanding from goal" as s3
    state "Path found" as s4
    state "No path" as s5
    [*] --> s0
    s0 --> s1: search
    s4 --> s1: search
    s5 --> s1: search
    s1 --> s4: [same_cell]
    s1 --> s5: [blocked]
    s1 --> s2
    s2 --> s5: expanded [result == 0]
    s2 --> s4: expanded [result == 1]
    s2 --> s4: expanded [result == 2]
    s2 --> s3: expanded [result == 3]
    s3 --> s5: expanded [result == 0]
    s3 --> s4: expanded [result == 1]
    s3 --> s4: expanded [result == 2]
    s3 --> s2: expanded [result == 3]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No search is running. |  |
| Set up search |  | choice | The grid constants, the start node and the goal node are prepared and a new search generation number marks visited nodes. |  |
| Expanding from start |  | normal | The search front that grows from the character's position takes a step toward the goal. |  |
| Expanding from goal |  | normal | The search front that grows from the destination takes a step toward the character. |  |
| Path found |  | normal | A route exists. The parent links run from the start node to the goal, ready for the character to follow. |  |
| No path |  | normal | The destination cannot be reached. The caller gets 0xffff. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | search |  | Set up search | A character wants to walk somewhere in town and needs a route. | `steps = 0`<br>`found = 0` |  | `RunBidirectionalPathSearch.c:55` |
| 1 | Path found | search |  | Set up search | The next route is requested. | `steps = 0`<br>`found = 0` |  | `RunBidirectionalPathSearch.c:55` |
| 2 | No path | search |  | Set up search | The next route is requested. | `steps = 0`<br>`found = 0` |  | `RunBidirectionalPathSearch.c:55` |
| 3 | Set up search | automatic | `same_cell` | Path found | The character already stands on the destination cell. | `found = 1` |  | `RunBidirectionalPathSearch.c:84` |
| 4 | Set up search | automatic | `blocked` | No path | This kind of mover cannot enter the start or goal terrain, so no search is made. |  |  | `RunBidirectionalPathSearch.c:100` |
| 5 | Set up search | automatic |  | Expanding from start | The first node is expanded from the start side (forward flag 4, reverse flag 8). |  | `ExpandPathNode` | `RunBidirectionalPathSearch.c:112` |
| 6 | Expanding from start | expanded | `result == 0` | No path | The start side has no reachable node left. Line 147 is the same test inside the loop. |  |  | `RunBidirectionalPathSearch.c:114` |
| 7 | Expanding from start | expanded | `result == 1` | Path found | The start side reached the goal cell itself. The parent links are turned around so they lead from start to goal. | `found = 1` | `ReversePathLinks` | `RunBidirectionalPathSearch.c:119` |
| 8 | Expanding from start | expanded | `result == 2` | Path found | The start side stepped on a node the goal side had already visited. The two half routes are joined at the meeting node. | `found = 1` | `ReversePathLinks` | `RunBidirectionalPathSearch.c:124` |
| 9 | Expanding from start | expanded | `result == 3` | Expanding from goal | Nothing decisive yet. It is the goal side's turn (forward flag 8, reverse flag 4). |  | `ExpandPathNode` | `RunBidirectionalPathSearch.c:129` |
| 10 | Expanding from goal | expanded | `result == 0` | No path | The goal side has no reachable node left. |  |  | `RunBidirectionalPathSearch.c:131` |
| 11 | Expanding from goal | expanded | `result == 1` | Path found | The goal side reached the start cell. Its links already point from start to goal. | `found = 1` |  | `RunBidirectionalPathSearch.c:134` |
| 12 | Expanding from goal | expanded | `result == 2` | Path found | The goal side stepped on a node the start side had visited. The start half is reversed and joined to the goal half. | `found = 1` | `ReversePathLinks` | `RunBidirectionalPathSearch.c:139` |
| 13 | Expanding from goal | expanded | `result == 3` | Expanding from start | One full round is done. The start side expands again. | `steps++` | `ExpandPathNode` | `RunBidirectionalPathSearch.c:145` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `search` | RunBidirectionalPathSearch(grid, x, y, goal_x, goal_y, terrain_kind) | A character needs a route between two grid cells. |
| `expanded` | ExpandPathNode returns | One node of the active side was expanded and the next best node of that side is known. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `same_cell` | input | bool | 0 |  | Start and goal are the same grid cell. |
| `blocked` | input | bool | 0 |  | The terrain cost of the start or goal cell is negative for this mover type, so it cannot stand there. |
| `result` | input | int | 3 | 0 = no node left (0xffff), 1 = reached the other end, 2 = node seen by both sides (flags 0x0c), 3 = ordinary node | What the last ExpandPathNode call returned. |
| `steps` | internal | int | 0 | 0..30000 | ch_PathSearchSteps, completed rounds of one forward and one backward expansion. |
| `found` | output | bool | 0 |  | 1 when the start node is returned with a linked path, 0 when 0xffff is returned. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `RunBidirectionalPathSearch` | C source | RELOC | GOLDTL `0x004214c0` | [`RunBidirectionalPathSearch.c`](../../../../src/Develop/DieGildeAddOn/game/RunBidirectionalPathSearch.c) |
| `RunForwardPathSearch` | C source | RELOC | GOLDTL `0x00421890` | [`RunForwardPathSearch.c`](../../../../src/Develop/DieGildeAddOn/game/RunForwardPathSearch.c) |

## Notes

- Node flags: 1 marks the start node together with side bit 4, 8 marks nodes of the goal side. A node with both 4 and 8 set was reached by both fronts.
- ch_PathHeuristicScale is summed from the cost table and then overwritten with 7.0 (lines 102 to 108).
- RunForwardPathSearch (lines 56 to 128 of its file) uses the same setup and only the forward state: it loops on ExpandPathNode from the start side until the goal or a marked node is reached.
- The Gold twins SearchGridPathBidirectionally (0x004250a0) and SearchGridPathForward (0x00425470) are SIZE_MISMATCH in C and were not compared with their listings.
- ExpandPathNode (the open list handling) was not read.

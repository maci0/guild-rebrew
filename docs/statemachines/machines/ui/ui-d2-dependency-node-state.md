# Dependency diagram node state

Generated from [`data/ui/ui-d2-dependency-node-state.json`](../../data/ui/ui-d2-dependency-node-state.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Books and lists](map-ui-books.md)

Display state of one node of the upgrade and item dependency diagram (tech tree). Each refresh recomputes the state from ownership, the two parent nodes and running Handlung (action) records. A changed state closes the node's windows and rebuilds them with another frame.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-dependency-node-state)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 9 | `d2_DependencyDiagramNodes[i].state` |

Reviewed: a second reader compared every transition with the code.

![Dependency diagram node state](../../svg/ui/ui-d2-dependency-node-state.svg)

```mermaid
stateDiagram-v2
    state "0xff Not drawn yet" as s0
    state "Compute state" as s1
    state "0 Locked" as s2
    state "1 Owned" as s3
    state "2 Available" as s4
    state "3 In progress" as s5
    [*] --> s0
    s0 --> s1: refresh
    s2 --> s1: refresh
    s3 --> s1: refresh
    s4 --> s1: refresh
    s5 --> s1: refresh
    s1 --> s2: [st == 0]
    s1 --> s3: [st == 1]
    s1 --> s4: [st == 2]
    s1 --> s5
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0xff Not drawn yet | `0xff` | initial | Written by d2_BuildDependencyDiagram at 0x0050e956 together with window ids of -1. |  |
| Compute state |  | choice | Transient: the new state value is computed from ownership, parents and Handlung records. |  |
| 0 Locked | `0` | normal | Frame 0x52b with the lock icon 0x4fb. No label window. |  |
| 1 Owned | `1` | normal | Frame 0x529, item icon (item + 0xdf, or 0xdf for ids from 0x2dc) with control fields +0x64 and +0x5c set to 1, label window with the item name. |  |
| 2 Available | `2` | normal | Frame 0x52a, item icon with control field +0x5c set to 1, label window. |  |
| 3 In progress | `3` | normal | Frame 0x529, item icon, overlay 0x4fc, label window. Every refresh writes elapsed over total minutes into the icon's progress field +0x1f4, or 0 when the record is gone. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0xff Not drawn yet | refresh |  | Compute state | Recompute the node state from ownership, parent nodes and running Handlung records. | `st = is_upgrade ? (owned_building ? (handlung_active ? 3 : 1) : (parents_met ? 2 : 0)) : ((owned_target \|\| (target_is_fd && owned_building)) ? 1 : (parents_met ? (handlung_active ? 3 : 2) : 0))` |  | `0x0050eef3` |
| 1 | 0 Locked | refresh |  | Compute state | Recompute the node state from ownership, parent nodes and running Handlung records. | `st = is_upgrade ? (owned_building ? (handlung_active ? 3 : 1) : (parents_met ? 2 : 0)) : ((owned_target \|\| (target_is_fd && owned_building)) ? 1 : (parents_met ? (handlung_active ? 3 : 2) : 0))` |  | `0x0050eef3` |
| 2 | 1 Owned | refresh |  | Compute state | Recompute the node state from ownership, parent nodes and running Handlung records. | `st = is_upgrade ? (owned_building ? (handlung_active ? 3 : 1) : (parents_met ? 2 : 0)) : ((owned_target \|\| (target_is_fd && owned_building)) ? 1 : (parents_met ? (handlung_active ? 3 : 2) : 0))` |  | `0x0050eef3` |
| 3 | 2 Available | refresh |  | Compute state | Recompute the node state from ownership, parent nodes and running Handlung records. | `st = is_upgrade ? (owned_building ? (handlung_active ? 3 : 1) : (parents_met ? 2 : 0)) : ((owned_target \|\| (target_is_fd && owned_building)) ? 1 : (parents_met ? (handlung_active ? 3 : 2) : 0))` |  | `0x0050eef3` |
| 4 | 3 In progress | refresh |  | Compute state | Recompute the node state from ownership, parent nodes and running Handlung records. | `st = is_upgrade ? (owned_building ? (handlung_active ? 3 : 1) : (parents_met ? 2 : 0)) : ((owned_target \|\| (target_is_fd && owned_building)) ? 1 : (parents_met ? (handlung_active ? 3 : 2) : 0))` |  | `0x0050eef3` |
| 5 | Compute state | automatic | `st == 0` | 0 Locked | Not owned and the parent rule fails: draw the locked frame. | `rebuilds += st != cur`<br>`cur = st` | `d2_CloseWindow` `d2_CreateChildWindow` `d2_AddElementToWindow` | `0x0050f247` |
| 6 | Compute state | automatic | `st == 1` | 1 Owned | The item is owned: draw the owned frame and the name label. | `rebuilds += st != cur`<br>`cur = st` | `d2_CloseWindow` `d2_CreateChildWindow` `d2_AddElementToWindow` `io_AppendText` | `0x0050f2bb` |
| 7 | Compute state | automatic | `st == 2` | 2 Available | The parent rule holds and the item is not owned: draw the available frame. | `rebuilds += st != cur`<br>`cur = st` | `d2_CloseWindow` `d2_CreateChildWindow` `d2_AddElementToWindow` `io_AppendText` | `0x0050f3dc` |
| 8 | Compute state | automatic |  | 3 In progress | A matching Handlung record is running: draw the progress overlay. | `rebuilds += st != cur`<br>`cur = st` | `d2_CloseWindow` `d2_CreateChildWindow` `d2_AddElementToWindow` `io_AppendText` | `0x0050f4db` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `refresh` | d2_UpdateDependencyDiagram() | One pass over the node. Called by d2_OpenDependencyDiagram and each frame by d2_RunTechTreeDialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_upgrade` | input | bool | 0 |  | Objekt prototype kind byte of the node item equals 6 (a building upgrade). |
| `owned_building` | input | bool | 0 |  | gm_QueryEntities finds the item in the building's container (building+0x5d). |
| `owned_target` | input | bool | 0 |  | gm_QueryEntities finds the item in the children of the second argument (b+0x14). Only read for non upgrade nodes. |
| `target_is_fd` | input | bool | 0 |  | Type word of the second argument equals 0xfd. |
| `parents_met` | input | bool | 0 |  | The parent count rule holds: 0 owned parents and parent_a == 0, 1 owned parent and parent_b == 0, or 2 owned parents. |
| `handlung_active` | input | bool | 0 |  | A matching Handlung record exists: kind 0xc with f_b4 == item for upgrades, kind 2 with f_b0 == b.entity_id and f_ac == item otherwise. |
| `st` | internal | int | 255 | 0..255 | State computed by this refresh. |
| `cur` | internal | int | 255 | 0..255 | Stored state byte. |
| `rebuilds` | output | int | 0 |  | Number of window rebuilds so far. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateDependencyDiagram` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0050ee80` | [`d2_UpdateDependencyDiagram.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateDependencyDiagram.c) |
| `d2_BuildDependencyDiagram` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0050e830` | [`d2_BuildDependencyDiagram.c`](../../../../src/Develop/Units/d2.v1/d2_BuildDependencyDiagram.c) |

## Findings

Native code differs from the recovered C source here.

- d2_BuildDependencyDiagram.c:42-54 starts the search for the item in the building's production list at index *a0 (the building type); native GoldTL starts at 0 (xor ecx,ecx at 0x0050e851). The function is SIZE_MISMATCH.

## Notes

- The C body is SIZE_MISMATCH on GOLDTL and GOLDDETL and NEAR_MATCHING on GOLD. The state computation (0x0050eef3 to 0x0050f1b8), the compare with the stored byte at node+0x30 (0x0050f1cc), the four rebuild branches and the store at 0x0050f5e8 were read from the GOLDTL bytes and agree with the C.
- Windows are only rebuilt when the computed state differs from the stored byte (0x0050f1ce). The eval exits here always pass through the rebuild call sites; rebuilds counts the real rebuilds.
- Parent counting for upgrade nodes (kind 6) additionally requires field +0x60 of the parent's icon control to be 0 (0x0050efb6). Non upgrade nodes do not test that field.
- Nodes are 0x34 bytes at 0x7f3f00 on GOLDTL. Only nodes before the current one in the array are scanned as parents.

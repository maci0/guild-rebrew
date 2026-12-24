# Market square object clicks

Generated from [`data/ui/ui-d2-marktplatz-click-dispatch.json`](../../data/ui/ui-d2-marktplatz-click-dispatch.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

Per frame handler of the Marktplatz (market square) scene. It registers hover texts for the stalls, the notice board and the stand, and opens the matching panel or dialog when the player clicks one of them.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-marktplatz-click-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 2 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![Market square object clicks](../../svg/ui/ui-d2-marktplatz-click-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Market square shown" as s0
    state "Clicked object" as s1
    [*] --> s0
    s0 --> s1: update [clicked != 0]
    s0 --> s0: update
    s1 --> s0: [clicked == 1]
    s1 --> s0: [clicked == 2]
    s1 --> s0: [clicked == 3]
    s1 --> s0: [clicked == 4]
    s1 --> s0: [clicked == 5]
    s1 --> s0: [clicked == 6]
    s1 --> s0: [clicked == 7]
    s1 --> s0: [clicked == 8]
    s1 --> s0: [clicked == 9]
    s1 --> s0: [clicked == 10]
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Market square shown |  | initial | The player looks at the market square. |  |
| Clicked object |  | choice | The clicked object's name is compared with the known market objects. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Market square shown | update | `clicked != 0` | Clicked object | The hover texts of the market objects are registered, then a clicked object is examined. |  | `RegisterStatusText` | `d2_UpdateMarktplatzInteractions.c:37` |
| 1 | Market square shown | update |  | Market square shown | The hover texts are registered. Nothing was clicked this frame. |  | `RegisterStatusText` | `d2_UpdateMarktplatzInteractions.c:23` |
| 2 | Clicked object | automatic | `clicked == 1` | Market square shown | The player clicked the carpenter and smith stall (ob_MARKTSTAND_TISCHLER_SCHMIEDE): its trade panel opens with stall type 0x92. |  | `d2_OpenMarktstandPanel` | `d2_UpdateMarktplatzInteractions.c:40` |
| 3 | Clicked object | automatic | `clicked == 2` | Market square shown | The player clicked the stonemason and innkeeper stall (ob_MARKTSTAND_STEINMETZ_WIRT): its trade panel opens with stall type 0x93. |  | `d2_OpenMarktstandPanel` | `d2_UpdateMarktplatzInteractions.c:43` |
| 4 | Clicked object | automatic | `clicked == 3` | Market square shown | The player clicked the perfume and herbs stall (ob_MARKTSTAND_PARFUM_KRAEUTER): its trade panel opens with stall type 0x94. |  | `d2_OpenMarktstandPanel` | `d2_UpdateMarktplatzInteractions.c:46` |
| 5 | Clicked object | automatic | `clicked == 4` | Market square shown | The player clicked the raw materials stall (ob_MARKTSTAND_ROHSTOFFE): its trade panel opens with stall type 0x95. |  | `d2_OpenMarktstandPanel` | `d2_UpdateMarktplatzInteractions.c:49` |
| 6 | Clicked object | automatic | `clicked == 5` | Market square shown | The player clicked the importer stall (ob_MARKTSTAND_IMPORTEUR): its trade panel opens with stall type 0x96. |  | `d2_OpenMarktstandPanel` | `d2_UpdateMarktplatzInteractions.c:52` |
| 7 | Clicked object | automatic | `clicked == 6` | Market square shown | The player clicked the church goods stall (ob_MARKTSTAND_KIRCHE): its trade panel opens with stall type 0x97. |  | `d2_OpenMarktstandPanel` | `d2_UpdateMarktplatzInteractions.c:55` |
| 8 | Clicked object | automatic | `clicked == 7` | Market square shown | The player clicked the occult goods stall (ob_MARKTSTAND_OKKULT): its trade panel opens with stall type 0x2db. |  | `d2_OpenMarktstandPanel` | `d2_UpdateMarktplatzInteractions.c:58` |
| 9 | Clicked object | automatic | `clicked == 8` | Market square shown | The player clicked the Schwarzes Brett (notice board), by its object name ob_SCHWARZES_BRETT or contact_ob_SCHWARZES_BRETT: the notice board dialog opens. |  | `d2_RunSchwarzesBrettDialog` | `d2_UpdateMarktplatzInteractions.c:62` |
| 10 | Clicked object | automatic | `clicked == 9` | Market square shown | The player clicked the Tribuene (stand): the bard's poem dialog opens. |  | `d2_ShowBardPoemDialog` | `d2_UpdateMarktplatzInteractions.c:67` |
| 11 | Clicked object | automatic | `clicked == 10` | Market square shown | Nuernberg only: one of three market spot contacts was clicked. If the spot has a linked building, its raw materials panel (0x95) opens. |  | `d2_OpenMarktstandPanel` | `d2_UpdateMarktplatzInteractions.c:70` |
| 12 | Clicked object | automatic |  | Market square shown | Any other object is ignored here. |  |  | `d2_UpdateMarktplatzInteractions.c:76` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d2_UpdateMarktplatzInteractions(building) | One frame of the market square scene. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `clicked` | input | int | 0 | 0..11 | Which object sv_ClickedObjekt names: 0 none, 1 to 7 the stalls in code order, 8 notice board, 9 stand, 10 a Nuernberg market spot, 11 something else. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateMarktplatzInteractions` | C source | UNKNOWN | GOLD `0x0059a950` | [`d2_UpdateMarktplatzInteractions.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateMarktplatzInteractions.c) |

## Notes

- functions.tsv lists this file for GOLD only. The GOLDTL and GOLDDETL twin is d2_HandleMarketSquareObjects (GOLDTL 0x005a3b30, RELOC, d2_HandleMarketSquareObjects.c:13) with the same logic and the Nuernberg spot fields at +0x1fc and +0x204 instead of +0x1f8 and +0x200; machine ui-d2-market-square-objects models that twin.
- The three contact_MARKTFLECKEN objects are registered only when the active town is named Nuernberg.
- The clicked variable stands for the string compares against sv_ClickedObjekt.

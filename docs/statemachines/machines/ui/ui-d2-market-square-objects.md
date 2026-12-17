# Market square object clicks

Generated from [`data/ui/ui-d2-market-square-objects.json`](../../data/ui/ui-d2-market-square-objects.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

Per frame handler of the market square (Marktplatz) scene. It registers the hover names of the clickable objects and opens the screen that belongs to the clicked one: seven market stall panels, the notice board, the bard poem, and in Nuernberg three contact stalls.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-market-square-objects)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 12 | 23 |  |

![Market square object clicks](../../svg/ui/ui-d2-market-square-objects.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Market square shown" as s0
    state "Which object was clicked?" as s1
    state "Marktstand panel 0x92" as s2
    state "Marktstand panel 0x93" as s3
    state "Marktstand panel 0x94" as s4
    state "Marktstand panel 0x95" as s5
    state "Marktstand panel 0x96" as s6
    state "Marktstand panel 0x97" as s7
    state "Marktstand panel 0x2db" as s8
    state "Schwarzes Brett (notice board)" as s9
    state "Bard poem" as s10
    state "Nuernberg contact stall" as s11
    [*] --> s0
    s0 --> s0: tick [clicked == 0]
    s0 --> s1: tick
    s1 --> s2: [clicked == 1]
    s2 --> s0: closed
    s1 --> s3: [clicked == 2]
    s3 --> s0: closed
    s1 --> s4: [clicked == 3]
    s4 --> s0: closed
    s1 --> s5: [clicked == 4]
    s5 --> s0: closed
    s1 --> s6: [clicked == 5]
    s6 --> s0: closed
    s1 --> s7: [clicked == 6]
    s7 --> s0: closed
    s1 --> s8: [clicked == 7]
    s8 --> s0: closed
    s1 --> s9: [clicked == 8]
    s9 --> s0: closed
    s1 --> s10: [clicked == 9]
    s10 --> s0: closed
    s1 --> s11: [clicked == 10 && contact_entity]
    s11 --> s0: closed
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Market square shown |  | initial | The hover names of the stalls, the notice board and the stage are registered every call. In Nuernberg three extra contact spots are registered too. |  |
| Which object was clicked? |  | choice | The clicked scene object is compared by name. |  |
| Marktstand panel 0x92 | `0x92` | normal | The trade panel of the market stall (Marktstand) for joiner and smith goods is open. Object name ob_MARKTSTAND_TISCHLER_SCHMIEDE. |  |
| Marktstand panel 0x93 | `0x93` | normal | The trade panel of the market stall (Marktstand) for stonemason and innkeeper goods is open. Object name ob_MARKTSTAND_STEINMETZ_WIRT. |  |
| Marktstand panel 0x94 | `0x94` | normal | The trade panel of the market stall (Marktstand) for perfume and herbs is open. Object name ob_MARKTSTAND_PARFUM_KRAEUTER. |  |
| Marktstand panel 0x95 | `0x95` | normal | The trade panel of the market stall (Marktstand) for raw materials is open. Object name ob_MARKTSTAND_ROHSTOFFE. |  |
| Marktstand panel 0x96 | `0x96` | normal | The trade panel of the market stall (Marktstand) for imported goods is open. Object name ob_MARKTSTAND_IMPORTEUR. |  |
| Marktstand panel 0x97 | `0x97` | normal | The trade panel of the market stall (Marktstand) for church goods is open. Object name ob_MARKTSTAND_KIRCHE. |  |
| Marktstand panel 0x2db | `0x2db` | normal | The trade panel of the market stall (Marktstand) for occult goods is open. Object name ob_MARKTSTAND_OKKULT. |  |
| Schwarzes Brett (notice board) |  | normal | The notice board dialog is open. | [Schwarzes Brett (notice board) dialog: take down a pamphlet](ui-d2-schwarzes-brett-dialog.md) |
| Bard poem |  | normal | The stage (Tribuene) was clicked and the bard poem dialog is shown. |  |
| Nuernberg contact stall |  | normal | One of the three Marktflecken contact spots was clicked. It opens the raw materials panel 0x95 for the entity stored with the contact. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Market square shown | tick | `clicked == 0` | Market square shown | Nothing was clicked. Only the hover names are refreshed. |  |  | `d2_HandleMarketSquareObjects.c:46` |
| 1 | Market square shown | tick |  | Which object was clicked? | The player clicked a scene object. |  |  | `d2_HandleMarketSquareObjects.c:49` |
| 2 | Which object was clicked? | automatic | `clicked == 1` | Marktstand panel 0x92 | The player clicked the stall for joiner and smith goods. |  | `d2_OpenMarktstandPanel` | `d2_HandleMarketSquareObjects.c:50` |
| 3 | Marktstand panel 0x92 | closed |  | Market square shown | The player leaves the joiner and smith stall and is back on the market square. |  |  | `d2_HandleMarketSquareObjects.c:85` |
| 4 | Which object was clicked? | automatic | `clicked == 2` | Marktstand panel 0x93 | The player clicked the stall for stonemason and innkeeper goods. |  | `d2_OpenMarktstandPanel` | `d2_HandleMarketSquareObjects.c:53` |
| 5 | Marktstand panel 0x93 | closed |  | Market square shown | The player leaves the stonemason and innkeeper stall and is back on the market square. |  |  | `d2_HandleMarketSquareObjects.c:85` |
| 6 | Which object was clicked? | automatic | `clicked == 3` | Marktstand panel 0x94 | The player clicked the stall for perfume and herbs. |  | `d2_OpenMarktstandPanel` | `d2_HandleMarketSquareObjects.c:56` |
| 7 | Marktstand panel 0x94 | closed |  | Market square shown | The player leaves the perfume and herb stall and is back on the market square. |  |  | `d2_HandleMarketSquareObjects.c:85` |
| 8 | Which object was clicked? | automatic | `clicked == 4` | Marktstand panel 0x95 | The player clicked the stall for raw materials. |  | `d2_OpenMarktstandPanel` | `d2_HandleMarketSquareObjects.c:59` |
| 9 | Marktstand panel 0x95 | closed |  | Market square shown | The player leaves the raw materials stall and is back on the market square. |  |  | `d2_HandleMarketSquareObjects.c:85` |
| 10 | Which object was clicked? | automatic | `clicked == 5` | Marktstand panel 0x96 | The player clicked the stall for imported goods. |  | `d2_OpenMarktstandPanel` | `d2_HandleMarketSquareObjects.c:62` |
| 11 | Marktstand panel 0x96 | closed |  | Market square shown | The player leaves the stall for imported goods and is back on the market square. |  |  | `d2_HandleMarketSquareObjects.c:85` |
| 12 | Which object was clicked? | automatic | `clicked == 6` | Marktstand panel 0x97 | The player clicked the stall for church goods. |  | `d2_OpenMarktstandPanel` | `d2_HandleMarketSquareObjects.c:65` |
| 13 | Marktstand panel 0x97 | closed |  | Market square shown | The player leaves the stall for church goods and is back on the market square. |  |  | `d2_HandleMarketSquareObjects.c:85` |
| 14 | Which object was clicked? | automatic | `clicked == 7` | Marktstand panel 0x2db | The player clicked the stall for occult goods. |  | `d2_OpenMarktstandPanel` | `d2_HandleMarketSquareObjects.c:68` |
| 15 | Marktstand panel 0x2db | closed |  | Market square shown | The player leaves the stall for occult goods and is back on the market square. |  |  | `d2_HandleMarketSquareObjects.c:85` |
| 16 | Which object was clicked? | automatic | `clicked == 8` | Schwarzes Brett (notice board) | The notice board or its contact spot was clicked. |  | `d2_RunSchwarzesBrettDialog` | `d2_HandleMarketSquareObjects.c:74` |
| 17 | Schwarzes Brett (notice board) | closed |  | Market square shown | The notice board was closed. |  |  | `d2_HandleMarketSquareObjects.c:85` |
| 18 | Which object was clicked? | automatic | `clicked == 9` | Bard poem | The player clicked the Tribuene (stage), so the bard recites a poem. |  | `d2_ShowBardPoemDialog` | `d2_HandleMarketSquareObjects.c:77` |
| 19 | Bard poem | closed |  | Market square shown | The bard's poem is closed and the player is back on the market square. |  |  | `d2_HandleMarketSquareObjects.c:85` |
| 20 | Which object was clicked? | automatic | `clicked == 10 && contact_entity` | Nuernberg contact stall | A Nuernberg contact spot with a stored entity was clicked. |  | `d2_OpenMarktstandPanel` | `d2_HandleMarketSquareObjects.c:82` |
| 21 | Nuernberg contact stall | closed |  | Market square shown | The player closes the raw materials panel of the Nuernberg contact and is back on the market square. |  |  | `d2_HandleMarketSquareObjects.c:85` |
| 22 | Which object was clicked? | automatic |  | Market square shown | Any other object, or a contact spot without an entity, is ignored here. |  |  | `d2_HandleMarketSquareObjects.c:85` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | d2_HandleMarketSquareObjects(arg) | The market square scene calls the handler once per frame. |
| `closed` | Opened screen returns | The panel or dialog opened by the click has ended and the market square is shown again. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `clicked` | input | int | 0 | 0 = 0 nothing, 1 = stall 0x92, 2 = stall 0x93, 3 = stall 0x94, 4 = stall 0x95, 5 = stall 0x96, 6 = stall 0x97, 7 = stall 0x2db, 8 = notice board, 9 = stage, 10 = Nuernberg contact, 11 = other | Model index of sv_ClickedObjekt. |
| `contact_entity` | input | bool | 1 |  | The clicked contact's record (+0x1fc) holds a nonzero value at +0x204. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_HandleMarketSquareObjects` | C source | RELOC | GOLDTL `0x005a3b30` | [`d2_HandleMarketSquareObjects.c`](../../../../src/Develop/Units/d2.v1/d2_HandleMarketSquareObjects.c) |

## Notes

- RELOC in GOLDTL and GOLDDETL (0x00588840, 734 bytes). No GOLD row exists for this function.
- The opened panels run inside the call. The states for them stand for the time the callee is on screen.
- The glosses of the stall names are translations of the object names. The goods actually offered by panels 0x92 to 0x97 and 0x2db were not read.

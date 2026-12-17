# Einkauf (purchase) hotspot of foreign buildings

Generated from [`data/ui/ui-d2-contact-einkauf-hotspot.json`](../../data/ui/ui-d2-contact-einkauf-hotspot.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Public places and guild houses](map-ui-places.md)

Called every frame inside a building. In a building of another dynasty it labels the purchase counter, whichever of five counter objects the room has, and opens the transport panel when the player clicks it. In the player's own building it does nothing.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-contact-einkauf-hotspot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 2 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Einkauf (purchase) hotspot of foreign buildings](../../svg/ui/ui-d2-contact-einkauf-hotspot.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Counter labelled" as s0
    state "Transport panel open" as s1
    [*] --> s0
    s0 --> s0: frame [own_building]
    s0 --> s1: frame [counter_found && clicked_counter]
    s0 --> s0: frame
    s1 --> s0: panel-closed
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Counter labelled |  | initial | The player sees the room. Hovering the purchase counter shows its status text (general, metal, scripts, wood or stone). |  |
| Transport panel open |  | normal | The player buys goods from the foreign building through the transport panel. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Counter labelled | frame | `own_building` | Counter labelled | The player owns this building and cannot buy from themselves. No hotspot is registered. |  |  | `d2_OpenContactEinkaufPanel.c:20` |
| 1 | Counter labelled | frame | `counter_found && clicked_counter` | Transport panel open | The player clicked the purchase counter of a foreign building. The transport panel opens for buying. |  | `d3_FindSceneObject` `RegisterStatusText` `d2_OpenTransportPanel` | `d2_OpenContactEinkaufPanel.c:38` |
| 2 | Counter labelled | frame |  | Counter labelled | The first counter object found in the room gets its status text for this frame. Nothing was clicked. |  | `d3_FindSceneObject` `RegisterStatusText` | `d2_OpenContactEinkaufPanel.c:22` |
| 3 | Transport panel open | panel-closed |  | Counter labelled | The transport panel closed and the room is clickable again. |  |  | `d2_OpenContactEinkaufPanel.c:38` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d2_OpenContactEinkaufPanel(building) | The room loop calls this once per frame. |
| `panel-closed` | d2_OpenTransportPanel returns | The player left the transport panel. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `own_building` | input | bool | 0 |  | The building owner slot is the local player. |
| `counter_found` | input | bool | 1 |  | The room has one of contact_EINKAUF, _METALL, _SKRIPTE, _HOLZ or _STEIN. |
| `clicked_counter` | input | bool | 0 |  | sv_ClickedObjekt is nonzero and equals the registered hotspot. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenContactEinkaufPanel` | C source | RELOC | GOLDTL `0x00597ec0` | [`d2_OpenContactEinkaufPanel.c`](../../../../src/Develop/Units/d2.v1/d2_OpenContactEinkaufPanel.c) |

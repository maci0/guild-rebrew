# Debug subsystem toggles

Generated from [`data/game-rules/debug-subsystem-toggles.json`](../../data/game-rules/debug-subsystem-toggles.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Missions, scripts and debug keys](map-game-rules-missions.md) / [Debug key mode](debug-key-mode.md)

Developer hotkeys of debug mode 0 (GoldTL). Eight keys each flip one global enable flag for a subsystem (actions, simulation, AI, 2D, characters, scripts, 3D scene, panels) and show a banner. Four more keys run one shot test actions.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/debug-subsystem-toggles)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 3 (Component) | 2 | 14 | `he_ActionsTickEnabled, gm_PopulationTickEnabled, ai_TickEnabled, 0x006a343c, ch_UpdateCharactersEnabled, 0x006a2c10, main_RenderSceneLayerFlag, main_RenderHudLayerFlag` |

Reviewed: a second reader compared every transition with the code.

![Debug subsystem toggles](../../svg/game-rules/debug-subsystem-toggles.svg)

```mermaid
stateDiagram-v2
    state "Waiting for key" as s0
    state "Key dispatch" as s1
    [*] --> s0
    s0 --> s1: key
    s1 --> s0: [scancode == 35]
    s1 --> s0: [scancode == 23]
    s1 --> s0: [scancode == 30]
    s1 --> s0: [scancode == 32]
    s1 --> s0: [scancode == 46]
    s1 --> s0: [scancode == 18]
    s1 --> s0: [scancode == 4]
    s1 --> s0: [scancode == 25]
    s1 --> s0: [scancode == 37 && selected]
    s1 --> s0: [scancode == 19]
    s1 --> s0: [scancode == 20]
    s1 --> s0: [scancode == 21 && net_host]
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for key |  | initial | The flags keep their values until the next debug key. |  |
| Key dispatch |  | choice | The scancode selects which flag flips or which test action runs. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for key | key |  | Key dispatch | A key arrives while the subsystem toggle set is selected. |  |  | `gm_DispatchDebugSubsystemKeys.c:40` |
| 1 | Key dispatch | automatic | `scancode == 35` | Waiting for key | Key H switches the action (Handlung) update on or off. A banner on screen shows the new state ('Update He on' or 'off'). | `he_on = !he_on` | `d2_ShowStatusBanner` | `gm_DispatchDebugSubsystemKeys.c:48` |
| 2 | Key dispatch | automatic | `scancode == 23` | Waiting for key | Key I switches the population simulation on or off. A banner on screen shows the new state ('main update sim on' or 'off'). | `sim_on = !sim_on` | `d2_ShowStatusBanner` | `gm_DispatchDebugSubsystemKeys.c:65` |
| 3 | Key dispatch | automatic | `scancode == 30` | Waiting for key | Key A switches the AI of computer persons on or off. A banner on screen shows the new state ('main update ai on' or 'off'). | `ai_on = !ai_on` | `d2_ShowStatusBanner` | `gm_DispatchDebugSubsystemKeys.c:73` |
| 4 | Key dispatch | automatic | `scancode == 32` | Waiting for key | Key D switches the 2D interface update (flag at 0x006a343c) on or off. A banner on screen shows the new state ('main update d2 on' or 'off'). | `d2_on = !d2_on` | `d2_ShowStatusBanner` | `gm_DispatchDebugSubsystemKeys.c:81` |
| 5 | Key dispatch | automatic | `scancode == 46` | Waiting for key | Key C switches the movement and animation of characters on or off. A banner on screen shows the new state ('update character on' or 'off'). | `chars_on = !chars_on` | `d2_ShowStatusBanner` | `gm_DispatchDebugSubsystemKeys.c:89` |
| 6 | Key dispatch | automatic | `scancode == 18` | Waiting for key | Key E switches the scene scripts (flag at 0x006a2c10) on or off. A banner on screen shows the new state ('update script on' or 'off'). | `script_on = !script_on` | `d2_ShowStatusBanner` | `gm_DispatchDebugSubsystemKeys.c:109` |
| 7 | Key dispatch | automatic | `scancode == 4` | Waiting for key | Key 3 switches the drawing of the 3D scene on or off. A banner on screen shows the new state ('update d3 on' or 'off'). | `d3_on = !d3_on` | `d2_ShowStatusBanner` | `gm_DispatchDebugSubsystemKeys.c:117` |
| 8 | Key dispatch | automatic | `scancode == 25` | Waiting for key | Key P switches the drawing of the interface panels on or off. A banner on screen shows the new state ('update panel on' or 'off'). | `panel_on = !panel_on` | `d2_ShowStatusBanner` | `gm_DispatchDebugSubsystemKeys.c:125` |
| 9 | Key dispatch | automatic | `scancode == 37 && selected` | Waiting for key | Key K sends cutscene message 0xa2 for the selected object. What that cutscene shows was not read. |  | `d2_BroadcastCutscene0xa2` | `gm_DispatchDebugSubsystemKeys.c:44` |
| 10 | Key dispatch | automatic | `scancode == 19` | Waiting for key | Key R opens the trade route editor for the selected object, or for the first matching object when nothing is selected. |  | `d2_RunTradeRouteEditor` `gm_QueryEntities` | `gm_DispatchDebugSubsystemKeys.c:58` |
| 11 | Key dispatch | automatic | `scancode == 20` | Waiting for key | Key T takes 1000 health from the local player's character, which kills it. Used to test death and inheritance. |  | `gm_ApplyEntityHealthDelta` | `gm_DispatchDebugSubsystemKeys.c:97` |
| 12 | Key dispatch | automatic | `scancode == 21 && net_host` | Waiting for key | In a network game key Y sends system message 0x11 with a 31 dword record whose first dword is -1 and the rest 0. Its effect on the host was not read. |  | `cm_RequestSysMessage` | `gm_DispatchDebugSubsystemKeys.c:105` |
| 13 | Key dispatch | automatic |  | Waiting for key | Other keys do nothing in this set. |  |  | `gm_DispatchDebugSubsystemKeys.c:133` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `key` | gm_DispatchDebugSubsystemKeys() | gm_DispatchDebugMode passes a key in mode 0. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `scancode` | input | int | 35 | 0..255 | io_LastKeyScancode. |
| `selected` | input | bool | 0 |  | d2_SelectedItem is set: something is selected in the town view. |
| `net_host` | input | bool | 0 |  | Mask 4 of gm_ClientModeFlags: a network game. |
| `he_on` | internal | bool | 1 |  | 1 while the action (Handlung) update runs. |
| `sim_on` | internal | bool | 1 |  | 1 while the population simulation runs. |
| `ai_on` | internal | bool | 1 |  | 1 while the AI of computer persons runs. |
| `d2_on` | internal | bool | 1 |  | 1 while the 2D interface update (flag at 0x006a343c) runs. |
| `chars_on` | internal | bool | 1 |  | 1 while the movement and animation of characters runs. |
| `script_on` | internal | bool | 1 |  | 1 while the scene scripts (flag at 0x006a2c10) runs. |
| `d3_on` | internal | bool | 1 |  | 1 while the drawing of the 3D scene runs. |
| `panel_on` | internal | bool | 1 |  | 1 while the drawing of the interface panels runs. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_DispatchDebugSubsystemKeys` | C source | RELOC | GOLDTL `0x00535bd0` | [`gm_DispatchDebugSubsystemKeys.c`](../../../../src/Develop/DieGildeAddOn/game/gm_DispatchDebugSubsystemKeys.c) |

## Notes

- All eight flags start at 1: their initialised .data words in Europa1400Gold_TL.exe hold 1 (ai 0x006a3430, sim 0x006a3434, he 0x006a3438, d2 0x006a343c, chars 0x006a2c04, d3 0x006a2c08, panel 0x006a2c0c, script 0x006a2c10). Besides these keys, d2_ShowSupermap clears and restores the characters flag (d2_ShowSupermap.c:53, 113); that dialog is probably unused, since nothing outside it refers to 0x005b5290.
- Key letters are the US layout names of the scancodes.

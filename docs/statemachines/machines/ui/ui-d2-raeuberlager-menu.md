# Raeuberlager menu loop

Generated from [`data/ui/ui-d2-raeuberlager-menu.json`](../../data/ui/ui-d2-raeuberlager-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal click menu in the Raeuberlager (robber camp, also used for the thieves guild room). On entry it shows or hides the scene object ub_GROSSSCHWERT by building level, then each frame registers the status texts allowed by d2_SelectedEntityUiFlags and routes a click to one of seven dialogs.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-raeuberlager-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Raeuberlager menu loop](../../svg/ui/ui-d2-raeuberlager-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Scene setup" as s1
    state "Menu loop" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: [sword_found]
    s1 --> s2
    s2 --> s2: click-einbruch [ui_flag_200]
    s2 --> s2: click-ausspionieren [ui_flag_200]
    s2 --> s2: click-angriff [ui_flag_200 && level_ge_2]
    s2 --> s2: click-taschendiebstahl [ui_flag_200]
    s2 --> s2: click-personalbuch [ui_flag_400]
    s2 --> s2: click-info [ui_flag_200]
    s2 --> s2: click-meisterbrief [ui_flag_400]
    s2 --> s3: loop-end
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not on display. Nothing runs until the game calls the function. |  |
| Scene setup |  | choice | Before the menu starts, the room is dressed for the building level: the great sword (ub_GROSSSCHWERT) is a decoration of level 2 and above. |  |
| Menu loop |  | normal | The room is on screen. The player can click its objects and contact points, each of which opens its own dialog. Frame mask 0x67fff. |  |
| Closed |  | final | The screen is gone and control returns to the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Scene setup | The player enters the Raeuberlager (robber camp) main room. | `opened = 0`<br>`sword_visible = -1` | `d2_ClearStatusTextSlots` | `d2_RunRaeuberlagerMenu.c:59` |
| 1 | Scene setup | automatic | `sword_found` | Menu loop | The sword object exists in the scene, so it is shown for a level 2 camp and hidden for a level 1 camp. | `sword_visible = level_ge_2` | `d3_FindSceneObject` `d3_SetSubtreeVisible` | `d2_RunRaeuberlagerMenu.c:61` |
| 2 | Scene setup | automatic |  | Menu loop | The scene has no sword object, so nothing is changed. |  | `d3_FindSceneObject` | `d2_RunRaeuberlagerMenu.c:73` |
| 3 | Menu loop | click-einbruch | `ui_flag_200` | Menu loop | Starts choosing the building to break into. | `opened = 1` | `d2_StartEinbruchTargetSelect` | `d2_RunRaeuberlagerMenu.c:90` |
| 4 | Menu loop | click-ausspionieren | `ui_flag_200` | Menu loop | Opens the thieves guild spy picker to choose a building to scout. | `opened = 2` | `d2_StartThievesGuildSpyPicker` | `d2_RunRaeuberlagerMenu.c:93` |
| 5 | Menu loop | click-angriff | `ui_flag_200 && level_ge_2` | Menu loop | Opens the attack dialog. A level 1 camp does not offer it. | `opened = 3` | `d2_OpenAngriffDialog` | `d2_RunRaeuberlagerMenu.c:96` |
| 6 | Menu loop | click-taschendiebstahl | `ui_flag_200` | Menu loop | Opens the pickpocketing dialog. | `opened = 4` | `d2_ShowTaschendiebstahlDialog` | `d2_RunRaeuberlagerMenu.c:99` |
| 7 | Menu loop | click-personalbuch | `ui_flag_400` | Menu loop | Opens the staff book to hire, pay or dismiss workers. | `opened = 5` | `d2_ShowPersonalbuch` | `d2_RunRaeuberlagerMenu.c:102` |
| 8 | Menu loop | click-info | `ui_flag_200` | Menu loop | Opens the Diebesgilde (thieves guild) information dialog. | `opened = 6` | `d2_RunDiebesgildeInfoDialog` | `d2_RunRaeuberlagerMenu.c:105` |
| 9 | Menu loop | click-meisterbrief | `ui_flag_400` | Menu loop | Opens the master certificate dialog of this business. | `opened = 7` | `d2_OpenMeisterbriefDialog` | `d2_RunRaeuberlagerMenu.c:108` |
| 10 | Menu loop | loop-end |  | Closed | The player leaves the room and the menu ends. |  |  | `d2_RunRaeuberlagerMenu.c:111` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunRaeuberlagerMenu(building) | The game opens this screen for the player. The call blocks until the screen is closed. |
| `click-einbruch` | Click contact_EINBRUCH | The player clicks Einbruch (burglary). |
| `click-ausspionieren` | Click contact_GEBAEUDE_AUSSPIONIEREN | The player clicks Gebaeude ausspionieren (spy on a building). |
| `click-angriff` | Click contact_ANGRIFF | The player clicks Angriff (attack), offered only from building level 2. |
| `click-taschendiebstahl` | Click contact_TASCHENDIEBSTAHL | The player clicks Taschendiebstahl (pickpocketing). |
| `click-personalbuch` | Click ob_PERSONALBUCH | The player clicks the Personalbuch (staff book) object. |
| `click-info` | Click ob_INFORMATIONSPERGAMENT | The player clicks the Informationspergament (information parchment). |
| `click-meisterbrief` | Click ob_MEISTERBRIEF | The player clicks the Meisterbrief (master certificate) on the wall. |
| `loop-end` | main_RunFrameLoop returns 0 | The player leaves the room or the game closes the screen, so the frame loop ends. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `level_ge_2` | input | bool | 1 |  | Byte +0x247 of the building's lpGebaeudePROT record (size 0x24d, index building[0]) is 2 or more. |
| `sword_found` | input | bool | 1 |  | d3_FindSceneObject(0, 0xc0, 0, ub_GROSSSCHWERT) found the object. |
| `ui_flag_200` | input | bool | 1 |  | d2_SelectedEntityUiFlags & 0x200. |
| `ui_flag_400` | input | bool | 1 |  | d2_SelectedEntityUiFlags & 0x400. Enables ob_PERSONALBUCH and ob_MEISTERBRIEF. |
| `sword_visible` | output | int | -1 | 0 = hidden, 1 = shown, -1 = not touched | Visibility set on ub_GROSSSCHWERT at entry. |
| `opened` | output | int | 0 | 0 = none, 1 = d2_StartEinbruchTargetSelect, 2 = d2_StartThievesGuildSpyPicker, 3 = d2_OpenAngriffDialog, 4 = d2_ShowTaschendiebstahlDialog, 5 = d2_ShowPersonalbuch, 6 = d2_RunDiebesgildeInfoDialog, 7 = d2_OpenMeisterbriefDialog | Last dialog started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunRaeuberlagerMenu` | C source | RELOC | GOLDTL `0x005ae1b0` | [`d2_RunRaeuberlagerMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunRaeuberlagerMenu.c) |

## Notes

- Status text and scene object names were read from the GOLDTL string pushes at 0x005ae1d8 to 0x005ae365.
- Handles are kept across frames. The guards model the currently registered case.

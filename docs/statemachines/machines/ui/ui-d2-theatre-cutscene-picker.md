# Theatre cutscene picker (test menu)

Generated from [`data/ui/ui-d2-theatre-cutscene-picker.json`](../../data/ui/ui-d2-theatre-cutscene-picker.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

List form misc\theatre with ten entries that each trigger one cutscene or city event for testing. Only the duel entry closes the form; every other entry leaves it open for another pick.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-theatre-cutscene-picker)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 2 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Theatre cutscene picker (test menu)](../../svg/ui/ui-d2-theatre-cutscene-picker.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Form open with ten entries" as s0
    state "Form destroyed" as s1
    [*] --> s0
    s0 --> s1: rmb
    s0 --> s0: pick-hochzeit
    s0 --> s0: pick-tod
    s0 --> s0: pick-pleite
    s0 --> s0: pick-hinrichtung
    s0 --> s0: pick-pacht
    s0 --> s0: pick-geburt
    s0 --> s0: pick-pest
    s0 --> s0: pick-brand
    s0 --> s0: pick-sturm
    s0 --> s1: pick-duell
    s1 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Form open with ten entries |  | initial | The tester sees the ten test entries and can pick one or right click to close. Loop flags 0x657c7. |  |
| Form destroyed |  | final | The test menu for cutscenes and city events is gone. main_RunFrameLoop returned 0 after d2_DialogCloseRequested was set; d2_DestroyForm ran. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Form open with ten entries | rmb |  | Form destroyed | The tester right clicks to close the list. |  | `d2_DestroyForm` | `d2_RunTheatreCutscenePicker.c:56` |
| 1 | Form open with ten entries | pick-hochzeit |  | Form open with ten entries | Plays the wedding cutscene with the player. | `lastType = 6`<br>`fired++` | `cut_ExecuteCutscene` | `d2_RunTheatreCutscenePicker.c:105` |
| 2 | Form open with ten entries | pick-tod |  | Form open with ten entries | Plays the death cutscene of the player character. | `lastType = 8`<br>`fired++` | `cut_ExecuteCutscene` | `d2_RunTheatreCutscenePicker.c:126` |
| 3 | Form open with ten entries | pick-pleite |  | Form open with ten entries | Plays the bankruptcy cutscene. | `lastType = 9`<br>`fired++` | `cut_ExecuteCutscene` | `d2_RunTheatreCutscenePicker.c:117` |
| 4 | Form open with ten entries | pick-hinrichtung |  | Form open with ten entries | Schedules a public execution scene half an hour ahead. | `lastType = 5`<br>`fired++` | `cm_EnqueueStagedPacket` | `d2_RunTheatreCutscenePicker.c:62` |
| 5 | Form open with ten entries | pick-pacht |  | Form open with ten entries | Schedules a lease auction for a random free business half an hour ahead. | `lastType = 10`<br>`fired++` | `cm_EnqueueStagedPacket` | `d2_RunTheatreCutscenePicker.c:149` |
| 6 | Form open with ten entries | pick-geburt |  | Form open with ten entries | Plays the birth cutscene. | `lastType = 7`<br>`fired++` | `cut_ExecuteCutscene` | `d2_RunTheatreCutscenePicker.c:136` |
| 7 | Form open with ten entries | pick-pest |  | Form open with ten entries | Orders a plague outbreak in the town. | `lastType = 89`<br>`fired++` | `cm_SendCopyEntityData` | `d2_RunTheatreCutscenePicker.c:177` |
| 8 | Form open with ten entries | pick-brand |  | Form open with ten entries | Orders a fire in the town. | `lastType = 78`<br>`fired++` | `cm_SendCopyEntityData` | `d2_RunTheatreCutscenePicker.c:194` |
| 9 | Form open with ten entries | pick-sturm |  | Form open with ten entries | Orders a storm over the town. | `lastType = 80`<br>`fired++` | `cm_SendCopyEntityData` | `d2_RunTheatreCutscenePicker.c:211` |
| 10 | Form open with ten entries | pick-duell |  | Form destroyed | Schedules a duel between the player and another character and closes the list. | `lastType = 4`<br>`fired++` | `cm_EnqueueStagedPacket` `d2_DestroyForm` | `d2_RunTheatreCutscenePicker.c:227` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `pick-hochzeit` | Entry [Hochzeit (wedding)] | Cutscene record type 6 with 2 actors: the player and the id at player +0x658, at the first building from gm_StartFilteredEntitySearch(1, 5, 7). |
| `pick-tod` | Entry [Tod (death)] | Cutscene record type 8, 1 actor. Clears main_ExitGameLoopFlag afterwards. |
| `pick-pleite` | Entry [Pleite (bankruptcy)] | Cutscene record type 9, 1 actor. |
| `pick-hinrichtung` | Entry [Hinrichtung (execution)] | Staged record type 5 with the player, the entity id of slot 5 and the first persons whose office byte +0x166 is 0xd, 0xf and 0xe (scan at slot +0x166, not the type byte), a random value 0 to 4 at +0x7c, due 30 minutes from now. |
| `pick-pacht` | Entry [Pacht (lease auction)] | Collects up to 8 entities of type 4 to 7 and, if a building of random type 0xb, 0xd or 0xc exists, stages record type 0xa with price 0x3e80. Clears main_ExitGameLoopFlag. |
| `pick-geburt` | Entry [Geburt (birth)] | Cutscene record type 7, 2 actors (both the player). Clears main_ExitGameLoopFlag. |
| `pick-pest` | Entry [Pest (plague)] | Command 0x59 on the city with a random value 0, 3 or 6 and a random start time. |
| `pick-brand` | Entry [Brand (fire)] | Command 0x4e on the city, field +0x9c = 0x7d0, random start time. |
| `pick-sturm` | Entry [Sturm (storm)] | Command 0x50 on the city, field +0x9c = 0x3e8, random start time. |
| `pick-duell` | Entry [Duell] (duel) | Stages record type 4 with the player and the first other entity whose byte +0x166 is nonzero, due in 30 minutes, then requests close code 2. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `lastType` | output | int | 0 |  | Record or command type of the last triggered entry. |
| `fired` | output | int | 0 |  | Number of entries triggered. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunTheatreCutscenePicker` | C source | RELOC | GOLDTL `0x005b3b60` | [`d2_RunTheatreCutscenePicker.c`](../../../../src/Develop/Units/d2.v1/d2_RunTheatreCutscenePicker.c) |

## Notes

- The random start time of plague, fire and storm adds 7 to 10 hours when the hour field is at least 0x17, else 0 to 3 hours, plus 0 or 30 minutes.
- The source file has no ADDRESS annotation; functions.tsv lists the function only for GOLDTL at 0x005b3b60. The loop registers itself with that literal address.
- The source scans the entity table through literal addresses (0x7f4e06, 0x7f4ca2, 0x7f4ca0).

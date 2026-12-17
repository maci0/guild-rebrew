# Orders and intrigue dialogs

Generated from [`data/ui/map-ui-intrigue.json`](../../data/ui/map-ui-intrigue.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md)

Orders and intrigue dialogs: the 12 machines of this part of the game and what activates them. The player opens an order against or for another person, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-ui-intrigue)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 13 | 24 |  |

![Orders and intrigue dialogs](../../svg/ui/map-ui-intrigue.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "View shown" as s0
    state "Altern lassen dialog" as s1
    state "Beat up order dialog" as s2
    state "Beweise faelschen dialog" as s3
    state "Beweise sichten dialog" as s4
    state "Building action target pickers" as s5
    state "Divorce action" as s6
    state "Erpressung dialog" as s7
    state "Kidnapping action start" as s8
    state "Pamphlet order dialog, action 0x35" as s9
    state "Sessel vertauschen privilege" as s10
    state "Verhoer privilege dialog" as s11
    state "Zigeuner Blutrache dialog" as s12
    [*] --> s0
    s0 --> s1: to-ui-d2-altern-lassen-dialog
    s1 --> s0: done
    s0 --> s2: to-ui-d2-beatup-dialog
    s2 --> s0: done
    s0 --> s3: to-ui-d2-beweise-faelschen-dialog
    s3 --> s0: done
    s0 --> s4: to-ui-d2-beweise-sichten-dialog
    s4 --> s0: done
    s0 --> s5: to-ui-d2-target-select-launch
    s5 --> s0: done
    s0 --> s6: to-ui-d2-divorce-action
    s6 --> s0: done
    s0 --> s7: to-ui-d2-erpressung-dialog
    s7 --> s0: done
    s0 --> s8: to-ui-d2-entfuehrung-start
    s8 --> s0: done
    s0 --> s9: to-ui-d2-action-0x35-dialog
    s9 --> s0: done
    s0 --> s10: to-ui-d2-gegenspionage-dialog
    s10 --> s0: done
    s0 --> s11: to-ui-d2-verhoer-dialog
    s11 --> s0: done
    s0 --> s12: to-ui-d2-blutrache-curse-dialog
    s12 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| View shown |  | initial | The current view is on screen and the player does nothing. |  |
| Altern lassen dialog |  | normal | Graveyard order: pick a target person, then confirm in a two button dialog. Confirm needs 4 action points and one selected worker, sends packet type 0x89 and waits for the command before closing. | [Altern lassen (age a person) dialog](ui-d2-altern-lassen-dialog.md) |
| Beat up order dialog |  | normal | Scroll dialog (misc\perga_rolle) that orders a beating of a person, action type 0x1a, HE_PRUEGEL (beating). The price is 0.85 percent of the player's wealth, halved with privilege 0x1b. Four prechecks can end it with a message box. | [Beat up order dialog](ui-d2-beatup-dialog.md) |
| Beweise faelschen dialog |  | normal | Domizil cabinet order: pick a target person, choose one of three quality levels on a gauge and confirm. Price is 1, 1.5 or 2 percent of the combined wealth, action points are n, 1.5n or 2n with n = role level / 3 + 2. Confirm sends packet type 0x99. | [Beweise faelschen (forge evidence) dialog](ui-d2-beweise-faelschen-dialog.md) |
| Beweise sichten dialog |  | normal | Privilege handler that lists every person the actor holds evidence against as a card with counts. A click on a card opens the evidence details, from where a court trial can be started. Non player actors skip the UI and start the trial directly. | [Beweise sichten (review evidence) dialog](ui-d2-beweise-sichten-dialog.md) |
| Building action target pickers |  | normal | Entry points of building actions that first need a target. Each one refuses when the building's owner is blocked, then opens a picker with its own filter and hands the pick to its own follow up dialog. Afterwards the HUD is restored. | [Building action target pickers](ui-d2-target-select-launch.md) |
| Divorce action |  | normal | Divorce of a married character. Computer controlled characters decide by two thresholds and divorce without a dialog; a player gets a confirmation dialog and pays a settlement of 8 percent of the wealth to the spouse. | [Divorce action](ui-d2-divorce-action.md) |
| Erpressung dialog |  | normal | Blackmail action. A computer character rolls against the evidence it holds and either sends the blackmail or loses favour. A player gets a list of persons with known crimes and picks a victim. | [Erpressung (blackmail) dialog](ui-d2-erpressung-dialog.md) |
| Kidnapping action start |  | normal | Entry point of the Entfuehrung (kidnapping) action of a building. It refuses while the building already runs a kidnapping or still holds a prisoner, cancels stale holding actions, then opens the person picker and the kidnapping dialog. | [Kidnapping action start](ui-d2-entfuehrung-start.md) |
| Pamphlet order dialog, action 0x35 |  | normal | The player orders a pamphlet that lowers the town's opinion of another person. Scroll dialog (misc\perga_rolle) that starts action 0x35, HE_PAMPHLET, after five prechecks. The accept button sends the packet with a random value below 0x1d. | [Pamphlet (smear campaign) order dialog, action 0x35](ui-d2-action-0x35-dialog.md) |
| Sessel vertauschen privilege |  | normal | Office privilege "change seats" (form privillegien\sessel_vertauschen): the holders of the two office ranks below the actor swap their seats (see amt-office-swap). The sources call the function d2_RunGegenspionageDialog (counter espionage), which is misleading. | [Sessel vertauschen (change seats) privilege](ui-d2-gegenspionage-dialog.md) |
| Verhoer privilege dialog |  | normal | An office holder has another office holder interrogated and gets a hold over him for a day. | [Verhoer (interrogation) privilege dialog](ui-d2-verhoer-dialog.md) |
| Zigeuner Blutrache dialog |  | normal | Fortune teller order (form Locations\zigeuner\blutrache): pick a target person, choose a curse level on a six step gauge limited by the building's slot capacity, and confirm. | [Zigeuner Blutrache (curse) dialog](ui-d2-blutrache-curse-dialog.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | View shown | to-ui-d2-altern-lassen-dialog |  | Altern lassen dialog | The player opens an order against or for another person. |  |  |  |
| 1 | Altern lassen dialog | done |  | View shown | Altern lassen dialog has finished its step and control returns to the caller. |  |  |  |
| 2 | View shown | to-ui-d2-beatup-dialog |  | Beat up order dialog | The player opens an order against or for another person. |  |  |  |
| 3 | Beat up order dialog | done |  | View shown | Beat up order dialog has finished its step and control returns to the caller. |  |  |  |
| 4 | View shown | to-ui-d2-beweise-faelschen-dialog |  | Beweise faelschen dialog | The player opens an order against or for another person. |  |  |  |
| 5 | Beweise faelschen dialog | done |  | View shown | Beweise faelschen dialog has finished its step and control returns to the caller. |  |  |  |
| 6 | View shown | to-ui-d2-beweise-sichten-dialog |  | Beweise sichten dialog | The player opens an order against or for another person. |  |  |  |
| 7 | Beweise sichten dialog | done |  | View shown | Beweise sichten dialog has finished its step and control returns to the caller. |  |  |  |
| 8 | View shown | to-ui-d2-target-select-launch |  | Building action target pickers | The player opens an order against or for another person. |  |  |  |
| 9 | Building action target pickers | done |  | View shown | Building action target pickers has finished its step and control returns to the caller. |  |  |  |
| 10 | View shown | to-ui-d2-divorce-action |  | Divorce action | The player opens an order against or for another person. |  |  |  |
| 11 | Divorce action | done |  | View shown | Divorce action has finished its step and control returns to the caller. |  |  |  |
| 12 | View shown | to-ui-d2-erpressung-dialog |  | Erpressung dialog | The player opens an order against or for another person. |  |  |  |
| 13 | Erpressung dialog | done |  | View shown | Erpressung dialog has finished its step and control returns to the caller. |  |  |  |
| 14 | View shown | to-ui-d2-entfuehrung-start |  | Kidnapping action start | The player opens an order against or for another person. |  |  |  |
| 15 | Kidnapping action start | done |  | View shown | Kidnapping action start has finished its step and control returns to the caller. |  |  |  |
| 16 | View shown | to-ui-d2-action-0x35-dialog |  | Pamphlet order dialog, action 0x35 | The player opens an order against or for another person. |  |  |  |
| 17 | Pamphlet order dialog, action 0x35 | done |  | View shown | Pamphlet order dialog, action 0x35 has finished its step and control returns to the caller. |  |  |  |
| 18 | View shown | to-ui-d2-gegenspionage-dialog |  | Sessel vertauschen privilege | The player opens an order against or for another person. |  |  |  |
| 19 | Sessel vertauschen privilege | done |  | View shown | Sessel vertauschen privilege has finished its step and control returns to the caller. |  |  |  |
| 20 | View shown | to-ui-d2-verhoer-dialog |  | Verhoer privilege dialog | The player opens an order against or for another person. |  |  |  |
| 21 | Verhoer privilege dialog | done |  | View shown | Verhoer privilege dialog has finished its step and control returns to the caller. |  |  |  |
| 22 | View shown | to-ui-d2-blutrache-curse-dialog |  | Zigeuner Blutrache dialog | The player opens an order against or for another person. |  |  |  |
| 23 | Zigeuner Blutrache dialog | done |  | View shown | Zigeuner Blutrache dialog has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-ui-d2-altern-lassen-dialog` | Altern lassen dialog | The player opens an order against or for another person: Altern lassen (age a person) dialog. |
| `to-ui-d2-beatup-dialog` | Beat up order dialog | The player opens an order against or for another person: Beat up order dialog. |
| `to-ui-d2-beweise-faelschen-dialog` | Beweise faelschen dialog | The player opens an order against or for another person: Beweise faelschen (forge evidence) dialog. |
| `to-ui-d2-beweise-sichten-dialog` | Beweise sichten dialog | The player opens an order against or for another person: Beweise sichten (review evidence) dialog. |
| `to-ui-d2-target-select-launch` | Building action target pickers | The player opens an order against or for another person: Building action target pickers. |
| `to-ui-d2-divorce-action` | Divorce action | The player opens an order against or for another person: Divorce action. |
| `to-ui-d2-erpressung-dialog` | Erpressung dialog | The player opens an order against or for another person: Erpressung (blackmail) dialog. |
| `to-ui-d2-entfuehrung-start` | Kidnapping action start | The player opens an order against or for another person: Kidnapping action start. |
| `to-ui-d2-action-0x35-dialog` | Pamphlet order dialog, action 0x35 | The player opens an order against or for another person: Pamphlet (smear campaign) order dialog, action 0x35. |
| `to-ui-d2-gegenspionage-dialog` | Sessel vertauschen privilege | The player opens an order against or for another person: Sessel vertauschen (change seats) privilege. |
| `to-ui-d2-verhoer-dialog` | Verhoer privilege dialog | The player opens an order against or for another person: Verhoer (interrogation) privilege dialog. |
| `to-ui-d2-blutrache-curse-dialog` | Zigeuner Blutrache dialog | The player opens an order against or for another person: Zigeuner Blutrache (curse) dialog. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunAlternLassenDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x0058f6a0` | [`d2_RunAlternLassenDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunAlternLassenDialog.c) |
| `d2_RunBeatupDialog` | C source | RELOC | GOLDTL `0x005bf9e0` | [`d2_RunBeatupDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunBeatupDialog.c) |
| `d2_RunBeweiseFaelschenDialog` | C source | RELOC | GOLDTL `0x00589d00` | [`d2_RunBeweiseFaelschenDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunBeweiseFaelschenDialog.c) |
| `d2_RunBeweiseSichtenDialog` | C source | RELOC | GOLDTL `0x005da250` | [`d2_RunBeweiseSichtenDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunBeweiseSichtenDialog.c) |
| `d2_StartEinbruchTargetSelect` | C source | RELOC | GOLDTL `0x005ad5a0` | [`d2_StartEinbruchTargetSelect.c`](../../../../src/Develop/Units/d2.v1/d2_StartEinbruchTargetSelect.c) |
| `d2_RunDivorceAction` | C source | RELOC | GOLDTL `0x005d52d0` | [`d2_RunDivorceAction.c`](../../../../src/Develop/Units/d2.v1/d2_RunDivorceAction.c) |
| `d2_RunErpressungDialog` | C source | RELOC | GOLDTL `0x005d5930` | [`d2_RunErpressungDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunErpressungDialog.c) |
| `d2_StartEntfuehrungDialog` | C source | RELOC | GOLDTL `0x005ae960` | [`d2_StartEntfuehrungDialog.c`](../../../../src/Develop/Units/d2.v1/d2_StartEntfuehrungDialog.c) |
| `d2_RunAction0x35Dialog` | C source | RELOC | GOLDTL `0x005c0d90` | [`d2_RunAction0x35Dialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunAction0x35Dialog.c) |
| `d2_RunGegenspionageDialog` | C source | RELOC | GOLDTL `0x005d7640` | [`d2_RunGegenspionageDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunGegenspionageDialog.c) |
| `d2_OpenVerhoerDialog` | C source | RELOC | GOLDTL `0x005db460` | [`d2_OpenVerhoerDialog.c`](../../../../src/Develop/Units/d2.v1/d2_OpenVerhoerDialog.c) |
| `d2_RunBlutracheDialog` | native disassembly | RELOC | GOLDTL `0x005e5a50` | [`d2_RunBlutracheDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunBlutracheDialog.c) |

## Sub-machines

- [Altern lassen (age a person) dialog](ui-d2-altern-lassen-dialog.md): Graveyard order: pick a target person, then confirm in a two button dialog. Confirm needs 4 action points and one selected worker, sends packet type 0x89 and waits for the command before closing.
- [Beat up order dialog](ui-d2-beatup-dialog.md): Scroll dialog (misc\perga_rolle) that orders a beating of a person, action type 0x1a, HE_PRUEGEL (beating). The price is 0.85 percent of the player's wealth, halved with privilege 0x1b. Four prechecks can end it with a message box.
- [Beweise faelschen (forge evidence) dialog](ui-d2-beweise-faelschen-dialog.md): Domizil cabinet order: pick a target person, choose one of three quality levels on a gauge and confirm. Price is 1, 1.5 or 2 percent of the combined wealth, action points are n, 1.5n or 2n with n = role level / 3 + 2. Confirm sends packet type 0x99.
- [Beweise sichten (review evidence) dialog](ui-d2-beweise-sichten-dialog.md): Privilege handler that lists every person the actor holds evidence against as a card with counts. A click on a card opens the evidence details, from where a court trial can be started. Non player actors skip the UI and start the trial directly.
- [Building action target pickers](ui-d2-target-select-launch.md): Entry points of building actions that first need a target. Each one refuses when the building's owner is blocked, then opens a picker with its own filter and hands the pick to its own follow up dialog. Afterwards the HUD is restored.
- [Divorce action](ui-d2-divorce-action.md): Divorce of a married character. Computer controlled characters decide by two thresholds and divorce without a dialog; a player gets a confirmation dialog and pays a settlement of 8 percent of the wealth to the spouse.
- [Erpressung (blackmail) dialog](ui-d2-erpressung-dialog.md): Blackmail action. A computer character rolls against the evidence it holds and either sends the blackmail or loses favour. A player gets a list of persons with known crimes and picks a victim.
- [Kidnapping action start](ui-d2-entfuehrung-start.md): Entry point of the Entfuehrung (kidnapping) action of a building. It refuses while the building already runs a kidnapping or still holds a prisoner, cancels stale holding actions, then opens the person picker and the kidnapping dialog.
- [Pamphlet (smear campaign) order dialog, action 0x35](ui-d2-action-0x35-dialog.md): The player orders a pamphlet that lowers the town's opinion of another person. Scroll dialog (misc\perga_rolle) that starts action 0x35, HE_PAMPHLET, after five prechecks. The accept button sends the packet with a random value below 0x1d. The action itself is actions/action-0x35-pamphlet.
- [Sessel vertauschen (change seats) privilege](ui-d2-gegenspionage-dialog.md): Office privilege "change seats" (form privillegien\sessel_vertauschen): the holders of the two office ranks below the actor swap their seats (see amt-office-swap). The sources call the function d2_RunGegenspionageDialog (counter espionage), which is misleading. The acting office rank must be 15, 21 or 27; the two ranks below it must be filled. A player confirms in a dialog for 6 action points, a computer character orders directly.
- [Verhoer (interrogation) privilege dialog](ui-d2-verhoer-dialog.md): An office holder has another office holder interrogated and gets a hold over him for a day. It sends action 0x45, HE_ERPRESSUNG (blackmail), with a nonzero mode at +0xb4: for 24 hours instead of 96 the target counts as blackmailed and the holder can use the target's privileges. The mode is 1 here. Non player entities decide without UI and return a status code. The player picks a target from office group 4, then confirms in a two button dialog.
- [Zigeuner Blutrache (curse) dialog](ui-d2-blutrache-curse-dialog.md): Fortune teller order (form Locations\zigeuner\blutrache): pick a target person, choose a curse level on a six step gauge limited by the building's slot capacity, and confirm. Confirm sets a player flag, pays max(level, 1) * 32000 in a foreign building and sends packet type 0x9d, the Zigeuner service action (actions/action-0x9d-zigeuner-visit).

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

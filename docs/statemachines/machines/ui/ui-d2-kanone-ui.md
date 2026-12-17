# Kanone (cannon) aiming screen

Generated from [`data/ui/ui-d2-kanone-ui.json`](../../data/ui/ui-d2-kanone-ui.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Fight and cannon screens](map-ui-combat.md)

Full screen aiming mode of a town cannon. The screen fades out, the view switches to a letterboxed cannon camera with its own controls, the player aims, picks one of three ammunition types and fires, and on leaving the normal view is restored behind a second fade.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-kanone-ui)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 10 | 17 | `position in d2_RunKanoneUI and slot field +4` |

![Kanone (cannon) aiming screen](../../svg/ui/ui-d2-kanone-ui.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Cannon usable?" as s1
    state "Creating slot record" as s2
    state "Slot record there now?" as s3
    state "Fading out" as s4
    state "Aiming" as s5
    state "Aiming, input locked" as s6
    state "Fading back" as s7
    state "Closed" as s8
    state "Not opened" as s9
    [*] --> s0
    s0 --> s1: open
    s1 --> s9: [!has_scene_object]
    s1 --> s4: [slot_found]
    s1 --> s2
    s2 --> s3: command-done
    s3 --> s4: [slot_after_cmd]
    s3 --> s9
    s4 --> s5: fade-done
    s5 --> s6: busy-start
    s6 --> s5: busy-end
    s5 --> s5: click-ammo-0
    s5 --> s5: click-ammo-1
    s5 --> s5: click-ammo-2
    s5 --> s5: fire
    s5 --> s7: click-exit
    s5 --> s7: right-click
    s7 --> s8: fade-done
    s8 --> [*]
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Cannon usable? |  | choice | The cannon needs a scene object and a slot record. |  |
| Creating slot record |  | normal | The game does not know the cannon yet, so it asks for a slot record and waits. cm_SendSlotAddNCta was sent; a nested frame loop with flags 0x20007 waits for it. |  |
| Slot record there now? |  | choice | Second lookup after the command. |  |
| Fading out |  | normal | The normal view fades to black over 0x5a steps. |  |
| Aiming |  | normal | Camera, aim matrices, control states and the hit log are updated each frame from the elapsed game ticks (factor 0.0135 per tick). |  |
| Aiming, input locked |  | normal | The view still follows the camera but exit, ammunition switch and fire are ignored. |  |
| Fading back |  | normal | The cannon view fades out before the normal view is restored. |  |
| Closed |  | final | Controls and helper models are destroyed, viewport, dirty rectangle, HUD, scene context and camera are restored and the slot callback is removed. |  |
| Not opened |  | final | The cannon has no scene object or no slot record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Cannon usable? | The player opens the aiming screen of a cannon. | `shots = 0` |  | `d2_RunKanoneUI.c:145` |
| 1 | Cannon usable? | automatic | `!has_scene_object` | Not opened | The cannon has no scene object, so there is nothing to aim with and the screen does not open. |  |  | `d2_RunKanoneUI.c:151` |
| 2 | Cannon usable? | automatic | `slot_found` | Fading out | The cannon is known; a slot callback is installed and the fade starts. |  | `gm_SetSlotCallback` `d2_StartScreenFade` | `d2_RunKanoneUI.c:171` |
| 3 | Cannon usable? | automatic |  | Creating slot record | The cannon has no slot record yet, so one is requested. |  | `cm_SendSlotAddNCta` | `d2_RunKanoneUI.c:156` |
| 4 | Creating slot record | command-done |  | Slot record there now? | The command finished; the slot record is looked up again. |  | `gm_LookupSlot170ByKey` | `d2_RunKanoneUI.c:165` |
| 5 | Slot record there now? | automatic | `slot_after_cmd` | Fading out | The record was created; the fade starts. |  | `gm_SetSlotCallback` `d2_StartScreenFade` | `d2_RunKanoneUI.c:171` |
| 6 | Slot record there now? | automatic |  | Not opened | The record could not be created. |  |  | `d2_RunKanoneUI.c:167` |
| 7 | Fading out | fade-done |  | Aiming | The view becomes a band with 75 pixel bars above and below, three ammunition models and the barrel are created, the real cannon is hidden and the controls appear. The model starts at ammunition 0; the game restores the last choice for the same cannon. | `ammo = 0` | `d3_SetViewport` `d3_SelectSceneContext` `d3_CreateSceneModelObject` `d2_CreateCannonControls` `d2_UpdateKanoneDialog` `d3_UpdateCannonAimMatrices` | `d2_RunKanoneUI.c:220` |
| 8 | Aiming | busy-start |  | Aiming, input locked | The cannon is marked busy, so the player can look around but not fire, change ammunition or leave. The mark is the dword at +4 of its slot record; what sets it is unknown here. |  |  | `d2_RunKanoneUI.c:326` |
| 9 | Aiming, input locked | busy-end |  | Aiming | The cannon is free again, so the player can fire, change ammunition and leave. |  |  | `d2_RunKanoneUI.c:335` |
| 10 | Aiming | click-ammo-0 |  | Aiming | The first ammunition type is loaded. | `ammo = 0` | `d2_SwitchKanoneMode` | `d2_RunKanoneUI.c:338` |
| 11 | Aiming | click-ammo-1 |  | Aiming | The second ammunition type is loaded. | `ammo = 1` | `d2_SwitchKanoneMode` | `d2_RunKanoneUI.c:341` |
| 12 | Aiming | click-ammo-2 |  | Aiming | The third ammunition type is loaded. | `ammo = 2` | `d2_SwitchKanoneMode` | `d2_RunKanoneUI.c:344` |
| 13 | Aiming | fire |  | Aiming | The cannon fires and the three hit table entries are reset to -1. | `shots++` | `d2_CheckKanoneFireInput` `d2_FireKanone` | `d2_RunKanoneUI.c:348` |
| 14 | Aiming | click-exit |  | Fading back | The player leaves with the exit button. |  | `d2_ShowStatusBanner` `d2_StartScreenFade` | `d2_RunKanoneUI.c:328` |
| 15 | Aiming | right-click |  | Fading back | The player right clicks, which dismisses the dialog. |  | `d2_ShowStatusBanner` `d2_StartScreenFade` | `d2_RunKanoneUI.c:328` |
| 16 | Fading back | fade-done |  | Closed | Everything created for the cannon view is removed and the town view returns with a fade in. |  | `d2_DestroyForm` `d3_DestroyObject` `d3_SetViewport` `d2_RestoreHudPanels` `d3_SelectSceneContext` `gm_SetSlotCallback` | `d2_RunKanoneUI.c:363` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunKanoneUI(building) | The game calls this function. |
| `command-done` | cm_GetCommandStatus nonzero | The command that creates the cannon slot record was processed. |
| `fade-done` | Fade sprite reports bit 4 | The screen fade reached its end. |
| `click-ammo-0` | First ammunition button (+0xc8) | The player clicks this control of the dialog. |
| `click-ammo-1` | Second ammunition button (+0xcc) | The player clicks this control of the dialog. |
| `click-ammo-2` | Third ammunition button (+0xd0) | The player clicks this control of the dialog. |
| `fire` | d2_CheckKanoneFireInput nonzero | The fire button or key was used and the cannon is ready. |
| `click-exit` | Exit button (+0xbc) | The player clicks this control of the dialog. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |
| `busy-start` | Slot field +4 becomes nonzero | The cannon slot record reports the cannon as busy. |
| `busy-end` | Slot field +4 returns to 0 | The cannon slot record reports the cannon as free. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_scene_object` | input | bool | 1 |  | The cannon building has a 3D scene object. |
| `slot_found` | input | bool | 1 |  | gm_LookupSlot170ByKey finds the cannon's slot record at the first try. |
| `slot_after_cmd` | input | bool | 1 |  | The slot record exists after the add command was processed. |
| `busy` | input | bool | 0 |  | Field +4 of the cannon slot record is nonzero. While set the player can neither leave, switch ammunition nor fire; its exact meaning is not established. |
| `ammo` | internal | int | 0 | 0..2 | Selected ammunition model, state field +0xa0, 0..2. |
| `shots` | output | int | 0 |  | Shots fired in this session. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunKanoneUI` | C source | RELOC | GOLDTL `0x00586c10` | [`d2_RunKanoneUI.c`](../../../../src/Develop/Units/d2.v1/d2_RunKanoneUI.c) |

## Sub-machines

- [Kanone camera mouse drag latch](ui-d2-kanone-camera-drag.md): Mouse drag latch of the Kanone (cannon) aiming camera. Holding the left button inside the play area latches an anchor and then turns the camera by the cursor delta. Without a drag the camera is steered by the arrow keys and the screen edges.
- [Kanone dialog control gates](ui-d2-kanone-dialog-controls.md): Enable and check flags of the Kanone (cannon) dialog controls, recomputed on every refresh: the three ammunition radio buttons, the fire button and the second action button.
- [Kanone shift key ramp](ui-d2-kanone-shift-ramp.md): Ramp value at +0x20 of the Kanone (cannon) state. It rises while the shift speed key is down and falls twice as fast when it is up. The fire button of the cannon dialog is only enabled while the value is at most 0.01.

## Notes

- Status RELOC in GOLD, GoldTL and GoldDETL. The GOLD body is 25 bytes longer (2501 against 2476); line numbers follow the GoldTL body and the GOLD difference was not examined.
- Per frame details are separate machines by another author: ui-d2-kanone-camera-drag, ui-d2-kanone-shift-ramp and ui-d2-kanone-dialog-controls.
- The names of the three ammunition types are not in this file. That ammo follows the clicked button is assumed from d2_SwitchKanoneMode(obj, S, res, 0/1/2, flags); the callee was not read here.
- d2_ActiveCannonUiState remembers aim rotation and ammunition per cannon id and is reset when another cannon is opened (lines 250 to 258). The selected ammunition is clamped to the control maximum f_dc (line 307).
- Main loop flags 0x2656c7. The loop can also end through any other close request; that path is not modelled as an extra event.

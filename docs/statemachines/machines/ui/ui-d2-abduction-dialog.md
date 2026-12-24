# Abduction cell menu

Generated from [`data/ui/ui-d2-abduction-dialog.json`](../../data/ui/ui-d2-abduction-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Interior menu of the cell that holds an abducted person (Entfuehrung, abduction). While the loop runs it registers clickable status texts on scene objects and starts one of three sub dialogs when the matching object is clicked: start an abduction, demand ransom (Loesegeld), or try to free the own captive.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-abduction-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Abduction cell menu](../../svg/ui/ui-d2-abduction-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Menu loop" as s1
    state "Cleanup" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: click-abduct [menu_flag]
    s1 --> s1: click-ransom [menu_flag]
    s1 --> s1: click-rescue [has_entity && rescue_offered]
    s1 --> s1: outside-close
    s1 --> s2: frame [close_requested]
    s1 --> s1: frame
    s2 --> s3: [created && has_entity]
    s2 --> s3
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog function has not been called. Nothing of it is on screen. |  |
| Menu loop |  | normal | Frame mask 0x67fff. Status texts are registered again every frame with flag 0x16. |  |
| Cleanup |  | choice | After the loop the function removes the stand-in character it created, if any. |  |
| Closed |  | final | The cell menu has ended and the caller regains control. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Menu loop | If the character stands in another universe it is asked to walk to dummy_EINGANG_ZELLE. | `created = has_entity && needs_actor`<br>`last_action = 0`<br>`close_requested = 0` | `gm_LookupEntityRecordById` `ch_SpawnEntityCharacter` `cm_RequestChrMoveToUniverse` `d2_ClearStatusTextSlots` | `d2_RunKerkerZelleMenu.c:43` |
| 1 | Menu loop | click-abduct | `menu_flag` | Menu loop | The player clicks the object that starts a new abduction. The abduction planning dialog opens on top. | `last_action = 1` | `d2_StartEntfuehrungDialog` | `d2_RunKerkerZelleMenu.c:73` |
| 2 | Menu loop | click-ransom | `menu_flag` | Menu loop | The player clicks the object for ransom. The Loesegeld (ransom) dialog opens on top. | `last_action = 2` | `d2_RunLoesegeldDialog` | `d2_RunKerkerZelleMenu.c:76` |
| 3 | Menu loop | click-rescue | `has_entity && rescue_offered` | Menu loop | The player clicks the rescue object, offered only while the local player's own character is held. The rescue attempt runs. | `last_action = 3` | `d2_AttemptThiefRescue` | `d2_RunKerkerZelleMenu.c:79` |
| 4 | Menu loop | outside-close |  | Menu loop | The loop has no exit of its own. A sub dialog or the frame loop asks it to close. | `close_requested = 1` |  | `d2_RunKerkerZelleMenu.c:62` |
| 5 | Menu loop | frame | `close_requested` | Cleanup | The close request ends the menu loop. |  |  | `d2_RunKerkerZelleMenu.c:62` |
| 6 | Menu loop | frame |  | Menu loop | A frame without a relevant click. The hover texts on the cell objects are registered again so they stay clickable. |  | `RegisterStatusText` | `d2_RunKerkerZelleMenu.c:63` |
| 7 | Cleanup | automatic | `created && has_entity` | Closed | The captive had no visible character, so a temporary one was created for the scene. It is destroyed again. | `created = 0` | `ch_DestroyCharacter` | `d2_RunKerkerZelleMenu.c:85` |
| 8 | Cleanup | automatic |  | Closed | No temporary character was created, nothing to remove. |  |  | `d2_RunKerkerZelleMenu.c:89` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunKerkerZelleMenu(record, universe) | The player opens the cell of an abducted person in the hideout. |
| `click-abduct` | Clicked object is the abduct text | The player clicks the text that starts or continues the abduction. |
| `click-ransom` | Clicked object is the ransom text | The player clicks the text that demands a ransom for the captive. |
| `click-rescue` | Clicked object is the rescue text | The player clicks the text that tries to free the captive. |
| `outside-close` | A callee or the frame loop requests the close | Something other than this dialog asked for the close, for example a called sub dialog or a jump to an outer screen. |
| `frame` | main_RunFrameLoop returns | One pass of the modal frame loop has drawn the screen and read the mouse and keyboard. The dialog now looks at the result. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_entity` | input | bool | 1 |  | record +0x65 is not -1 and the entity record exists. |
| `needs_actor` | input | bool | 0 |  | The entity has no character object and its kind is not 6 or 7. |
| `menu_flag` | input | bool | 1 |  | d2_SelectedEntityUiFlags & 0x200: the abduct and ransom texts are registered. |
| `rescue_offered` | input | bool | 0 |  | The entity is the local player and its byte +0x1b1 is above 0. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested as seen by this loop. |
| `created` | internal | bool | 0 |  | A temporary character was created at dummy_EINGANG_ZELLE. |
| `last_action` | output | int | 0 | 0 = none, 1 = d2_StartEntfuehrungDialog, 2 = d2_RunLoesegeldDialog, 3 = d2_AttemptThiefRescue | Sub dialog started last. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunKerkerZelleMenu` | C source | RELOC | GOLD `0x005a5d10` | [`d2_RunKerkerZelleMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunKerkerZelleMenu.c) |

## Sub-machines

- [Breakout attempt of the captive player](ui-d2-thief-rescue-attempt.md): Runs when the local player's own character is held captive and the player clicks the breakout text in the cell. After a confirmation box and an action point check it rolls once against a chance built from three skills. Success frees the character and ends the kidnapping action, failure only posts messages. Both ends leave the interior UI mode.

## Notes

- Addresses: GOLD 0x005a5d10, GOLDDE 0x005a5bc0, GOLDTL 0x005af140 and GOLDDETL 0x00593b40.
- The body never writes d2_DialogCloseRequested. The loop ends when a sub dialog or the frame loop requests the close.
- The status texts are registered on the scene objects named by the GOLD strings "contact_ENTFUEHREN" (abduct), "contact_LOESEGELD" (ransom) and "contact_AUSBRECHEN" (break out), read from Europa1400Gold.exe.

# Privilegien (office privileges) list

Generated from [`data/ui/ui-d2-privilegien-dialog.json`](../../data/ui/ui-d2-privilegien-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

List of the privileges the local player may use. Mode 2 lists the player's own privileges; mode 10 lists those the player may use through another office holder who is under the player's influence (action 0x45). Clicking a privilege hides the list and runs that privilege through gm_CheckPrivilege.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-privilegien-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 7 | 14 | `mode (local): 2 or 10` |

Reviewed: a second reader compared every transition with the code.

![Privilegien (office privileges) list](../../svg/ui/ui-d2-privilegien-dialog.svg)

```mermaid
stateDiagram-v2
    state "Entry checks" as s0
    state "Privilege message shown" as s1
    state "Returned∶ tutorial forbids" as s2
    state "Own privileges listed" as s3
    state "Other holder's privileges listed" as s4
    state "Privilege dialog open (list hidden)" as s5
    state "List closed" as s6
    [*] --> s0
    s0 --> s1: call [inJail]
    s0 --> s2: call [!tutFlag]
    s0 --> s3: call
    s3 --> s4: toggle [proxy]
    s4 --> s3: toggle
    s4 --> s3: tick [!proxy]
    s3 --> s3: tick
    s4 --> s4: tick
    s3 --> s5: pick
    s4 --> s5: pick
    s5 --> s3: returned [mode == 2]
    s5 --> s4: returned [mode == 10]
    s3 --> s6: rmb
    s4 --> s6: rmb
    s1 --> [*]
    s2 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Entry checks |  | initial | The player opens the privileges book. |  |
| Privilege message shown |  | final | The player currently cannot use privileges and only gets a message (d2_ShowPrivilegMessage). |  |
| Returned: tutorial forbids |  | final | The tutorial has not unlocked the privileges book. |  |
| Own privileges listed | `2` | normal | Header text 0x1cdd. Usable privileges (check result 2) are clickable, known but unavailable ones (result 9) are greyed. If another office holder is available a switch line (text 0x1cdc) is shown. |  |
| Other holder's privileges listed | `10` | normal | Header text 0x1cde. The list shows what the player can do through the other office holder (check result 10); the switch line (text 0x1cdb) leads back. |  |
| Privilege dialog open (list hidden) |  | normal | The chosen privilege runs its own dialog, for example law change, embezzlement or expelling a worker. |  |
| List closed |  | final | The privileges book is closed and the tutorial is told so (input 8, phase 1). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Entry checks | call | `inJail` | Privilege message shown | The player is barred from using privileges, so only the notice appears. |  | `d2_ShowPrivilegMessage` | `d2_ShowPrivilegien.c:123` |
| 1 | Entry checks | call | `!tutFlag` | Returned: tutorial forbids | The tutorial does not allow the privileges book yet. |  | `d2_TutorialAllowsFlag` | `d2_ShowPrivilegien.c:127` |
| 2 | Entry checks | call |  | Own privileges listed | The book opens on the player's own privileges. | `mode = 2` | `d2_DispatchTutorialInput` `d2_LoadForm` | `d2_ShowPrivilegien.c:135` |
| 3 | Own privileges listed | toggle | `proxy` | Other holder's privileges listed | The player switches to the privileges of the office holder they control. | `mode = 10` |  | `d2_ShowPrivilegien.c:248` |
| 4 | Other holder's privileges listed | toggle |  | Own privileges listed | The player switches back to their own privileges. | `mode = 2` |  | `d2_ShowPrivilegien.c:248` |
| 5 | Other holder's privileges listed | tick | `!proxy` | Own privileges listed | The influence over the other office holder has ended, so the list falls back to the player's own privileges. | `mode = 2` | `he_StartHandlungSearch` `gm_CheckPrivilege` | `d2_ShowPrivilegien.c:162` |
| 6 | Own privileges listed | tick |  | Own privileges listed | The list is checked again and redrawn if any privilege became available or unavailable. |  | `he_StartHandlungSearch` `gm_CheckPrivilege` | `d2_ShowPrivilegien.c:172` |
| 7 | Other holder's privileges listed | tick |  | Other holder's privileges listed | The list is checked again and redrawn if any privilege changed. |  | `he_StartHandlungSearch` `gm_CheckPrivilege` | `d2_ShowPrivilegien.c:172` |
| 8 | Own privileges listed | pick |  | Privilege dialog open (list hidden) | The player uses one of their own privileges (request kind 3). | `ran++` | `d2_SetFormVisibility` `gm_CheckPrivilege` | `d2_ShowPrivilegien.c:254` |
| 9 | Other holder's privileges listed | pick |  | Privilege dialog open (list hidden) | The player uses a privilege through the other office holder (request kind 4). | `ran++` | `d2_SetFormVisibility` `gm_CheckPrivilege` | `d2_ShowPrivilegien.c:254` |
| 10 | Privilege dialog open (list hidden) | returned | `mode == 2` | Own privileges listed | The privilege dialog closed; if it was carried out the list is redrawn so the used privilege is no longer offered. |  | `d2_SetFormVisibility` | `d2_ShowPrivilegien.c:263` |
| 11 | Privilege dialog open (list hidden) | returned | `mode == 10` | Other holder's privileges listed | The privilege dialog closed and the other holder's list is shown again. |  | `d2_SetFormVisibility` | `d2_ShowPrivilegien.c:263` |
| 12 | Own privileges listed | rmb |  | List closed | The player right clicks to close the book. |  | `d2_DestroyForm` `d2_DispatchTutorialInput` | `d2_ShowPrivilegien.c:269` |
| 13 | Other holder's privileges listed | rmb |  | List closed | The player right clicks to close the book. |  | `d2_DestroyForm` `d2_DispatchTutorialInput` | `d2_ShowPrivilegien.c:269` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | Game code opens this dialog. |
| `tick` | Periodic check | Every 500 game ticks, or at once after a change, the list entries are checked again with gm_CheckPrivilege for all 0x3a privileges. |
| `rmb` | Right mouse button released | The player releases the right mouse button, the usual way to back out of a dialog. |
| `toggle` | Switch line clicked | The player clicks the line in window 3 that switches between the own list and the other person's list. |
| `pick` | Privilege clicked | The player clicks one of the listed privileges. |
| `returned` | Privilege handler returns | The dialog of the chosen privilege has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `inJail` | input | bool | 0 |  | Player byte +0x1b1 is nonzero; the privileges are blocked and only a message is shown. The exact meaning of the byte was not established here. |
| `tutFlag` | input | bool | 1 |  | d2_TutorialAllowsFlag(2) != 0. |
| `proxy` | input | bool | 0 |  | An action 0x45 whose field +0xac is the local player's id names another person (field +0xb0) whose privileges the player may use (ptr != 0). The search for that action runs only while mask 0x100 of the player's word +0x1c8 is set or a person was already found on the previous check. |
| `mode` | internal | int | 2 | 2 = own privileges, 10 = privileges of the other office holder | Which list is shown. |
| `usedOk` | input | bool | 1 |  | The privilege call returned a value with bit 0x80 (it was carried out). |
| `ran` | output | int | 0 |  | Number of privileges started from the list. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowPrivilegien` | C source | RELOC | GOLDTL `0x005d4a20` | [`d2_ShowPrivilegien.c`](../../../../src/Develop/Units/d2.v1/d2_ShowPrivilegien.c) |

## Notes

- gm_CheckPrivilege is used in four request kinds: 1 and 2 query the state for the own or the other list, 3 and 4 execute. The privilege dialogs in this group (ui-d2-gesetz-dialog, ui-d2-unterschlagung-dialog, ui-d2-expel-worker-dialog) receive request kind 3 or 4 as their first request field.
- More than 9 entries add scroll buttons to the list.
- The form name and message are macros (PRIV_FORM, PRIV_MESSAGE) per edition. GOLD is 1403 bytes, GOLDTL and GOLDDETL 1400.
- usedOk is declared for documentation; the redraw after a used privilege is not modelled as a separate state.

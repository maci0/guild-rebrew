# Lageroptionen (storage options) dialog

Generated from [`data/ui/ui-d2-lager-options.json`](../../data/ui/ui-d2-lager-options.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Storage dialog of a business. It shows the stock grid and offers two upgrades: more storage slots (8000 per step, action 0x12, chosen per axis in a room plan dialog) and a larger capacity (0x3200 after a confirmation, action 0x13). Running upgrade actions are counted so the limits of the building type are respected.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-lager-options)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Lageroptionen (storage options) dialog](../../svg/ui/ui-d2-lager-options.svg)

```mermaid
stateDiagram-v2
    state "Entry checks" as s0
    state "Returned without a form" as s1
    state "Storage options open" as s2
    state "In d2_RunRoomSlotDialog" as s3
    state "Yes/no box 0x113" as s4
    state "Dialog closed" as s5
    [*] --> s0
    s0 --> s1: call [ownerBlocked || !haveStorage]
    s0 --> s2: call
    s2 --> s3: btn-slots [!slotsMax]
    s3 --> s2: returned [axis != 0 && money8000 && paid]
    s3 --> s2: returned
    s2 --> s4: btn-capacity [!multi && capLevel ＜ 3 && !capPending && money1…]
    s4 --> s2: answer [yes && paid]
    s4 --> s2: answer
    s2 --> s5: rmb [tutClose]
    s1 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Entry checks |  | initial | The player clicks the storage of a business. |  |
| Returned without a form |  | final | The player may not manage this building or it has no storage, so nothing opens. |  |
| Storage options open |  | normal | Form Handel\Handel_Lageroptionen. Texts 0xfe to 0x107 show the slot counts per axis against the limits, the price 8000 and any pending expansion; text 0x103 shows the capacity level and price 0x3200. The stock grid is refreshed every frame. Loop flags 0x657c7. |  |
| In d2_RunRoomSlotDialog |  | normal | The player sees the storage room plan and chooses in which direction to add slots. |  |
| Yes/no box 0x113 |  | normal | The player is asked to confirm the capacity upgrade for 0x3200. |  |
| Dialog closed |  | final | The camera returns to normal, the form is destroyed and the tutorial is told the storage dialog closed (input 0x1d, phase 1). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Entry checks | call | `ownerBlocked \|\| !haveStorage` | Returned without a form | The owner check fails or no storage object exists. |  | `d2_CheckOwnerBlocked` `gm_QueryEntities` | `0x005be151` |
| 1 | Entry checks | call |  | Storage options open | The storage dialog opens and the tutorial is told so (input 0x1d). |  | `d2_DispatchTutorialInput` `d2_LoadForm` `d2_CreateButtonRow` `d2_ResetBuildingUiSlots` | `0x005be20b` |
| 2 | Storage options open | btn-slots | `!slotsMax` | In d2_RunRoomSlotDialog | The player wants more storage slots and is shown the room plan with built and pending slots. |  | `d2_RunRoomSlotDialog` | `0x005be4a5` |
| 3 | In d2_RunRoomSlotDialog | returned | `axis != 0 && money8000 && paid` | Storage options open | The player chose a direction and paid 8000. If an expansion order for that direction is already running its count is raised, otherwise a new building action 0x12 with one extra slot in that direction is sent. | `slotOrders++` | `gm_SumQueryEntryValues` `gm_CheckEntityStock` `cm_RequestMoveCredits` `cm_StepCommandQueue` `gm_GetEntityTableEntry` `cm_SendCopyEntityData` | `0x005be539` |
| 4 | In d2_RunRoomSlotDialog | returned |  | Storage options open | The player cancelled, lacks 8000 or the payment failed, so nothing is ordered. |  | `gm_SumQueryEntryValues` | `0x005be4cc` |
| 5 | Storage options open | btn-capacity | `!multi && capLevel < 3 && !capPending && money12800` | Yes/no box 0x113 | The player wants a larger storage and can afford it, so the price is put to a yes/no question. |  | `gm_CheckEntityStock` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `0x005be82b` |
| 6 | Yes/no box 0x113 | answer | `yes && paid` | Storage options open | The player pays 0x3200 and the capacity upgrade (building action 0x13) is ordered. The button then shows the in progress text. | `capOrders++`<br>`capPending = 1` | `cm_RequestMoveCredits` `gm_GetEntityTableEntry` `cm_SendCopyEntityData` | `0x005be862` |
| 7 | Yes/no box 0x113 | answer |  | Storage options open | The player declined or the payment failed. |  |  | `0x005be82b` |
| 8 | Storage options open | rmb | `tutClose` | Dialog closed | The player right clicks to leave the storage, unless the tutorial currently forbids closing windows. |  | `d2_CanCloseWindowDuringTutorial` `d3_EndCameraAndUiMode` `d2_DestroyForm` `d2_DispatchTutorialInput` | `0x005beb6c` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | Game code opens this dialog. |
| `btn-slots` | First button: more slots | The player presses the slot expansion button; it is greyed out when both axes are at the limit. |
| `btn-capacity` | Second button: more capacity | The player presses the capacity button; it is greyed out at level 3 or while an upgrade runs. |
| `returned` | Room plan dialog returns | The player has chosen an axis or cancelled. |
| `answer` | Yes/no box answered | The player answers the capacity upgrade question. |
| `rmb` | Right mouse button released | The player releases the right mouse button, the usual way to back out of a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ownerBlocked` | input | bool | 0 |  | d2_CheckOwnerBlocked(building) != 0: the building's master runs the business and the player is told 'X is taking care of that!' (see character-script-flag). |
| `haveStorage` | input | bool | 1 |  | A storage object (type 0x2a or 0x116) was found for the building. |
| `axis` | input | int | 1 | 0 = cancelled, 1 = first axis, 2 = second axis | Result of d2_RunRoomSlotDialog. |
| `money8000` | input | bool | 1 |  | gm_CheckEntityStock(player, 8000, town) != 0. |
| `money12800` | input | bool | 1 |  | gm_CheckEntityStock(player, 0x3200, town) != 0. |
| `paid` | input | bool | 1 |  | The payment command finished with status 1. |
| `yes` | input | bool | 1 |  | The yes/no box (text 0x113) returned nonzero. |
| `slotsMax` | input | bool | 0 |  | Built plus pending slots have reached the prototype limits on both axes. |
| `capLevel` | internal | int | 0 | 0..3 | Storage capacity level (object quantity field), 0 to 3. |
| `capPending` | internal | bool | 0 |  | A capacity upgrade action 0x13 is running. |
| `multi` | input | bool | 0 |  | Sign bit of the game flag byte at 0x7747b0 is set; the capacity button is then disabled. |
| `tutClose` | input | bool | 1 |  | d2_CanCloseWindowDuringTutorial() == 1. |
| `slotOrders` | output | int | 0 |  | Slot upgrades ordered in this visit. |
| `capOrders` | output | int | 0 |  | Capacity upgrades ordered in this visit. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowLagerOptions` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005be140` | [`d2_ShowLagerOptions.c`](../../../../src/Develop/Units/d2.v1/d2_ShowLagerOptions.c) |

## Notes

- Transitions were read from the GOLDTL native code (function status SIZE_MISMATCH); the C body in the repository agrees with the native control flow where it was compared.
- Storage objects of type 0x116 have a single slot axis and use texts 0x104 to 0x107 and the plain production slot grid; type 0x2a has two axes (limits at prototype bytes +0x240 and +0x241, single axis limit at +0x242).
- When capacity is at level 3 and both axes are full, both buttons are removed and text 0x112 is shown instead.
- Each payment waits in a cm_StepCommandQueue loop for the command status; the paid amount is also added to player table entry field +0x50.
- The C body in the repository mirrors the native code and carries GOLDDETL addresses (0x005a05a0) beside the GOLDTL ones. GOLD has no entry in functions.tsv.
- capLevel is not advanced here; it rises when the building action completes.

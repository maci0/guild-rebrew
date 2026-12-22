# Cursor display counter slots

Generated from [`data/ui/ui-d2-display-counter-slots.json`](../../data/ui/ui-d2-display-counter-slots.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Trade and inventory dialogs](map-ui-goods.md)

d2_DisplayCounters holds 6 slots of (resource key, amount) that d2_DrawCursorAndCounters draws next to the mouse cursor: the goods or workers the player has picked up in a trade, equipment or training dialog. A slot is free when its key is -1. The model follows one key.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-display-counter-slots)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 9 | `d2_DisplayCounters[i].key` |

Reviewed: a second reader compared every transition with the code.

![Cursor display counter slots](../../svg/ui/ui-d2-display-counter-slots.svg)

```mermaid
stateDiagram-v2
    state "key -1 free" as s0
    state "key set" as s1
    [*] --> s0
    s0 --> s1: add [n != 0 && free_slot]
    s0 --> s0: add [n == 0 || !free_slot]
    s1 --> s1: add [n != 0]
    s1 --> s0: sub [amount - n == 0]
    s1 --> s1: sub [amount - n != 0]
    s0 --> s1: set [n != 0 && free_slot]
    s1 --> s1: set [n != 0]
    s1 --> s0: set [n == 0]
    s1 --> s0: reset
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| key -1 free | `-1` | initial | Nothing of this good hangs at the cursor. |  |
| key set |  | normal | The cursor shows this good's icon with the amount. CountDisplayCounters counts the slot, which the dialogs use to tell whether the player holds something. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | key -1 free | add | `n != 0 && free_slot` | key set | The player picks up the first units of a good; a free slot takes the key. The slot's old value (0 after a reset) is added to. | `amount = amount + n` |  | `d2_AddDisplayCounter.c:33` |
| 1 | key -1 free | add | `n == 0 \|\| !free_slot` | key -1 free | A zero amount is ignored, and with all 6 slots taken the seventh good is not shown. |  |  | `d2_AddDisplayCounter.c:30` |
| 2 | key set | add | `n != 0` | key set | More of the same good is picked up. The slot is kept even if the sum reaches 0. | `amount = amount + n` |  | `d2_AddDisplayCounter.c:34` |
| 3 | key set | sub | `amount - n == 0` | key -1 free | The player puts back the last units, so the icon disappears from the cursor. | `amount = 0` |  | `d2_SubDisplayCounter.c:24` |
| 4 | key set | sub | `amount - n != 0` | key set | Part of the carried amount is put back. | `amount = amount - n` |  | `d2_SubDisplayCounter.c:23` |
| 5 | key -1 free | set | `n != 0 && free_slot` | key set | A dialog sets the carried amount directly. | `amount = n` |  | `d2_SetDisplayCounter.c:36` |
| 6 | key set | set | `n != 0` | key set | The carried amount is replaced. | `amount = n` |  | `d2_SetDisplayCounter.c:36` |
| 7 | key set | set | `n == 0` | key -1 free | Setting 0 frees the slot. | `amount = 0` |  | `d2_SetDisplayCounter.c:38` |
| 8 | key set | reset |  | key -1 free | All carried goods are dropped from the cursor. | `amount = 0` |  | `ResetDisplayCounters.c:11` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `add` | d2_AddDisplayCounter(key, n) | Add n of this good to the amount the cursor carries. n == 0 is ignored. |
| `sub` | d2_SubDisplayCounter(key, n) | Take n back from the amount the cursor carries (GOLDTL only). |
| `set` | d2_SetDisplayCounter(key, n) | Set the carried amount to n. |
| `reset` | ResetDisplayCounters() | Drop everything the cursor carries, used when a dialog opens or closes. d2_InitOverlayState clears the slots the same way. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `amount` | output | int | 0 |  | d2_DisplayCounters[i].val: the number drawn under the item icon at the cursor. For keys 0xdf to 0x3ba the value -1 is drawn as a text string instead of a number. |
| `n` | input | int | 1 |  | Amount passed to the add, subtract or set call. |
| `free_slot` | input | bool | 1 |  | At least one of the 6 slots has key -1, so a new key can be stored. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_AddDisplayCounter` | C source | RELOC | GOLDTL `0x00473690` | [`d2_AddDisplayCounter.c`](../../../../src/Develop/Units/d2.v1/d2_AddDisplayCounter.c) |
| `d2_SubDisplayCounter` | C source | RELOC | GOLDTL `0x00473700` | [`d2_SubDisplayCounter.c`](../../../../src/Develop/Units/d2.v1/d2_SubDisplayCounter.c) |
| `d2_SetDisplayCounter` | C source | RELOC | GOLDTL `0x00473750` | [`d2_SetDisplayCounter.c`](../../../../src/Develop/Units/d2.v1/d2_SetDisplayCounter.c) |
| `ResetDisplayCounters` | C source | RELOC | GOLDTL `0x004737c0` | [`ResetDisplayCounters.c`](../../../../src/Develop/Units/d2.v1/ResetDisplayCounters.c) |
| `CountDisplayCounters` | C source | RELOC | GOLDTL `0x004737e0` | [`d2_UpdateSelectedControl.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateSelectedControl.c) |
| `d2_DrawCursorAndCounters` | C source | RELOC | GOLDTL `0x00473800` | [`d2_DrawCursorAndCounters.c`](../../../../src/Develop/Units/d2.v1/d2_DrawCursorAndCounters.c) |

## Notes

- d2_SubDisplayCounter exists only in GOLDTL (functions.tsv) and has no caller in the reconstruction; GOLD and GOLDDETL have the add, set and reset functions.
- d2_DrawCursorAndCounters draws up to 6 held slots in rows of 3 beside the cursor, skipping it all while d2_SuppressOverlay is set.
- Which callers own which keys (goods ids, worker ids) is not modelled here; see the dialog machines that test CountDisplayCounters, such as ui-d2-equipment-dialog.
- The GOLDTL address of ResetDisplayCounters comes from functions.tsv; the source file annotates only GOLDDETL 0x004664c0.
- d2_InitOverlayState.c:92 also clears all slots at overlay start.

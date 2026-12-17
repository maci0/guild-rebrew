# Loesegeld ransom action

Generated from [`data/game-rules/loesegeld-action.json`](../../data/game-rules/loesegeld-action.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Crimes, privileges and laws](map-game-rules-law.md)

Loesegeld (ransom) action of the Diebesgilde (thieves guild). The entity in +0xac is asked to pay the amount in +0xb4 to the entity in +0xb0. A player answers a popup, an NPC decides by a roll once the due time passes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/loesegeld-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 12 | `HE_ACTION_RECORD.action_state` |

Not yet reviewed by a second reader.

![Loesegeld ransom action](../../svg/game-rules/loesegeld-action.svg)

```mermaid
stateDiagram-v2
    state "0 Show demand" as s0
    state "1 Await answer" as s1
    state "2 NPC decides" as s2
    state "3 Paid" as s3
    state "-1 Answered" as s4
    state "Action freed" as s5
    state "any state" as any_state
    [*] --> s0
    any_state --> s5: tick [!(victim_found && receiver_found)]
    s0 --> s2: tick [!victim_is_player && due]
    s0 --> s1: tick [victim_is_player]
    s1 --> s4: tick [prompt_active && button == 2]
    s1 --> s5: tick [prompt_active && button == 1 && !building_found]
    s1 --> s4: tick [prompt_active && button != -1]
    s2 --> s5: tick [roll ＞ 0x14 && !building_found]
    s2 --> s3: tick [roll ＞ 0x14]
    s2 --> s5: tick
    s3 --> s5: tick [kidnap_action]
    s3 --> s5: tick
    s4 --> s5: tick
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Show demand | `0` | initial | The ransom demand has been created and not yet shown to the victim. |  |
| 1 Await answer | `1` | normal | The human victim sees the ransom popup and has not answered. |  |
| 2 NPC decides | `2` | normal | An AI victim is about to decide by a dice roll whether to pay. |  |
| 3 Paid | `3` | normal | The ransom was paid and the victim is free. The kidnapping action still has to be closed. |  |
| -1 Answered | `-1` | normal | The demand is settled. The action is only waiting to be freed. |  |
| Action freed |  | final | The ransom action no longer exists. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | tick | `!(victim_found && receiver_found)` | Action freed | The victim or the kidnapper no longer exists, so the demand is dropped. | `freed = 1` | `he_FreeAction` | `gm_HandleLoesegeld.c:254` |
| 1 | 0 Show demand | tick | `!victim_is_player && due` | 2 NPC decides | An AI victim gets no popup. The same call goes on with the decision step; fire tick again to run it. |  |  | `gm_HandleLoesegeld.c:57` |
| 2 | 0 Show demand | tick | `victim_is_player` | 1 Await answer | The human victim gets the popup Diebesgilde_Loesegeld_Msg with text 0x19cb naming the amount. |  | `d2_CreateActionPopupSlot` `io_AppendText` | `gm_HandleLoesegeld.c:62` |
| 3 | 1 Await answer | tick | `prompt_active && button == 2` | -1 Answered | The player pays: the money goes to the kidnapper, the victim is unblocked and walks home. The code writes state 3 and then -1 before it returns (lines 140 and 163). | `paid = 1` | `he_PostEntityMessage` `cm_SendBlockCharacter` `cm_RequestTransferCurrencyNoKill` `ch_StartMovement` `cm_RequestChangeAttribute` | `gm_HandleLoesegeld.c:74` |
| 4 | 1 Await answer | tick | `prompt_active && button == 1 && !building_found` | Action freed | The player refuses and the thieves guild building is gone, so the action ends without a message. | `freed = 1` | `he_FreeAction` | `gm_HandleLoesegeld.c:145` |
| 5 | 1 Await answer | tick | `prompt_active && button != -1` | -1 Answered | The player refuses to pay. The kidnapper is told with message 0x19d5 when the button is 1. |  | `he_MessageBoxQuickjump` | `gm_HandleLoesegeld.c:163` |
| 6 | 2 NPC decides | tick | `roll > 0x14 && !building_found` | Action freed | The AI victim would pay, but the thieves guild building is gone. The action ends. | `freed = 1` | `he_FreeAction` | `gm_HandleLoesegeld.c:169` |
| 7 | 2 NPC decides | tick | `roll > 0x14` | 3 Paid | The AI victim pays (79 of 100 rolls): the money goes to the kidnapper and the victim is released and walks home. | `paid = 1` | `he_PostEntityMessage` `cm_SendBlockCharacter` `cm_RequestTransferCurrencyNoKill` `ch_StartMovement` `cm_RequestChangeAttribute` | `gm_HandleLoesegeld.c:225` |
| 8 | 2 NPC decides | tick |  | Action freed | The AI victim refuses (21 of 100 rolls). The kidnapper gets refusal message 0x19d5. | `freed = 1` | `he_PostEntityMessage` `he_FreeAction` | `gm_HandleLoesegeld.c:231` |
| 9 | 3 Paid | tick | `kidnap_action` | Action freed | The matching kidnapping action (type 0x3d) is told to end, then this action is freed in the same call. | `freed = 1` | `he_StartHandlungSearch` `cm_SendSetHE` `he_FreeAction` | `gm_HandleLoesegeld.c:244` |
| 10 | 3 Paid | tick |  | Action freed | No kidnapping action is left to close. The ransom action is freed. | `freed = 1` | `he_FreeAction` | `gm_HandleLoesegeld.c:241` |
| 11 | -1 Answered | tick |  | Action freed | The settled demand is cleaned up. | `freed = 1` | `he_FreeAction` | `gm_HandleLoesegeld.c:248` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | gm_HandleLoesegeld(action) | Action update. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `victim_found` | input | bool | 1 |  | Entity +0xac resolves. It pays the ransom and is released. |
| `receiver_found` | input | bool | 1 |  | Entity +0xb0 resolves. It receives the ransom. |
| `victim_is_player` | input | bool | 1 |  | Kind byte of the +0xac entity is 6 or 7. |
| `due` | input | bool | 1 |  | gm_CompareGameTime(action +0x52, gm_GameTime) <= 0. |
| `prompt_active` | input | bool | 1 |  | he_ActivePromptActorId equals the popup of this action. |
| `button` | input | int | -1 | 1 = refuse, 2 = pay (0 in Gold), -1 = none | d2_DialogButtonAction. |
| `building_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, action +0x10) finds the guild building. |
| `roll` | input | int | 50 | 0..99 | gm_RandomMod(100) for the NPC decision. |
| `kidnap_action` | input | bool | 1 |  | An action of type 0x3d with the same +0xac exists, the kidnapping this ransom belongs to. |
| `paid` | output | bool | 0 |  | The ransom was transferred. |
| `freed` | output | bool | 0 |  | he_FreeAction was called. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandleLoesegeld` | C source | RELOC | GOLDTL `0x00569a90` | [`gm_HandleLoesegeld.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleLoesegeld.c) |

## Notes

- For an NPC victim in state 0 or 2 the call returns without change until the due time (line 54).
- The C names the +0xac entity hostage and the +0xb0 entity ransom_payer. cm_RequestTransferCurrencyNoKill takes the destination first, so the +0xac entity pays and the +0xb0 entity receives.
- Gold (0x00561760, SIZE_MISMATCH) was compared with the GoldTL listing after masking absolute addresses: the only difference inside the function is the pay test, test eax, eax at 0x00561855 (button value 0, LOESEGELD_PAY_ACTION) where GoldTL compares with 2 at 0x00569b85. The recorded size of 1376 bytes runs past the function's ret into the code that follows at 0x00561c40.
- A state outside -2..3 returns without freeing (line 251).

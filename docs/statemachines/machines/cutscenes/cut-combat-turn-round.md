# Turn round of a cutscene

Generated from [`data/cutscenes/cut-combat-turn-round.json`](../../data/cutscenes/cut-combat-turn-round.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Cutscene queue scheduler](cut-cutscene-scheduler.md) / [Playing one cutscene](cut-execute-cutscene.md)

Asks every participant of a cutscene for a decision, once each. It serves trials, duels, auctions, office sessions and combat. Human players get the dialog of the event type, computer characters get its AI function. In network games the answers are exchanged and everybody waits until all are in.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-combat-turn-round)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 3 (Component) | 12 | 22 | `cut_DuelTurnPhase` |

Reviewed: a second reader compared every transition with the code.

![Turn round of a cutscene](../../svg/cutscenes/cut-combat-turn-round.svg)

```mermaid
stateDiagram-v2
    state "Between rounds" as s0
    state "Waiting for all machines" as s1
    state "Choosing the procedure" as s2
    state "Next participant" as s3
    state "Player decides" as s4
    state "Computer decides" as s5
    state "Host plays the AI" as s6
    state "Own decision" as s7
    state "Waiting for the predecessor" as s8
    state "Own turn" as s9
    state "Waiting for the others" as s10
    state "Round complete" as s11
    [*] --> s0
    s0 --> s2: start [single || skip]
    s0 --> s1: start
    s1 --> s2: synced
    s2 --> s3: [single]
    s2 --> s6: [simultaneous]
    s2 --> s8
    s3 --> s11: [i ≥ count]
    s3 --> s3: [exists == 0]
    s3 --> s4: [human]
    s3 --> s5
    s4 --> s3: decided
    s5 --> s3: decided
    s6 --> s7: decided [local_takes_part]
    s6 --> s10: decided
    s7 --> s10: decided
    s8 --> s9: frame [local_takes_part && prev_done]
    s8 --> s8: frame [is_host]
    s8 --> s8: frame
    s9 --> s10: decided
    s8 --> s11: all-done
    s10 --> s11: all-done
    s10 --> s10: frame
    s11 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between rounds |  | initial | The story is being told and no decision is needed. |  |
| Waiting for all machines |  | normal | The players see a waiting message until everybody has reached the same point. |  |
| Choosing the procedure |  | choice | The kind of game and event decides who may answer when. |  |
| Next participant |  | choice | Single player: the next person on the list is called. |  |
| Player decides |  | normal | The player sees the dialog of the event and the turn clock runs. |  |
| Computer decides |  | normal | The AI of the event type chooses for a computer character. |  |
| Host plays the AI |  | normal | Everybody decides at once. The host first answers for all computer characters. |  |
| Own decision |  | normal | The local player decides at the same time as the others. |  |
| Waiting for the predecessor |  | normal | Players answer one after another and see the names of those still missing. |  |
| Own turn |  | normal | It is the turn of the local player. |  |
| Waiting for the others |  | normal | The own answer is sent and the remaining answers are awaited. |  |
| Round complete |  | final | Everybody has decided. Entry: `turn_counter++`. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between rounds | start | `single \|\| skip` | Choosing the procedure | All answer slots are cleared and the round begins at once. | `i = 0` | `cut_ResetEventSlots` | `0x004e51eb` |
| 1 | Between rounds | start |  | Waiting for all machines | All answer slots are cleared. In a network game the host names the event type and all machines line up. | `i = 0` | `cut_ResetEventSlots` `cm_RequestSysMessage` `cm_WaitNetworkSyncBanner` | `0x004e5267` |
| 2 | Waiting for all machines | synced |  | Choosing the procedure | Everybody is at the same point of the story. |  |  | `0x004e5274` |
| 3 | Choosing the procedure | automatic | `single` | Next participant | In a single player game the list is simply worked through. |  |  | `0x004e5283` |
| 4 | Choosing the procedure | automatic | `simultaneous` | Host plays the AI | Fights and auctions do not wait for turns. |  |  | `0x004e5397` |
| 5 | Choosing the procedure | automatic |  | Waiting for the predecessor | Trials, duels and council votes go around the table. |  |  | `0x004e5628` |
| 6 | Next participant | automatic | `i >= count` | Round complete | Everybody on the list has been asked. |  |  | `0x004e5353` |
| 7 | Next participant | automatic | `exists == 0` | Next participant | This person is gone. The place is struck off the list. | `i++` | `gm_LookupEntityRecordById` | `0x004e52bd` |
| 8 | Next participant | automatic | `human` | Player decides | The player is asked and gets a full turn of time. |  |  | `0x004e52fb` |
| 9 | Next participant | automatic |  | Computer decides | A computer character is asked. |  |  | `0x004e531e` |
| 10 | Player decides | decided |  | Next participant | The answer of the player appears in the text window. | `i++` | `d2_SetForm` `io_AppendText` | `0x004e5332` |
| 11 | Computer decides | decided |  | Next participant | The answer of the computer character appears in the text window. | `i++` | `d2_SetForm` `io_AppendText` | `0x004e5332` |
| 12 | Host plays the AI | decided | `local_takes_part` | Own decision | The host has sent the answers of the computer characters. Other machines skip this part. |  | `gm_LookupEntityRecordById` `cm_StageRawPacketPayload` `cm_RequestSendCutInfo` `cm_GetCommandStatus` `cm_StepCommandQueue` `d2_AppendPendingPlayerNames` `main_RunFrameLoop` | `0x004e54e8` |
| 13 | Host plays the AI | decided |  | Waiting for the others | The local player only watches this event. |  |  | `0x004e5527` |
| 14 | Own decision | decided |  | Waiting for the others | The own answer goes out to all machines. |  | `cm_StageRawPacketPayload` `cm_RequestSendCutInfo` `cm_GetCommandStatus` `cm_StepCommandQueue` | `0x004e55bd` |
| 15 | Waiting for the predecessor | frame | `local_takes_part && prev_done` | Own turn | The person before has finished, so the local player is next. |  |  | `0x004e5754` |
| 16 | Waiting for the predecessor | frame | `is_host` | Waiting for the predecessor | The host answers for the next computer character whose predecessor is done. |  | `cut_FindPrevActiveSlot` `cm_RequestSendCutInfo` | `0x004e58c3` |
| 17 | Waiting for the predecessor | frame |  | Waiting for the predecessor | Others are still thinking. |  | `d2_AppendPendingPlayerNames` | `0x004e5685` |
| 18 | Own turn | decided |  | Waiting for the others | The own answer goes out to all machines. |  | `gm_LookupEntityRecordById` `d2_AppendPendingPlayerNames` `cm_StageRawPacketPayload` `cm_RequestSendCutInfo` `cm_GetCommandStatus` `cm_StepCommandQueue` `main_RunFrameLoop` | `0x004e578d` |
| 19 | Waiting for the predecessor | all-done |  | Round complete | All answers arrived while the local player was watching. |  | `cut_AreAllPlayersDone` | `0x004e5933` |
| 20 | Waiting for the others | all-done |  | Round complete | The last answer has arrived and the story goes on. |  | `cut_AreAllPlayersDone` `cut_SetRandSeed` | `0x004e55ee` |
| 21 | Waiting for the others | frame |  | Waiting for the others | Answers are still missing: the player sees the waiting banner and the names of those who have not decided yet. |  | `cut_AreAllPlayersDone` `d2_AppendPendingPlayerNames` `d2_ShowStatusBanner` `main_RunFrameLoop` | `0x004e55f4` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | Start a round | The running cutscene needs a decision from everybody. |
| `synced` | All machines arrived | Every network player has reached this point of the story. |
| `decided` | Decision made | The participant has answered, or his time ran out. |
| `all-done` | All answers received | The answers of all participants have arrived over the network. |
| `frame` | Next frame | One frame passes while waiting for other players. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `single` | input | bool | 1 |  | Single player game. All decisions are made on this machine. |
| `simultaneous` | input | bool | 0 |  | Network games: the event type lets all players decide at the same time. True for combat (type 3) and auctions (type 10); other types go one after another. |
| `count` | input | int | 3 | 0..16 | Number of places on the participant list. |
| `exists` | input | bool | 1 |  | The participant whose turn it is still exists. |
| `human` | input | bool | 1 |  | The participant whose turn it is, is a human player. |
| `is_host` | input | bool | 1 |  | This machine hosts the event and plays the computer characters. |
| `local_takes_part` | input | bool | 1 |  | The local player is on the participant list. |
| `prev_done` | input | bool | 1 |  | The participant before the local player has decided, or the local player is first. |
| `skip` | input | bool | 0 |  | Cutscene is only computed, so nobody waits for the others at the start. |
| `i` | internal | int | 0 | 0..16 | Number of the participant whose turn it is. |
| `turn_counter` | output | int | 0 | 0..100 | cut_DuelTurnCounter, the number of finished turn rounds. Handlers use it to tell the first round from later ones. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_RunTurnRound` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004e51d0` | [`cut_RunTurnRound.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunTurnRound.c) |
| `cut_AreAllPlayersDone` | C source | RELOC | GOLDTL `0x004e4fc0` | [`cut_AreAllPlayersDone.c`](../../../../src/Develop/DieGildeAddOn/game/cut_AreAllPlayersDone.c) |
| `cut_FindPrevActiveSlot` | C source | EXACT | GOLDTL `0x004e51a0` | [`cut_FindPrevActiveSlot.c`](../../../../src/Develop/DieGildeAddOn/game/cut_FindPrevActiveSlot.c) |
| `cut_ResetEventSlots` | C source | RELOC | GOLDTL `0x004e4f10` | [`cut_ResetEventSlots.c`](../../../../src/Develop/DieGildeAddOn/game/cut_ResetEventSlots.c) |

## Sub-machines

- [Turn clock of a cutscene](cut-turn-clock.md): Counts the time a player may take for a decision during a cutscene. A timer calls it every tick while a cutscene is shown.

## Notes

- After his own turn in the one-by-one mode the host keeps answering for computer characters; the model folds this into the wait-all state.
- The random seed is saved at the start and restored at the end (0x004e595e), so thinking time does not change the story.
- A network game whose event type table byte (he_EventCallbacks +0xc) is neither 0 nor 1, or a game with neither mode flag 8 nor 4 in gm_ClientModeFlags, asks nobody and goes straight to the counter increment (0x004e5362, 0x004e562a). cut_InitCutsceneRegistry registers only 0 and 1 (1 for types 3 and 10), so the first case does not occur; the model has no transition for either.
- Types without an AI handler (combat type 3 among them) skip the AI call; the computer participant's slot is still marked done and, in network games, sent.

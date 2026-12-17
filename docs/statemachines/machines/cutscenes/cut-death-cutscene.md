# Death of a family head (Tod)

Generated from [`data/cutscenes/cut-death-cutscene.json`](../../data/cutscenes/cut-death-cutscene.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md)

Plays the death scene and decides how the family goes on. A character with a still unused second chance can be brought back to life. Otherwise an heir takes over, or the game ends for this player.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-death-cutscene)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 12 | 20 |  |

Reviewed: a second reader compared every transition with the code.

![Death of a family head (Tod)](../../svg/cutscenes/cut-death-cutscene.svg)

```mermaid
stateDiagram-v2
    state "Before the scene" as s0
    state "Deathbed" as s1
    state "Last words" as s2
    state "Fog rises" as s3
    state "Silence in the fog" as s4
    state "Bell tolls" as s5
    state "Second chance?" as s6
    state "Answer" as s7
    state "Family tree" as s8
    state "Scene ends" as s9
    state "Game over" as s10
    state "Over" as s11
    [*] --> s0
    s0 --> s1: start
    s1 --> s2: step
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s5: step
    s1 --> s5: right-click
    s2 --> s5: right-click
    s3 --> s4: right-click
    s4 --> s5: right-click
    s5 --> s6: [heir && second_chance]
    s5 --> s8: [heir]
    s5 --> s9: [second_chance]
    s5 --> s10: [single]
    s5 --> s9
    s6 --> s7: step
    s7 --> s9: [accepts]
    s7 --> s8
    s8 --> s9: heir-chosen
    s10 --> s11: step
    s9 --> s11: step
    s11 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Before the scene |  | initial | The person has died, but nobody has seen the scene. |  |
| Deathbed |  | normal | Three seconds of silence. The light matches the time of day. |  |
| Last words |  | normal | A speaker talks for eleven seconds. |  |
| Fog rises |  | normal | Fog covers the picture within 825 ticks. |  |
| Silence in the fog |  | normal | The fog stays for eleven and a half seconds. |  |
| Bell tolls |  | choice | The bell rings and the future of the family is decided. |  |
| Second chance? |  | normal | The player is asked whether the dead person shall return. |  |
| Answer |  | choice | The answer decides between return and succession. |  |
| Family tree |  | normal | The player chooses the heir who leads the family from now on. |  |
| Scene ends |  | normal | Picture and sound are cleaned up. |  |
| Game over |  | normal | A message tells the player that the family has died out. main_ExitGameLoopFlag (0x774954) is set and main_ExitToFrameHandler is called; when it returns the scene is still cleaned up like every other ending, and the game loop then leaves for the main menu. |  |
| Over |  | final | The town returns. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Before the scene | start |  | Deathbed | The scene opens with music and a blue sky. |  | `cut_StartSceneCutscene` `d3_InitSkyLayer` | `0x004e2c19` |
| 1 | Deathbed | step |  | Last words | The speaker begins. |  | `d3snd_QueueSoundIfAllowed` | `0x004e2c72` |
| 2 | Last words | step |  | Fog rises | The last words are spoken. |  |  | `0x004e2cef` |
| 3 | Fog rises | step |  | Silence in the fog | The picture has vanished in the fog. |  | `d3_InterpolateSceneFog` | `0x004e2db4` |
| 4 | Silence in the fog | step |  | Bell tolls | The silence ends. |  | `sb_PlayVoice` | `0x004e2dda` |
| 5 | Deathbed | right-click |  | Bell tolls | The player skips the scene. |  | `sb_PlayVoice` | `0x004e2c62` |
| 6 | Last words | right-click |  | Bell tolls | The player skips the scene. |  | `sb_PlayVoice` | `0x004e2cf1` |
| 7 | Fog rises | right-click |  | Silence in the fog | The player cuts the rising fog short. |  | `d3_InterpolateSceneFog` | `0x004e2d13` |
| 8 | Silence in the fog | right-click |  | Bell tolls | The player cuts the silence short. |  | `sb_PlayVoice` | `0x004e2dc2` |
| 9 | Bell tolls | automatic | `heir && second_chance` | Second chance? | There is an heir, but the dead person could also return. |  | `gm_CountChildren` `d2_ShowMessageBox` | `0x004e2e2a` |
| 10 | Bell tolls | automatic | `heir` | Family tree | There is an heir and no way back. |  | `gm_CountChildren` `d2_RunStammbaumDialog` | `0x004e2e5e` |
| 11 | Bell tolls | automatic | `second_chance` | Scene ends | Without an heir the second chance is used without asking. | `alive = 1`<br>`second_chance = 0` | `d2_ShowMessageBox` `cm_RequestChangeAttribute` `cm_RequestChangeBits` | `0x004e2f02` |
| 12 | Bell tolls | automatic | `single` | Game over | Nobody is left to carry on the name. | `game_over = 1` | `d2_ShowMessageBox` `main_ExitToFrameHandler` | `0x004e2fb0` |
| 13 | Bell tolls | automatic |  | Scene ends | In a network game the property of the dead family goes to the city and the player starts over with the same character, restored to full health, while the session goes on. | `game_over = 1` | `gm_LiquidateEntityAssets` `d2_ShowMessageBox` | `0x004e2fc5` |
| 14 | Second chance? | step |  | Answer | The player has answered. |  |  | `0x004e2e32` |
| 15 | Answer | automatic | `accepts` | Scene ends | The dead person returns with full health. This works only once. | `alive = 1`<br>`second_chance = 0` | `cm_RequestChangeAttribute` `cm_RequestChangeBits` | `0x004e2ea5` |
| 16 | Answer | automatic |  | Family tree | The player lets the dead rest. |  | `d2_RunStammbaumDialog` | `0x004e2e34` |
| 17 | Family tree | heir-chosen |  | Scene ends | The heir takes over. |  |  | `0x004e2e66` |
| 18 | Game over | step |  | Over | After the exit request the scene is put away the same way as in the other endings. |  | `cut_FadeToBlack` `cut_CleanupCutscene` `msx_RestoreMusicIfAllowed` | `0x004e2fb8` |
| 19 | Scene ends | step |  | Over | The scene is put away and the music returns. |  | `cut_FadeToBlack` `cut_CleanupCutscene` `msx_RestoreMusicIfAllowed` | `0x004e2fdc` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | Scene starts | The planned death scene begins. |
| `step` | Continue | The current part of the scene has run its time. |
| `right-click` | Right click | The player wants to skip the rest of the scene. |
| `heir-chosen` | Heir chosen | The player has picked the next family head in the family tree. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `heir` | input | bool | 1 |  | The dead person has at least one child on record. |
| `second_chance` | input | bool | 0 |  | Bit value 1 of the entity flags (+0x1cc) is set and bit value 2 is not: the dynasty paid the Pakt mit dem Tod demand and has not used it yet. |
| `accepts` | input | bool | 1 |  | The player answers yes when asked whether to use the second chance. He is only asked when there is an heir. |
| `single` | input | bool | 1 |  | Single player game. |
| `alive` | output | bool | 0 |  | The person lives again with full health. |
| `game_over` | output | bool | 0 |  | The game of this player is over. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_PlayDeathCutscene` | native disassembly | NEAR_MATCHING | GOLDTL `0x004e2b70` | [`cut_PlayDeathCutscene.c`](../../../../src/Develop/DieGildeAddOn/game/cut_PlayDeathCutscene.c) |

## Notes

- Calls and branches of the native code agree with the C body. The constants were also compared and agree: time thresholds 8 to 0x14 (0x004e2b9d), loop flags 0x702c6, waits 0xbb8, 0x2af8 and 0x2cec, the six _TOD_HS sound slots and delays, the fog ramp of 0x339 ticks with factor 1/825 (0x664f28), text ids 0x40fb, 0x40fc, 0x40f5, 0x1ab3 and 0x1ab4, the field offsets 0x1c, 0x24 and 0x1cc, health 100 (0x004e2ea1, 0x004e2f4c) and the Stammbaum dialog argument 0xa.
- The second chance is the Pakt mit dem Tod (pact with death): he_AcceptDeathPactPayment (he_AcceptDeathPactPayment.c:39, RELOC in GOLDTL 0x00579390) sets bit value 1 of the entity flags at +0x1cc when a character pays the demand of the graveyard character, through the prompt of a human player (he_HandleDeathPactPrompt) or the coin flip of an AI character (he_RunDeathPact.c:153). This cutscene sets bit value 2 when the pact is used, so it works once.
- In a network game the player does not leave the session. After gm_LiquidateEntityAssets (GOLDTL 0x00509fc0, SIZE_MISMATCH; its native calls were listed and contain only command requests, no network or lobby call) the cutscene ends normally at 0x004e2fdc and the game goes on. With reset flag 1 that function hands buildings and treasury to the city, gives the character a fixed sum (0x5dc units through gm_ConvertUnitsToAmount) and resets his health to 100 and his other attributes, so the player continues with the same character. Only the single player branch sets main_ExitGameLoopFlag and leaves through main_ExitToFrameHandler(main_RunGameLoop).

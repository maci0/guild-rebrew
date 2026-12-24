# Ambient voice slot choice

Generated from [`data/engine3d/d3snd-ambient-voice-slot.json`](../../data/engine3d/d3snd-ambient-voice-slot.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Sounds in the 3D world](map-engine3d-sound.md) / [Ambient water sound sources](d3snd-ambient-water-sources.md)

d3snd_AcquireAmbientVoice hands one of the two ambient voice slots (A and B) to a water sample. The caller passes a hint that says which slot was used by the previous source of the same update, so two sources never share a slot. A slot is taken when it is idle (a new voice is prepared for the sample) or when it already plays the wanted sample.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3snd-ambient-voice-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 8 | 18 | `*cacheSlot` |

Reviewed: a second reader compared every transition with the code.

![Ambient voice slot choice](../../svg/engine3d/d3snd-ambient-voice-slot.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No request yet" as s0
    state "Hint" as s1
    state "Try slot A" as s2
    state "Try slot A only" as s3
    state "Try slot B" as s4
    state "Slot A" as s5
    state "Slot B" as s6
    state "No slot" as s7
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: new-update
    any_state --> s1: acquire
    s1 --> s3: [hint == 1]
    s1 --> s2: [hint == -1]
    s1 --> s4: [hint == 0]
    s1 --> s7
    s3 --> s5: [!a_busy && prep_ok]
    s3 --> s7: [!a_busy]
    s3 --> s5: [a_same]
    s3 --> s7
    s2 --> s5: [!a_busy && prep_ok]
    s2 --> s7: [!a_busy]
    s2 --> s5: [a_same]
    s2 --> s4
    s4 --> s6: [!b_busy && prep_ok]
    s4 --> s7: [!b_busy]
    s4 --> s6: [b_same]
    s4 --> s7
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No request yet |  | initial | A new update began. No slot has been handed out in it. |  |
| Hint |  | choice | The hint decides which slots may be tried. |  |
| Try slot A |  | choice | Slot A is examined: free, or already on this sample. |  |
| Try slot A only |  | choice | Slot B was given to the previous source, so only A is left. |  |
| Try slot B |  | choice | Slot B is examined: free, or already on this sample. |  |
| Slot A |  | normal | The water sample uses voice slot A. |  |
| Slot B |  | normal | The water sample uses voice slot B. |  |
| No slot |  | normal | Both usable slots are busy with other samples or the voice could not be prepared. This source stays silent in this update. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | new-update |  | No request yet | The caller starts over with both slots available. | `hint = -1`<br>`sel = 0` |  | `d3snd_UpdateAmbientSources.c:439` |
| 1 | any state | acquire |  | Hint | A water source asks for a voice. |  |  | `d3snd_UpdateAmbientSources.c:136` |
| 2 | Hint | automatic | `hint == 1` | Try slot A only | B is in use by the other source. |  |  | `d3snd_UpdateAmbientSources.c:137` |
| 3 | Hint | automatic | `hint == -1` | Try slot A | First source of the update: A is preferred. |  |  | `d3snd_UpdateAmbientSources.c:159` |
| 4 | Hint | automatic | `hint == 0` | Try slot B | A is in use by the other source. |  |  | `d3snd_UpdateAmbientSources.c:203` |
| 5 | Hint | automatic |  | No slot | Any other hint value returns nothing. | `sel = 0` |  | `d3snd_UpdateAmbientSources.c:226` |
| 6 | Try slot A only | automatic | `!a_busy && prep_ok` | Slot A | A is idle: its old voice is unflagged and a fresh voice for the sample is prepared and reserved. | `sel = 1`<br>`hint = 0` | `sb_PrepareVoice` `d3snd_SetVoiceFlag0x10` `strncpy` | `d3snd_UpdateAmbientSources.c:138` |
| 7 | Try slot A only | automatic | `!a_busy` | No slot | A was idle but the sample could not be prepared. The old voice was already unflagged and the slot's voice pointer now holds the failed result. | `sel = 0`<br>`hint = 0` | `sb_PrepareVoice` `d3snd_SetVoiceFlag0x10` | `d3snd_UpdateAmbientSources.c:151` |
| 8 | Try slot A only | automatic | `a_same` | Slot A | A already plays this water sample, so it is simply reused. | `sel = 1` |  | `d3snd_UpdateAmbientSources.c:155` |
| 9 | Try slot A only | automatic |  | No slot | A is busy with a different sample. | `sel = 0` |  | `d3snd_UpdateAmbientSources.c:158` |
| 10 | Try slot A | automatic | `!a_busy && prep_ok` | Slot A | A is idle: a fresh voice for the sample is prepared in A. | `sel = 1`<br>`hint = 0` | `sb_PrepareVoice` `d3snd_SetVoiceFlag0x10` `strncpy` | `d3snd_UpdateAmbientSources.c:160` |
| 11 | Try slot A | automatic | `!a_busy` | No slot | A was idle but the sample could not be prepared. B is not tried. The old voice was already unflagged and the slot's voice pointer now holds the failed result. | `sel = 0` | `sb_PrepareVoice` `d3snd_SetVoiceFlag0x10` | `d3snd_UpdateAmbientSources.c:173` |
| 12 | Try slot A | automatic | `a_same` | Slot A | A already plays this water sample and is reused. | `sel = 1`<br>`hint = 0` |  | `d3snd_UpdateAmbientSources.c:177` |
| 13 | Try slot A | automatic |  | Try slot B | A is busy with another sample, so B is examined. |  |  | `d3snd_UpdateAmbientSources.c:182` |
| 14 | Try slot B | automatic | `!b_busy && prep_ok` | Slot B | B is idle: a fresh voice for the sample is prepared in B. | `sel = 2`<br>`hint = 1` | `sb_PrepareVoice` `d3snd_SetVoiceFlag0x10` `strncpy` | `d3snd_UpdateAmbientSources.c:204` |
| 15 | Try slot B | automatic | `!b_busy` | No slot | B was idle but the sample could not be prepared. The old voice was already unflagged and the slot's voice pointer now holds the failed result. | `sel = 0` | `sb_PrepareVoice` `d3snd_SetVoiceFlag0x10` | `d3snd_UpdateAmbientSources.c:217` |
| 16 | Try slot B | automatic | `b_same` | Slot B | B already plays this water sample and is reused. | `sel = 2`<br>`hint = 1` |  | `d3snd_UpdateAmbientSources.c:220` |
| 17 | Try slot B | automatic |  | No slot | B is busy with a different sample. | `sel = 0` |  | `d3snd_UpdateAmbientSources.c:224` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `acquire` | d3snd_AcquireAmbientVoice(sample, &hint) | One request for a voice slot. |
| `new-update` | caller starts a new update | The caller resets its hint to -1 before the first request of an update. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hint` | internal | int | -1 | 0 = A is taken: try B only, 1 = B is taken: try A only, -1 = first source: try A, then B | Caller's slot cursor, updated in place. |
| `a_busy` | input | bool | 0 |  | Slot A reports a playing voice (d3snd_GetObjectVoiceStatus). |
| `b_busy` | input | bool | 0 |  | Slot B reports a playing voice. |
| `a_same` | input | bool | 0 |  | Slot A already holds the wanted sample name. |
| `b_same` | input | bool | 0 |  | Slot B already holds the wanted sample name. |
| `prep_ok` | input | bool | 1 |  | sb_PrepareVoice returned a voice with sample data. |
| `sel` | output | int | 0 | 0 = none (0), 1 = slot A, 2 = slot B | Returned slot. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3snd_AcquireAmbientVoice` | C source | RELOC | GOLDTL `0x00419640` | [`d3snd_UpdateAmbientSources.c`](../../../../src/Develop/Units/d3/d3snd_UpdateAmbientSources.c) |

## Notes

- Slot records: GoldTL 0x6b5d20 (A) and 0x6b5d74 (B), Gold 0x631148 and 0x63119c, GOLDDETL 0x65f040 and 0x65f094. The first 0x32 bytes hold the sample name, the voice pointer sits at +0x34.
- The B branch reached from hint -1 is a separate copy in the C text (lines 79 to 98) with the same behaviour as the hint 0 branch.

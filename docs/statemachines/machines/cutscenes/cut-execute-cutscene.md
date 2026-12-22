# Playing one cutscene

Generated from [`data/cutscenes/cut-execute-cutscene.json`](../../data/cutscenes/cut-execute-cutscene.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Cutscene queue scheduler](cut-cutscene-scheduler.md)

Frame around every cutscene. It decides whether the local player sees the scene or only its result is computed, freezes the world, opens the text window, calls the handler of the event type, and puts the world back afterwards.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-execute-cutscene)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 9 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Playing one cutscene](../../svg/cutscenes/cut-execute-cutscene.svg)

```mermaid
stateDiagram-v2
    state "Waiting" as s0
    state "Watch or compute" as s1
    state "Fading to black" as s2
    state "Preparing the stage" as s3
    state "Opening the text window" as s4
    state "Scene running" as s5
    state "Returning to the town" as s6
    state "Releasing the participants" as s7
    state "Finished" as s8
    [*] --> s0
    s0 --> s1: start
    s1 --> s4: [must_run && human_here == 0]
    s1 --> s2
    s2 --> s3: faded
    s3 --> s4
    s4 --> s5
    s5 --> s6: handler-done
    s6 --> s7: [skip]
    s6 --> s7
    s7 --> s8
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting |  | initial | The event is due but nothing has been prepared. |  |
| Watch or compute |  | choice | The game finds out whether a local human player is involved. |  |
| Fading to black |  | normal | The town view disappears. |  |
| Preparing the stage |  | normal | View settings are saved, the clock of the turn timer starts, and for widescreen events the panels are hidden. |  |
| Opening the text window |  | choice | The text window for the scene is loaded. Trials have a form of their own. The random numbers start from the seed of the event, so all machines see the same story. |  |
| Scene running |  | normal | The handler of the event type runs the trial, the duel, the execution and so on. |  |
| Returning to the town |  | choice | Actors are removed, time runs again, the old camera and panels return and the screen fades in. |  |
| Releasing the participants |  | choice | The participants are free for other events again. |  |
| Finished |  | final | The event is over. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting | start |  | Watch or compute | The entry is marked as running and the turn counter starts at zero. |  | `d3_ResetActionTimers` | `0x004e5a84` |
| 1 | Watch or compute | automatic | `must_run && human_here == 0` | Opening the text window | No local player is involved, but the result matters. The scene is only computed: its text window is loaded but hidden. cut_ResetEventSlots runs here only when no other cutscene is running (0x772f40 is 0, 0x004e5e0b). | `skip = 1` | `cut_ResetEventSlots` | `0x004e5e01` |
| 2 | Watch or compute | automatic |  | Fading to black | The scene will be shown. |  | `d2_StartScreenFade` | `0x004e5c1f` |
| 3 | Fading to black | faded |  | Preparing the stage | The screen is dark, so the stage can be changed unseen. | `world_paused = single` | `cut_PauseWorldAndCharacters` `tb_OpenFunction` | `0x004e5c7e` |
| 4 | Preparing the stage | automatic |  | Opening the text window | The stage is ready. In widescreen events the view is narrowed first. |  | `d3_SetViewport` `d2_UpdateHudVisibility` | `0x004e5d2b` |
| 5 | Opening the text window | automatic |  | Scene running | The handler of the event type takes over. |  | `d2_LoadForm` `cut_SetRandSeed` | `0x004e5eb2` |
| 6 | Scene running | handler-done |  | Returning to the town | The story is told and its text window closes. |  | `d2_DestroyForm` | `0x004e5ebd` |
| 7 | Returning to the town | automatic | `skip` | Releasing the participants | Nothing was shown, so there is nothing to restore. |  |  | `0x004e5ed5` |
| 8 | Returning to the town | automatic |  | Releasing the participants | The town comes back as it was before the scene. | `world_paused = 0` | `cut_DestroyAllActiveCharacters` `gm_ResumeGame` `tb_CloseFunction` `d2_StartScreenFade` | `0x004e5edb` |
| 9 | Releasing the participants | automatic |  | Finished | The host clears the cutscene id of every participant, so they can be invited again. |  | `cut_ResetEventSlots` `cm_SendSetAttribute` | `0x004e60ef` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | Start the cutscene | The scheduler or the round change starts this event. |
| `faded` | Screen is black | The fade to black has finished. |
| `handler-done` | Handler returned | The scene of this event type has played to its end. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `type` | input | int | 2 | 0 = test scene (Toby), 1 = office session (Aemtersitzung), 2 = court trial (Prozess), 3 = combat (Kampf), 4 = duel (Duell), 5 = execution (Hinrichtung), 6 = wedding (Hochzeit), 7 = birth (Geburt), 8 = death (Tod), 9 = bankruptcy (Pleite), 10 = auction (Auktion), 11 = salon event | Event type, byte +8 of the entry. It selects the handler. |
| `single` | input | bool | 1 |  | Single player game (bit 8 of gm_ClientModeFlags). Otherwise this is a network game. |
| `human_here` | input | bool | 1 |  | Single player: a participant with person state 6 (state 7 does not count here) is on the list. Network (gm_ClientModeFlags mask 4): the local player is a participant (cut_IsParticipant). |
| `must_run` | input | bool | 0 |  | Flag 2 of the entry: the event has to be worked out even when nobody here watches. |
| `widescreen` | input | bool | 1 |  | Flag 32 of the entry: the scene is shown with black bars and without the normal panels. |
| `skip` | internal | bool | 0 |  | cut_SkipMode. The handler runs without pictures, sounds or waiting times and only produces the result. |
| `world_paused` | output | bool | 0 |  | The town stands still while the scene plays. Network games keep running. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_ExecuteCutscene` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004e5a00` | [`cut_ExecuteCutscene.c`](../../../../src/Develop/DieGildeAddOn/game/cut_ExecuteCutscene.c) |

## Sub-machines

- [Birth event and cutscene (Geburt)](cut-birth-cutscene.md): gm_NotifyGeburt checks a birth event: without a living spouse the child is killed again, otherwise players of kind 6 or 7 get message 0x11c1. cut_PlayBirthCutscene sets the child's kind byte to 8, plays the Geburt scene with a parent and child dependent birth sound and two to five cries, then shows a naming form until the player confirms a non-empty name, and writes the name into the child record. cut_CheckDeathCutscene reports whether the entity of a death event has no health left.
- [Cutscene random seed](cut-random-seed.md): Cutscenes draw their random numbers from a private linear congruential generator, cut_RandomSeed, so that every machine in a network game computes the same fight, duel or trial. cut_ExecuteCutscene seeds it from the cutscene record, each draw advances it once, and the turn round and the fight save and restore it around player decisions.
- [Ending waiting gfx scripts](cut-evt-script-exit.md): When a cutscene is cleaned up, all gfx scripts (scripted camera moves and actor animations) that are still waiting are told to finish. The view shows one of the 128 script slots.
- [Turn round of a cutscene](cut-combat-turn-round.md): Asks every participant of a cutscene for a decision, once each. It serves trials, duels, auctions, office sessions and combat. Human players get the dialog of the event type, computer characters get its AI function. In network games the answers are exchanged and everybody waits until all are in.
- [Wedding cutscene (KIRCHE_HOCHZEIT)](cut-hochzeit-cutscene.md): cut_PlayHochzeitCutscene plays the church wedding of two entities: it loads the HOCHZEIT_NEU sample bank, the KIRCHE_HOCHZEIT scene, the wedding music and a subtitle form, then runs the scripts hochzeit-create, intro and reden1 to reden4 with five spoken parts, each shown as a subtitle. Every wait ends the cutscene early on a right mouse click; the normal end and the abort both go through cut_ReleaseSceneContexts, which plays hochzeit-exit.esc and cleans up.

## Notes

- The shipped code at 0x004e5b86 (cut_ExecuteCutscene.c:299) tests (flags == 0) & 2, which is never true, so the early return for events without a human player cannot happen. Such an event without flag 2 is therefore shown.
- The handler table is filled in src/Develop/DieGildeAddOn/game/he_consolidated.c:61 to 107.
- cut_SkipMode and the turn counter are reset at 0x004e5a84 to 0x004e5abc, before the decision.

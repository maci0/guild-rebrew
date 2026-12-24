# Accident and illness sweep, kinds 0x66 and 0x70

Generated from [`data/actions/action-sim-unfall-krankheiten.json`](../../data/actions/action-sim-unfall-krankheiten.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Two standing actions, kind 0x66 HE_SIM_UNFALL (accidents) and kind 0x70 HE_SIM_KRANKHEITEN (illnesses), walk the 768 person slots with the same cursor. Every 30 game minutes between 10:00 and 17:30 one run rolls an accident or an illness for the next 12 slots, stepping the slot index by a random stride. After 768 visits the sweep restarts the next day at 10:00 with a new start slot and stride.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-sim-unfall-krankheiten)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 6 | `((HE_ACTION_RECORD*) s)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Accident and illness sweep, kinds 0x66 and 0x70](../../svg/actions/action-sim-unfall-krankheiten.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Sweeping" as s1
    state "-2 Cancelled" as s2
    state "Record freed" as s3
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create
    any_state --> s2: cancel
    s2 --> s3: tick
    s1 --> s1: tick [visited + 12 ≥ 768]
    s1 --> s1: tick [due_minute + 30 ≥ 1080]
    s1 --> s1: tick
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The standing action was created at the start of a player's turn and its slot is filled, but the create handler has not run yet. |  |
| 0 Sweeping | `0` | normal | The sweep is active. Each due run checks the next 12 person slots for an accident or an illness. |  |
| -2 Cancelled | `-2` | normal | The framework has cancelled the action. The next run frees it. |  |
| Record freed |  | final | The action record is released. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create |  | 0 Sweeping | The first run is due at 10:00 of the current day with no sweep set up yet. | `due_minute = 600`<br>`stride = 0`<br>`visited = 0` |  | `he_StartSimUnfall:3` |
| 1 | any state | cancel |  | -2 Cancelled | The framework cancels the action; both run handlers test for -2 first. |  |  | `RunSimUnfall:13` |
| 2 | -2 Cancelled | tick |  | Record freed | A cancelled sweep is freed without rolling anything. |  | `he_FreeAction` | `RunSimUnfall:14` |
| 3 | 0 Sweeping | tick | `visited + 12 >= 768` | 0 Sweeping | The last 12 slots of the sweep are rolled. The cursor is cleared and the next sweep starts the next day at 10:00 with a new stride and start slot. | `runs++`<br>`visited = 0`<br>`stride = 0`<br>`due_minute = 600`<br>`days++` | `gm_RandomMod` `gm_RandomFloat01` `gm_GetBuildingTechEffect` `he_IsEntityEligibleForAccident` `gm_ApplyEntityHealthDelta` `he_HandleAccidentOutcome` | `RunSimUnfall:73` |
| 4 | 0 Sweeping | tick | `due_minute + 30 >= 1080` | 0 Sweeping | The 17:30 run rolls 12 slots. Adding 30 minutes reaches 18:00, so the next run is moved to 10:00 of the next day. | `runs++`<br>`visited += 12`<br>`due_minute = 600`<br>`days++` | `gm_RandomMod` `gm_RandomFloat01` `gm_GetBuildingTechEffect` `he_IsEntityEligibleForAccident` `gm_ApplyEntityHealthDelta` `he_HandleAccidentOutcome` `gm_AddTime` | `RunSimUnfall:83` |
| 5 | 0 Sweeping | tick |  | 0 Sweeping | Twelve slots are rolled, a new stride being chosen first when none is set, and the next run is due 30 minutes later. | `runs++`<br>`visited += 12`<br>`due_minute += 30` | `gm_RandomMod` `gm_RandomFloat01` `gm_GetBuildingTechEffect` `he_IsEntityEligibleForAccident` `gm_ApplyEntityHealthDelta` `he_HandleAccidentOutcome` `gm_AddTime` | `RunSimUnfall:82` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_StartSimUnfall() / he_InitSimKrankheiten() | Create handler. Both set the due time to the current game day at 10:00 and clear +0xac, +0xb0 and +0xb4. |
| `tick` | RunSimUnfall() / RunSimKrankheiten() | Run handler, called by he_RunDueActions once the due time has passed. |
| `cancel` | action_state = -2 | The action framework marks the record cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `stride` | internal | int | 0 |  | Field +0xb0: slot stride of the current sweep. 0 means no sweep is set up; the next run picks one of 1, 3, 5, 7, 11, 13, 17, 19, 749, 751, 755, 757, 761, 763, 765 or 767 at random and a random start slot (+0xac, 0 to 767). |
| `visited` | internal | int | 0 | 0..768 | Field +0xb4: slots visited in the current sweep. Each run adds 12; at 768 or more the sweep ends. |
| `due_minute` | internal | int | 600 | 600..1050 | Due time of the next run as minutes after midnight (hour at +0x56, minute at +0x58). The create handler sets 10:00 of the current day; runs advance it by 30 minutes. |
| `days` | output | int | 0 |  | Number of times the due day at +0x52 was moved to the next day. |
| `runs` | output | int | 0 |  | Number of runs that rolled for 12 slots. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `RunSimUnfall` | C source | RELOC | GOLDTL `0x00554820` | [`RunSimUnfall.c`](../../../../src/Develop/DieGildeAddOn/game/RunSimUnfall.c) |
| `he_StartSimUnfall` | C source | RELOC | GOLDTL `0x00554770` | [`he_StartSimUnfall.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartSimUnfall.c) |
| `RunSimKrankheiten` | C source | RELOC | GOLDTL `0x00556ed0` | [`RunSimKrankheiten.c`](../../../../src/Develop/DieGildeAddOn/game/RunSimKrankheiten.c) |
| `he_InitSimKrankheiten` | C source | RELOC | GOLDTL `0x00556e30` | [`he_InitSimKrankheiten.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitSimKrankheiten.c) |

## Notes

- Accident roll (RunSimUnfall:51): a person passes he_IsEntityEligibleForAccident and has a home whose owner slot (+0x27) is set; with x = tech effect 2 of the home times 0.0125, an accident happens when 100 * rand < 25 - 20x. Health drops by 50 plus gm_RandomMod(255 * clamp(2 - x, 0, 2) + 1) and he_HandleAccidentOutcome reports the result.
- Illness roll (RunSimKrankheiten:56): a person passing he_IsEntityEligibleForIllness is rolled as f = 100 * rand. When the building pointer at entity +0x170 is null the threshold is 25 - 10 * rand (times 0.75 with special object 0x2b3); when it is set the threshold is 0 minus tech effect 8 of that building times 0.4 (0.25 for category 2 buildings), so such a person can only fall ill if that effect is negative. The illness happens when f is below the threshold. gm_ApplyRandomDisease picks the disease; the owner of the building at +0x16c (its slot at +0x27) is told through he_ResolveAccidentOutcome, otherwise a kind 6 or 7 person gets message 0x163c when the disease threshold is below its health. Constants read from GOLDTL 0x00662cf8, 0x00664f08, 0x00662908, 0x0066430c, 0x00665370, 0x006628ac and 0x00662a6c.
- The guards show kind 0x66. RunSimKrankheiten has the same structure (RunSimKrankheiten:18 cancel, RunSimKrankheiten:96 sweep end, RunSimKrankheiten:105 rollover at 18:00). At the sweep end RunSimKrankheiten sets the hour to 10 and the day forward but leaves the minute at +0x58 unchanged, while RunSimUnfall also sets it to 0.
- Strides 3 and 765 share the factor 3 with 768, so a sweep with one of them visits only every third slot, each three times. All other strides are coprime with 768 and visit every slot once.
- Any action_state other than 0 and -2 makes both run handlers return after setting up the stride, without rolling or rescheduling. No code path that sets such a state for these kinds was found.
- The creator is the turn start code (see player-turn-begin), which creates one action of each kind when none exists.
- GOLD has one create handler for both kinds: he_RegisterEventHandlers (GOLD 0x005532b0) registers he_InitTimedActionState (GOLD 0x0054c710) for kind 0x66 with RunSimUnfall (push at 0x005537fb) and for kind 0x70 with RunSimKrankheiten (push at 0x005538eb). Its body equals he_InitSimKrankheiten: due time = current game time with the hour set to 10, minute +0x58, +0x5c, +0xac, +0xb0 and +0xb4 cleared.

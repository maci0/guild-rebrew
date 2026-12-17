# Transport tick counter, loss roll and wear roll

Generated from [`data/actions/he-run-transport-wear-check.json`](../../data/actions/he-run-transport-wear-check.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Transport action (kind 0x0f)](he-run-transport.md)

After each travel tick he_RunTransport increments the counter at +0xd4. On tick 5 the transporter can be lost. From tick 5 on, a one-time roll stored in byte +0xf1 decides whether the transporter takes 10 points of condition damage. Kind 0x0f is HE_TRANSPORT (transport) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-transport-wear-check)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 9 | `action[0xf1]` |

Reviewed: a second reader compared every transition with the code.

![Transport tick counter, loss roll and wear roll](../../svg/actions/he-run-transport-wear-check.svg)

```mermaid
stateDiagram-v2
    state "0 Not rolled" as s0
    state "1 Roll passed" as s1
    state "2 Damaged" as s2
    state "Transporter lost" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s3: tick [ticks + 1 == 5 && lost_roll]
    s0 --> s2: tick [ticks + 1 ≥ 5 && wear_roll]
    s0 --> s1: tick [ticks + 1 ≥ 5]
    s0 --> s0: tick
    s1 --> s1: tick
    s2 --> s2: tick
    s0 --> s0: repath
    s1 --> s1: repath
    s2 --> s2: repath
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Not rolled | `0` | initial | The journey is young and the transporter has not been tested for wear yet. |  |
| 1 Roll passed | `1` | normal | The transporter passed its wear test and takes no road damage on this journey. |  |
| 2 Damaged | `2` | normal | The transporter was worn by the road (worse in snow or rain) and lost condition. |  |
| Transporter lost |  | final | The transporter was destroyed on the road and the transport ends. cm_SendKillTransporter and cm_SendSetHE(-1). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | tick | `ticks + 1 == 5 && lost_roll` | Transporter lost | On the fifth travel tick a weak transporter can be lost entirely; the owner is told. Message 0x1c46 with code 0x5ec to the owning house. | `ticks++` | `gm_RandomMod` `he_PostEntityMessage` `cm_SendKillTransporter` `cm_SendSetHE` | `0x0055ec5a` |
| 1 | 0 Not rolled | tick | `ticks + 1 >= 5 && wear_roll` | 2 Damaged | The transporter fails its one wear test: it loses condition and a human owner is warned. Message 0x1c45 with code 0x608 only when the owner slot kind is 6 or 7 and bit 0x01 of transporter +0x20 is clear. | `ticks++`<br>`damage = -10` | `gm_RandomMod` `he_PostEntityMessage` `gm_ChangeObjektZustand` | `0x0055ee68` |
| 2 | 0 Not rolled | tick | `ticks + 1 >= 5` | 1 Roll passed | The transporter passes its one wear test for this journey. | `ticks++` |  | `0x0055ee7a` |
| 3 | 0 Not rolled | tick |  | 0 Not rolled | Too early in the journey for any roll; only the tick counter advances. | `ticks++` |  | `0x0055ed14` |
| 4 | 1 Roll passed | tick |  | 1 Roll passed | The wear test is already passed; only the tick counter advances. | `ticks++` |  | `0x0055ed06` |
| 5 | 2 Damaged | tick |  | 2 Damaged | The damage is already applied; only the tick counter advances. | `ticks++` |  | `0x0055ed06` |
| 6 | 0 Not rolled | repath |  | 0 Not rolled | The walk into a building was restarted, so the tick count starts over. | `ticks = 0` |  | `he_StepTransportEntry.c:226` |
| 7 | 1 Roll passed | repath |  | 1 Roll passed | The walk into a building was restarted, so the tick count starts over. | `ticks = 0` |  | `he_StepTransportEntry.c:226` |
| 8 | 2 Damaged | repath |  | 2 Damaged | The walk into a building was restarted, so the tick count starts over. | `ticks = 0` |  | `he_StepTransportEntry.c:226` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | Travel tick | One pass through case 1 after the stepper call. |
| `repath` | +0xd4 := 0 | he_StepTransportEntry restarts the movement and clears the counter. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ticks` | internal | int | 0 |  | How many travel ticks this journey has taken (record field +0xd4). The loss and wear rolls become possible at tick 5. |
| `lost_roll` | input | bool | 0 |  | gm_RandomMod(0x1e) > byte +0x12 of the transporter. |
| `wear_roll` | input | bool | 0 |  | gm_RandomMod(0x69) > chance * 0.01 * byte +0x12. chance is 100.0 plus gm_GetBuildingTechEffect(owner Gebaeude, 2, 1) when the Gebaeude at transporter +0x1c resolves (else 0), minus 15.0 when the snow effect value is above 0x64, else minus 10.0 when the rain effect value is above 200. |
| `damage` | output | int | 0 |  | Condition change applied through gm_ChangeObjektZustand. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunTransport` | native disassembly | NEAR_MATCHING | GOLDTL `0x0055ea30` | [`he_RunTransport.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunTransport.c) |
| `he_StepTransportEntry` | C source | RELOC | GOLDTL `0x0055e4a0` | [`he_StepTransportEntry.c`](../../../../src/Develop/DieGildeAddOn/game/he_StepTransportEntry.c) |

## Notes

- Because he_StepTransportEntry can reset +0xd4 to 0, the loss roll on tick 5 can run more than once for type 4 transports. The wear roll runs once, since +0xf1 stays nonzero.

# Create player wizard

Generated from [`data/ui/ui-d2-create-player-wizard.json`](../../data/ui/ui-d2-create-player-wizard.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [New game, mission and network screens](map-ui-session.md)

Runs the player data wizard and the profession dialog for an existing player record, then copies name, coat of arms, gender, faith and profession back into the record.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-create-player-wizard)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 4 | 3 |  |

Reviewed: a second reader compared every transition with the code.

![Create player wizard](../../svg/ui/ui-d2-create-player-wizard.svg)

```mermaid
stateDiagram-v2
    state "Not called" as s0
    state "Player data wizard" as s1
    state "Profession dialog" as s2
    state "Returned 1" as s3
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: player-closed
    s2 --> s3: profession-closed
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not called |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Player data wizard |  | normal | The player enters name, gender, faith and coat of arms for an existing player record. The wizard is called with flags 0xc6 and a1 = 1, so back at step 0 does not close it. | [New game: player data wizard](ui-d2-choose-player-dialog.md) |
| Profession dialog |  | normal | The player picks a profession. |  |
| Returned 1 |  | final | The player record holds the new name, look and profession. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not called | open |  | Player data wizard | Copies the record's names into the name globals and sets the city name to "Eurer Stadt". The wizard reloads both names from the [Network] section of the game ini at its start (0x0053d4a0), so the record's names are not what it shows. |  | `d2_RunChoosePlayerDialog` | `d2_RunCreatePlayerWizard.c:20` |
| 1 | Player data wizard | player-closed |  | Profession dialog | The player data is entered and the profession choice follows. The result of the wizard is ignored. |  | `d2_ShowChooseProfessionDialog` | `d2_RunCreatePlayerWizard.c:24` |
| 2 | Profession dialog | profession-closed |  | Returned 1 | The result is ignored; the record is always updated. Besides the copied fields the short at record +0xa is set to 0x12 (18); its meaning is not established here. | `ret = 1` |  | `d2_RunCreatePlayerWizard.c:25` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunCreatePlayerWizard(p, s) | The game calls this function. |
| `player-closed` | d2_RunChoosePlayerDialog returns | The nested dialog ends with this result and control comes back to this dialog. |
| `profession-closed` | d2_ShowChooseProfessionDialog returns | The nested dialog ends with this result and control comes back to this dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ret` | output | int | 0 |  | Return value, always 1. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunCreatePlayerWizard` | C source | RELOC | GOLDTL `0x005144a0` | [`d2_RunCreatePlayerWizard.c`](../../../../src/Develop/Units/d2.v1/d2_RunCreatePlayerWizard.c) |

## Notes

- Only GoldTL has this function (0x005144a0).

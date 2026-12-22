# Alliance command dispatch

Generated from [`data/game-rules/alliance-command-dispatch.json`](../../data/game-rules/alliance-command-dispatch.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [People and dynasties](map-game-rules-people.md)

gm_HandleAllianceCommand reacts to five commands about a Stammtisch (regulars' table) of up to four persons attached to a building; the repository calls the group an alliance. It tells the human players involved and, for 'exec', moves money to the building owner and raises favor among all members.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/alliance-command-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 7 | 14 | `cmd` |

Reviewed: a second reader compared every transition with the code.

![Alliance command dispatch](../../svg/game-rules/alliance-command-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Route by command" as s1
    state "'leav' 0x6c656176" as s2
    state "'join' 0x6a6f696e" as s3
    state "'cler' 0x636c6572" as s4
    state "'exec' 0x65786563" as s5
    state "'new ' 0x6e657720" as s6
    [*] --> s0
    s0 --> s1: command
    s1 --> s2: [cmd == 0x6c656176]
    s2 --> s0: [!subject_found]
    s2 --> s0
    s1 --> s3: [cmd == 0x6a6f696e]
    s3 --> s0: [!subject_found]
    s3 --> s0
    s1 --> s4: [cmd == 0x636c6572]
    s4 --> s0
    s1 --> s5: [cmd == 0x65786563]
    s5 --> s0
    s1 --> s6: [cmd == 0x6e657720]
    s6 --> s0
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No group command is being handled. |  |
| Route by command |  | choice | The four letter command code selects what is announced. |  |
| 'leav' 0x6c656176 | `0x6c656176` | normal | A member leaves. |  |
| 'join' 0x6a6f696e | `0x6a6f696e` | normal | A new member joins. |  |
| 'cler' 0x636c6572 | `0x636c6572` | normal | The group is dissolved. |  |
| 'exec' 0x65786563 | `0x65786563` | normal | The group's event takes place. |  |
| 'new ' 0x6e657720 | `0x6e657720` | normal | A new group is announced. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | command |  | Route by command | A command for the group of a building arrives. The up to four member ids are resolved first. |  | `gm_LookupEntityRecordById` | `gm_HandleAllianceCommand.c:260` |
| 1 | Route by command | automatic | `cmd == 0x6c656176` | 'leav' 0x6c656176 | A member leaves. Command code 'leav' 0x6c656176. |  |  | `gm_HandleAllianceCommand.c:261` |
| 2 | 'leav' 0x6c656176 | automatic | `!subject_found` | Idle | The person the command is about no longer exists. Nobody is told. |  |  | `gm_HandleAllianceCommand.c:265` |
| 3 | 'leav' 0x6c656176 | automatic |  | Idle | Every other human member is told who left (text 0x189c). The owner, if human, gets text 0x1895, with the extra sentence 0x1897 when this was the last member. If four members were listed, they also get text 0x1899. |  | `gm_LookupEntityRecordById` `he_MessageBoxQuickjump` | `gm_HandleAllianceCommand.c:294` |
| 4 | Route by command | automatic | `cmd == 0x6a6f696e` | 'join' 0x6a6f696e | A new member joins. Command code 'join' 0x6a6f696e. |  |  | `gm_HandleAllianceCommand.c:328` |
| 5 | 'join' 0x6a6f696e | automatic | `!subject_found` | Idle | The person the command is about no longer exists. Nobody is told. |  |  | `gm_HandleAllianceCommand.c:332` |
| 6 | 'join' 0x6a6f696e | automatic |  | Idle | Every human member is told who joined (text 0x189b). The owner, if human, gets text 0x1894, with the extra sentence 0x1896 when the group is now full at four. |  | `gm_LookupEntityRecordById` `he_MessageBoxQuickjump` | `gm_HandleAllianceCommand.c:361` |
| 7 | Route by command | automatic | `cmd == 0x636c6572` | 'cler' 0x636c6572 | The group is dissolved. Command code 'cler' 0x636c6572. |  |  | `gm_HandleAllianceCommand.c:367` |
| 8 | 'cler' 0x636c6572 | automatic |  | Idle | Every human member gets text 0x189d. |  | `he_MessageBoxQuickjump` | `gm_HandleAllianceCommand.c:371` |
| 9 | Route by command | automatic | `cmd == 0x65786563` | 'exec' 0x65786563 | The group's event takes place. Command code 'exec' 0x65786563. |  |  | `gm_HandleAllianceCommand.c:387` |
| 10 | 'exec' 0x65786563 | automatic |  | Idle | Each member pays the owner the sum of the season prices of goods 0x17a and 0x179 (text 0x189a to human members, text 0x1893 with the total to a human owner). Favor (relationship matrix, cm_RequestCopyEntityData mode 1 adds 3, capped at 126) rises by 3 in both directions between the owner and each member. The member loop runs over ordered pairs and sends both directions each time, so between two members favor rises by 6 in each direction. |  | `gm_GetSeasonPrice` `cm_RequestTransferCurrencyNoKill` `cm_RequestCopyEntityData` `he_MessageBoxQuickjump` | `gm_HandleAllianceCommand.c:397` |
| 11 | Route by command | automatic | `cmd == 0x6e657720` | 'new ' 0x6e657720 | A new group is announced. Command code 'new ' 0x6e657720. |  |  | `gm_HandleAllianceCommand.c:419` |
| 12 | 'new ' 0x6e657720 | automatic |  | Idle | Every human player except the owner gets text 0x1898 with a jump to the building. |  | `he_MessageBoxQuickjump` | `gm_HandleAllianceCommand.c:426` |
| 13 | Route by command | automatic |  | Idle | Unknown command codes are ignored. |  |  | `gm_HandleAllianceCommand.c:433` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `command` | gm_HandleAllianceCommand(cmd, building, group, id, extra) | The game reports a change of the group or runs its event. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cmd` | input | int | 1785686382 | 1668048242 = 'cler', 1702389091 = 'exec', 1785686382 = 'join', 1818583414 = 'leav', 1852143392 = 'new ' | First argument, a four character code. |
| `subject_found` | input | bool | 1 |  | The id argument resolves to a person (the one who joins or leaves). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandleAllianceCommand` | C source | RELOC | GOLDTL `0x00549c50` | [`gm_HandleAllianceCommand.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleAllianceCommand.c) |

## Notes

- The function does not change the member list (four ids at +0x1c of the third argument). It only announces changes and applies the 'exec' effects.
- The group is the Stammtisch: its driver he_RunElectionCampaign (GoldTL 0x0054a210) sends 'new ' (0x0054a335) and then 'exec' once every 24 game hours (0x0054a3fc), and its 'cler' path logs the native string "stammtisch clear HE" (0x0054a4b3). Texts 0x1893 to 0x189d are the regulars' table messages in the game's text data (key _MN_STAMMTISCH_MB_*, heading 'Regulars' table!' except the added sentences 0x1896 and 0x1897): 0x1893 the owner earned the bill, 0x1894/0x1895 someone joined/left (owner), 0x1896 the table is full, 0x1897 the table is empty, 0x1898 a new regulars' table was established, 0x1899 a place is free, 0x189a the member's bill, 0x189b/0x189c someone joins/leaves your group, 0x189d your group has broken up. All messages use kind 0x5ec and a quickjump to the building.
- The owner is the entity whose slot index is in +0x27 of the building.
- The function exists in GoldTL (0x00549c50) and GoldDETL (0x00530130) only.

# Evidence link slot (Beweis)

Generated from [`data/offices/gs-evidence-link-slot.json`](../../data/offices/gs-evidence-link-slot.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md) / [Crime record state (Straftat)](gs-straftat-record-state.md)

One of 2048 pairs that say a character holds evidence for a crime. A pair is taken when a witness sees a crime and is released when the crime record is erased, when the evidence is used up in a duel challenge, or when the culprit dies.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gs-evidence-link-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 7 | `cm_CrimeEvidenceLinks[i] {owner, key}` |

Reviewed: a second reader compared every transition with the code.

![Evidence link slot (Beweis)](../../svg/offices/gs-evidence-link-slot.svg)

```mermaid
stateDiagram-v2
    state "Free" as s0
    state "Evidence held" as s1
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: add [duplicate]
    s0 --> s0: add [table_full]
    s0 --> s1: add
    s1 --> s0: crime-removed
    s1 --> s0: evidence-spent
    s1 --> s0: culprit-killed
    any_state --> s0: reset
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Free |  | initial | Owner and key are -1. The slot can take new evidence. |  |
| Evidence held |  | normal | The owner can view this crime in the evidence dialog and use it to accuse the culprit. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Free | add | `duplicate` | Free | The witness already has this evidence. The scan returns -2 and nothing is stored. | `ret = 0`<br>returns `0` |  | `gs_AllocEvidenceSlot.c:30` |
| 1 | Free | add | `table_full` | Free | All 2048 pairs are in use, so the witness gets no evidence. | `ret = 0`<br>returns `0` |  | `gs_AllocEvidenceSlot.c:36` |
| 2 | Free | add |  | Evidence held | The first free pair is filled with the witness and the crime id. | `ret = 1`<br>returns `1` |  | `gs_AddBeweis.c:21` |
| 3 | Evidence held | crime-removed |  | Free | The evidence is destroyed with its crime. The local player is told when it was his, the culprit record still exists and the removal was not forced. |  | `he_NotifyStraftatExpired` | `gs_RemoveStraftat.c:56` |
| 4 | Evidence held | evidence-spent |  | Free | The first pair with this owner and crime id is released. The crime record itself stays. |  |  | `cm_ExClearEvidenceLink.c:14` |
| 5 | Evidence held | culprit-killed |  | Free | The evidence disappears together with the crimes of the dead culprit. |  |  | `spiel.c:4130` |
| 6 | any state | reset |  | Free | Owner and key of every pair are set to -1. |  |  | `cm_InitCrimeRecords.c:24` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `add` | gs_AddBeweis(crime id, owner) | A witness of a new crime is given evidence: gs_AddBeweis directly, or the link evidence command (cm_ExLinkEvidence, sent by cm_RequestLinkEvidence from ai_RequestBuyGood and he_RunPruegel), which uses the same slot search. |
| `evidence-spent` | cm_ExClearEvidenceLink(key, owner) | One piece of evidence is used up. he_StartDuellChallenge sends it for up to 3 random pieces the challenger holds against the challenged character. |
| `culprit-killed` | gm_KillSpieler(culprit) | The character a crime record names at +0x16 dies. Every such crime record and all evidence for it are erased without a notice. |
| `reset` | cm_InitCrimeRecords() | The crime and evidence tables are reset to empty. |
| `crime-removed` | gs_RemoveStraftat() erases the crime | The crime this evidence belongs to is erased. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `duplicate` | input | bool | 0 |  | The same owner already holds evidence for the same crime. |
| `table_full` | input | bool | 0 |  | No pair with owner -1 and key -1 exists. |
| `ret` | output | int | 0 |  | Result of gs_AddBeweis: 1 evidence stored, 0 not stored. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gs_AddBeweis` | C source | RELOC | GOLDTL `0x004f5770` | [`gs_AddBeweis.c`](../../../../src/Develop/DieGildeAddOn/game/gs_AddBeweis.c) |
| `gs_AllocEvidenceSlot` | C source | RELOC | GOLDTL `0x004f58b0` | [`gs_AllocEvidenceSlot.c`](../../../../src/Develop/DieGildeAddOn/game/gs_AllocEvidenceSlot.c) |
| `gs_RemoveStraftat` | C source | RELOC | GOLDTL `0x004f5940` | [`gs_RemoveStraftat.c`](../../../../src/Develop/DieGildeAddOn/game/gs_RemoveStraftat.c) |
| `cm_ExLinkEvidence` | C source | RELOC | GOLDTL `0x004c9c70` | [`cm_ExLinkEvidence.c`](../../../../src/Develop/DieGildeAddOn/command/cm_ExLinkEvidence.c) |
| `cm_ExClearEvidenceLink` | C source | RELOC | GOLDTL `0x004c9cb0` | [`cm_ExClearEvidenceLink.c`](../../../../src/Develop/DieGildeAddOn/command/cm_ExClearEvidenceLink.c) |
| `gm_KillSpieler` | C source | RELOC | GOLDTL `0x00506ab0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `cm_InitCrimeRecords` | C source | RELOC | GOLDTL `0x004f6740` | [`cm_InitCrimeRecords.c`](../../../../src/Develop/DieGildeAddOn/command/cm_InitCrimeRecords.c) |
| `gs_CollectEvidenceForTarget` | C source | RELOC | GOLDTL `0x004f6470` | [`gs_CollectEvidenceForTarget.c`](../../../../src/Develop/DieGildeAddOn/game/gs_CollectEvidenceForTarget.c) |
| `gs_CollectEvidenceIndicesForTarget` | C source | RELOC | GOLDTL `0x004f63d0` | [`gs_CollectEvidenceIndicesForTarget.c`](../../../../src/Develop/DieGildeAddOn/game/gs_CollectEvidenceIndicesForTarget.c) |

## Notes

- gs_CollectEvidenceForTarget and gs_CollectEvidenceIndicesForTarget list the crimes of one culprit for which a given character holds evidence, as crime ids or record indexes. They clear 32 output entries and stop only when the count exceeds 32, so a 33rd entry can be written past a 32 entry buffer.
- gs_AddBeweis formats the text 'gs_AddBeweis(): Executed---- owner = %i, st_id = %i, slot = %i' into a local buffer and does not use it.

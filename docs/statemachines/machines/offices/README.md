# offices: state machines

Generated. Do not edit.

[Atlas](../../README.md) · [Coverage](../../coverage.md)

32 machines, 187 states, 365 transitions. 39 of 39 source files ruled on.

## Hierarchy

- [Offices and court overview](offices-overview.md) (dispatcher, level 1, 16 states)
  - [Crime record state (Straftat)](gs-straftat-record-state.md) (fsm, level 2, 3 states)
    - [Charge text by crime kind](gs-straftat-text-format.md) (dispatcher, level 3, 6 states)
    - [Evidence link slot (Beweis)](gs-evidence-link-slot.md) (lifecycle, level 4, 2 states)
  - [Daily office election round](amt-office-election-round.md) (sequence, level 2, 6 states)
    - [AI resolution of one office group](amt-office-application-resolve.md) (sequence, level 3, 6 states)
      - [AI vote among applicants for a vacant seat](amt-office-applicant-vote.md) (sequence, level 4, 5 states)
      - [AI vote on a dismissal motion](amt-office-dismissal-vote.md) (sequence, level 4, 6 states)
  - [Guild master privileges (three tiers)](amt-zunft-privileges.md) (dispatcher, level 2, 9 states)
    - [Guild office intrigue (tier 3)](amt-zunft-office-action.md) (dispatcher, level 3, 8 states)
    - [Guild price manipulation](amt-zunft-preismanipulation.md) (sequence, level 3, 6 states)
    - [Guild unrest (Aufruhr)](amt-zunft-aufruhr.md) (sequence, level 3, 5 states)
    - [Used marks of the guild privileges](amt-zunft-privilege-used-flags.md) (flags, level 4, 2 states)
  - [Historical rulers of slots 0x26 and 0x27](amt-historical-ruler-lifecycle.md) (lifecycle, level 2, 4 states)
  - [Office application (Amtsbewerbung)](amt-office-application.md) (protocol, level 2, 5 states)
    - [Applicant counter of an office seat](amt-office-applicant-count.md) (fsm, level 4, 3 states)
  - [Office bytes and title bits of a character](amt-office-holder-flags.md) (flags, level 2, 3 states)
  - [Office command round trip](amt-office-command.md) (protocol, level 2, 8 states)
    - [Apply office assignment](amt-office-assignment-apply.md) (dispatcher, level 3, 10 states)
  - [Office slot status](amt-office-slot-status.md) (fsm, level 2, 5 states)
  - [Office support privilege](amt-office-support-privilege.md) (sequence, level 2, 7 states)
  - [Office swap between two holders](amt-office-swap.md) (protocol, level 2, 6 states)
  - [Office table lifecycle (reset, populate, save, load)](amt-office-table-lifecycle.md) (lifecycle, level 2, 7 states)
    - [Starting office holders of a new game](amt-office-holders-init.md) (sequence, level 3, 7 states)
  - [Outside candidates for unwanted offices](amt-office-npc-candidate.md) (sequence, level 2, 6 states)
    - [Alternating spawn argument of office candidates](amt-office-candidate-spawn-toggle.md) (fsm, level 4, 3 states)
  - [Round update of the council offices](amt-council-office-reconcile.md) (sequence, level 2, 7 states)
    - [Council office 0x22 by wealth](amt-council-office-22-fill.md) (sequence, level 3, 4 states)
    - [Council offices 0x1c and 0x1d by wealth](amt-council-richest-fill.md) (sequence, level 3, 4 states)
    - [Guild master selection (amt_calc_zuenfte)](amt-zunft-master-selection.md) (sequence, level 3, 7 states)
  - [Start of a court trial (Prozess)](gs-court-trial-start.md) (sequence, level 2, 8 states)
  - [Title offices 0x23 to 0x25: nominate, vacate, assign](amt-title-office-cycle.md) (sequence, level 2, 3 states)

## All machines

| Machine | Kind | Level | States | Transitions | Evidence | Summary |
| --- | --- | ---: | ---: | ---: | --- | --- |
| [AI resolution of one office group](amt-office-application-resolve.md) | sequence | 3 | 6 | 7 | native | Resolves all open decisions of one office group without a council session. Pass 1 votes on every dismissal motion, pass 2 fills every vacant seat that has applicants. Each decision sends an office command and waits for it. |
| [AI vote among applicants for a vacant seat](amt-office-applicant-vote.md) | sequence | 4 | 5 | 7 | native | Fills one vacant seat that has applicants. A single applicant is appointed directly. With several applicants the holders of the group who rank next to the seat vote through ai_SelectOfficeCandidate. A unique leader wins, a tie is broken by a random pick among the tied leaders. |
| [AI vote on a dismissal motion](amt-office-dismissal-vote.md) | sequence | 4 | 6 | 5 | native | Vote on one slot with status 2. Every office holder of the group votes through ai_CompareOfficeCandidates. If more votes fall on index 0 than on index 1 the holder is removed and the seat opens, otherwise the holder is confirmed. Voters then change their relation to the holder. |
| [Alternating spawn argument of office candidates](amt-office-candidate-spawn-toggle.md) | fsm | 4 | 3 | 4 | source | A static value that alternates between 0 and 1 on every outside candidate spawned, so that consecutive candidates alternate in gender. It starts at 2, which means not yet seeded, and is seeded with a random 0 or 1 on first use. |
| [Applicant counter of an office seat](amt-office-applicant-count.md) | fsm | 4 | 3 | 7 | native | Counter of applicants on one vacant office seat. It is raised by each accepted application up to 4, lowered when an applicant is released or appointed to the twin seat, and zeroed when the seat is vacated. |
| [Apply office assignment](amt-office-assignment-apply.md) | dispatcher | 3 | 10 | 15 | source | Executes one office command. It first strips the office from the previous holder of the slot, then updates the new holder according to the class of the office (city office, council office, title), and finally writes holder, setter and status into the slot. |
| [Charge text by crime kind](gs-straftat-text-format.md) | dispatcher | 3 | 6 | 14 | source | Builds the sentence that names a crime in the trial. The crime kind selects one of three range handlers and inside it one text id. Text ids come in pairs: the id as listed is used for a repeated offence and the next id for a single one. |
| [Council office 0x22 by wealth](amt-council-office-22-fill.md) | sequence | 3 | 4 | 6 | source | Gives council office 0x22 to the richest owner of a building of category 7 whose profession lies in 0xd to 0x12. A richer candidate replaces the current holder. |
| [Council offices 0x1c and 0x1d by wealth](amt-council-richest-fill.md) | sequence | 3 | 4 | 7 | source | Gives one of the two council offices 0x1c and 0x1d to the richest owner among two building classes. Only one of the two offices is held at a time. A richer candidate replaces the holder, and the office switches when the candidate belongs to the other class. |
| [Crime record state (Straftat)](gs-straftat-record-state.md) | fsm | 2 | 3 | 13 | source | State of one of the 512 crime records. A record is created when a crime is committed, counts down while it is active, can be held by a running court action, and is freed when it expires, is pardoned or was tried. Freeing it also drops every evidence link that points to it. |
| [Daily office election round](amt-office-election-round.md) | sequence | 2 | 6 | 15 | native | Runs once per day from the game loop. It walks the six city office groups from 6 down to 1, drops dismissal motions whose parties are gone, and decides per group whether a human player is involved. Groups without humans are resolved at once by AI votes. If any group involves a human the function returns 1 and the caller starts the council session instead. |
| [Evidence link slot (Beweis)](gs-evidence-link-slot.md) | lifecycle | 4 | 2 | 7 | source | One of 2048 pairs that say a character holds evidence for a crime. A pair is taken when a witness sees a crime and is released when the crime record is erased, when the evidence is used up in a duel challenge, or when the culprit dies. |
| [Guild master privileges (three tiers)](amt-zunft-privileges.md) | dispatcher | 2 | 9 | 25 | source | A guild master (council offices 0x1e to 0x21) has three privileges of rising strength. Each has an eligibility check that the menus and the AI call first, and an execution function that marks the privilege as used. This machine routes a request to the tier and shows the check result. |
| [Guild master selection (amt_calc_zuenfte)](amt-zunft-master-selection.md) | sequence | 3 | 7 | 14 | source | Fills one guild master office (Zunftmeister, roles 0x1e to 0x21). It needs at least three buildings of the guild trade. If the guild house does not exist yet it orders its construction for the city. Otherwise the richest eligible building owner replaces the current master when richer. |
| [Guild office intrigue (tier 3)](amt-zunft-office-action.md) | dispatcher | 3 | 8 | 14 | source | Execution of the tier 3 guild privilege. One random roll decides success (above 0.3). The effect depends on which guild master office the actor holds: 0x1e has a city office holder dismissed, 0x20 wins the favour of a whole office group, 0x1f and 0x21 set the holders of a group against each other. The attempt costs 8 action points and marks the privilege used whether it works or not. |
| [Guild price manipulation](amt-zunft-preismanipulation.md) | sequence | 3 | 6 | 13 | source | Execution of the tier 1 guild privilege (Preismanipulation). The best building of the chosen guild's trade is found, one or two of its products are picked at random, and their market price in the active town is scaled up or down by an amount that grows with the actor's skill. All players are told. |
| [Guild unrest (Aufruhr)](amt-zunft-aufruhr.md) | sequence | 3 | 5 | 7 | source | Execution of the tier 2 guild privilege. The guild master pays a sum to incite the workers of another owner's building. Each worker's relation to the owner drops, the money is split among the workers, and the owner and all players are told. |
| [Historical rulers of slots 0x26 and 0x27](amt-historical-ruler-lifecycle.md) | lifecycle | 2 | 4 | 8 | source | The two ruler slots (roles 0x26 and 0x27) are filled from a list of historical persons. When a slot is empty and the start year of the next entry is reached a ruler character is created. He is removed and killed when the end year of the current entry is reached. A ruler who dies earlier frees the slot at once. |
| [Office application (Amtsbewerbung)](amt-office-application.md) | protocol | 2 | 5 | 15 | native | A character applies for a city office. The client picks the open seat or seats of the role and sends an assign office command. The command check counts the applicant on the seat and stores the applied role in the character. The application ends with an appointment, a release or the daily synchronisation. |
| [Office bytes and title bits of a character](amt-office-holder-flags.md) | flags | 2 | 3 | 18 | native | Office related fields of one character record: held city office, highest office reached, applied office, council office, and title bits. They are written by office commands, releases, the daily synchronisation and privileges, and read by salary, favour and election code. |
| [Office command round trip](amt-office-command.md) | protocol | 2 | 8 | 10 | source | Every change of an office holder goes through one command. The sender builds a 11 byte request for a slot, the command layer validates it and applies it on all machines, and callers that need the result poll the command status while stepping the command queue. |
| [Office slot status](amt-office-slot-status.md) | fsm | 2 | 5 | 22 | native | Status byte of one office slot (Amt). It tells whether the office is held, under a dismissal motion, vacant and open for applications, or vacant and closed. It changes when an office command is executed, when a character loses all offices, and in the daily synchronisation after the council session. |
| [Office support privilege](amt-office-support-privilege.md) | sequence | 2 | 7 | 10 | source | A privilege used once per character: the actor publicly backs one office holder. The relation between the actor and that holder rises by 100 and the relation with every other holder of the same office group drops by 20. AI characters apply it directly, the local player picks the target and confirms in a dialog. |
| [Office swap between two holders](amt-office-swap.md) | protocol | 2 | 6 | 9 | source | A third character makes two office holders of the same group and level exchange their seats. The request costs the initiator 6 of his action points. For the local player the caller waits for the command result. |
| [Office table lifecycle (reset, populate, save, load)](amt-office-table-lifecycle.md) | lifecycle | 2 | 7 | 11 | source | Lifecycle of the 42 entry office table (Aemter). It is reset to empty slots, filled once at game start or from a savegame, and written back on save. Each slot is 0x18 bytes: id, holder id, office role, applicant count, status, setter id. |
| [Offices and court overview](offices-overview.md) | dispatcher | 1 | 16 | 30 | source | City offices, council offices and title offices: applying, electing, dismissing and using the privileges of an office, and the crime records and trials that belong to the court. |
| [Outside candidates for unwanted offices](amt-office-npc-candidate.md) | sequence | 2 | 6 | 8 | source | Office side of the daily council event: when a low or middle city office is vacant and has at most one applicant, one or two outside candidates are spawned. Each is given a starting sum and applies for the office, so that elections do not run dry. |
| [Round update of the council offices](amt-council-office-reconcile.md) | sequence | 2 | 7 | 10 | source | Runs once per round from gm_RunRoundUpdate. It checks the seven council offices (roles 0x1c to 0x22): a holder who died, no longer carries the office or changed to a profession outside the range of the office is removed. Then the guild master offices and the richest citizen offices are filled again. |
| [Start of a court trial (Prozess)](gs-court-trial-start.md) | sequence | 2 | 8 | 10 | source | Turns an accusation into a trial request. It needs a court building, picks the judge, adds the holder of office 0x11 when neither party holds it, finds two further participants near the accuser and sends the trial message (type 0x2c) that starts the court cutscene. |
| [Starting office holders of a new game](amt-office-holders-init.md) | sequence | 3 | 7 | 10 | native | Creates the first generation of the town's 30 city office holders when a new game starts. Existing non player characters are reused, the rest are spawned. Each gets money, age and rank by the level of the office, is appointed, and the top holders also get a title. Then couples are married, some get a child, sixteen extra citizens are added and the historical rulers are spawned. |
| [Title offices 0x23 to 0x25: nominate, vacate, assign](amt-title-office-cycle.md) | sequence | 2 | 3 | 10 | source | Cycle that awards one of the three title offices per year. In years not divisible by 4 one title is selected by year modulo 4. Up to four holders of the matching top city office are nominated, the current title holder is removed, and the ruler picks the nominee with the best score. The selected index is shared with all machines through a system message. |
| [Used marks of the guild privileges](amt-zunft-privilege-used-flags.md) | flags | 4 | 2 | 4 | source | Three bits in the character dword at +0x1c8 record that a guild privilege was used. Each execution function sets its bit through a change bits command and the matching check refuses while the bit is set. |

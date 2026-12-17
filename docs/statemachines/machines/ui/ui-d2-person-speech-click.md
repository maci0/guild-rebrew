# What a clicked person says

Generated from [`data/ui/ui-d2-person-speech-click.json`](../../data/ui/ui-d2-person-speech-click.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

When the player clicks a person in the street, that person says something: a hint about the job they are doing (crimes included), a comment on the state of the town, or a remark on a recent event. The function picks one text and hands it to the label above the character.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-person-speech-click)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 5 | 32 |  |

Reviewed: a second reader compared every transition with the code.

![What a clicked person says](../../svg/ui/ui-d2-person-speech-click.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Nobody asked" as s0
    state "May this person answer" as s1
    state "Talk about the job" as s2
    state "Event remark or planned line" as s3
    state "Line chosen" as s4
    [*] --> s0
    s0 --> s1: click
    s1 --> s0: [!addressable]
    s1 --> s0: [in_building && !talk_room]
    s1 --> s2: [known_person && action != 0]
    s1 --> s3
    s2 --> s3: [action == 0x49 && target_ok]
    s2 --> s3: [action == 0x44 && target_ok]
    s2 --> s3: [action == 0x28]
    s2 --> s3: [action == 0x3c && target_ok]
    s2 --> s3: [action == 0x19 && target_ok]
    s2 --> s3: [action == 0x62]
    s2 --> s3: [action == 0x18 && target_ok]
    s2 --> s3: [action == 0x40 && target_ok]
    s2 --> s3: [action == 0x43]
    s2 --> s3: [action == 0x61]
    s2 --> s3: [action == 0x48]
    s2 --> s3: [action == 0x64 && target_ok]
    s2 --> s3: [action == 0x65]
    s2 --> s3: [action == 0x1a && target_ok]
    s2 --> s3: [action == 0x89 && target_ok]
    s2 --> s3: [action == 0x8e]
    s2 --> s3: [action == 0xa1]
    s2 --> s3: [(action == 0x3f || action == 0x75) && target_ok]
    s2 --> s3: [action == 0x14 && target_ok]
    s2 --> s3: [action == 0x8c && target_ok && (workplace_class…]
    s2 --> s3: [action == 0x49 || action == 0x44 || action == 0…]
    s2 --> s3
    s3 --> s4: [rumour_roll && event_active && event_due]
    s3 --> s4: [topic ＞ 0 && !(rumour_roll && event_active)]
    s3 --> s4: [line != 0]
    s3 --> s0
    s4 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Nobody asked |  | initial | The player has not clicked a person in this frame. |  |
| May this person answer |  | choice | Checks whether the figure can be addressed here. |  |
| Talk about the job |  | choice | Looks for a line that fits the person's current action. |  |
| Event remark or planned line |  | choice | A recent event can replace the planned line. |  |
| Line chosen |  | choice | The chosen line goes to the character's speech label. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Nobody asked | click |  | May this person answer | The player clicked a person in the scene. |  |  | `0x00531d5c` |
| 1 | May this person answer | automatic | `!addressable` | Nobody asked | The character's object is flagged as not addressable, so the click gets no answer. | `line = 0` |  | `0x00531de2` |
| 2 | May this person answer | automatic | `in_building && !talk_room` | Nobody asked | Inside most buildings people do not answer. Only the town hall (class 0xf) and the Bar Room (room object 0x120) of a tavern (class 0x16) allow it. | `line = 0` |  | `0x00531dee` |
| 3 | May this person answer | automatic | `known_person && action != 0` | Talk about the job | The person is carrying out an action and may talk about it. | `line = 0`<br>`topic = 0` |  | `0x00531eb0` |
| 4 | May this person answer | automatic |  | Event remark or planned line | The person has nothing to do and picks a subject about the town. | `topic = (reserved_job && topic_roll == 3) ? 4 : topic_roll`<br>`line = topic * 0xf + 0x11e9` |  | `0x005323f5` |
| 5 | Talk about the job | automatic | `action == 0x49 && target_ok` | Event remark or planned line | The person is on a job of kind Angriff (attack) and says so, naming which building and whose it is. | `line = 0x124a + variant` | `gm_SearchTable67` `gm_RandomMod` `io_FormatTextBuffer` | `0x00531ef2` |
| 6 | Talk about the job | automatic | `action == 0x44 && target_ok` | Event remark or planned line | The person is on a job of kind Razzia (raid by the watch) and says so, naming the building and its owner. | `line = 0x1259 + variant` | `gm_SearchTable67` `gm_RandomMod` `io_FormatTextBuffer` | `0x00531f38` |
| 7 | Talk about the job | automatic | `action == 0x28` | Event remark or planned line | The person is on a job of kind Ernten (harvest) and says so. | `line = 0x124d + variant` | `gm_RandomMod` `io_FormatTextBuffer` | `0x00531f7e` |
| 8 | Talk about the job | automatic | `action == 0x3c && target_ok` | Event remark or planned line | The person is on a job of kind Entfuehren (kidnapping) and says so, naming the victim. | `line = 0x1253 + variant` | `gm_LookupEntityRecordById` `gm_RandomMod` `io_FormatTextBuffer` | `0x00531fa2` |
| 9 | Talk about the job | automatic | `action == 0x19 && target_ok` | Event remark or planned line | The person is on a job of kind Sabotage and says so, naming the building and its owner. | `line = 0x125c + variant` | `gm_SearchTable67` `gm_RandomMod` `io_FormatTextBuffer` | `0x00532059` |
| 10 | Talk about the job | automatic | `action == 0x62` | Event remark or planned line | The person is on a job of kind Schutzgeld (protection money) and says so. | `line = 0x125f + variant` | `gm_RandomMod` `io_FormatTextBuffer` | `0x0053209f` |
| 11 | Talk about the job | automatic | `action == 0x18 && target_ok` | Event remark or planned line | The person is on a job of kind Spionage (spying) and says so, naming the person spied on. | `line = 0x1262 + variant` | `gm_LookupEntityRecordById` `gm_RandomMod` `io_FormatTextBuffer` | `0x005320c3` |
| 12 | Talk about the job | automatic | `action == 0x40 && target_ok` | Event remark or planned line | The person is on a job of kind GebSpionage (building espionage) and says so, naming the building and its owner; buildings without an owner give no line. | `line = 0x1265 + variant` | `gm_SearchTable67` `gm_RandomMod` `io_FormatTextBuffer` | `0x00532107` |
| 13 | Talk about the job | automatic | `action == 0x43` | Event remark or planned line | The person is on a job of kind Streife (patrol) and says so. | `line = 0x1268 + variant` | `gm_RandomMod` `io_FormatTextBuffer` | `0x0053215c` |
| 14 | Talk about the job | automatic | `action == 0x61` | Event remark or planned line | The person is on a job of kind Taschendieb (pickpocket) and says so. | `line = 0x126b + variant` | `gm_RandomMod` `io_FormatTextBuffer` | `0x00532180` |
| 15 | Talk about the job | automatic | `action == 0x48` | Event remark or planned line | The person is on a job of kind Ueberfall (highway ambush) and says so. | `line = 0x126e + variant` | `gm_RandomMod` `io_FormatTextBuffer` | `0x005321a4` |
| 16 | Talk about the job | automatic | `action == 0x64 && target_ok` | Event remark or planned line | The person is on a job of kind Betriebspruefung (business inspection) and says so, naming the building and its owner. | `line = 0x1271 + variant` | `gm_SearchTable67` `gm_RandomMod` `io_FormatTextBuffer` | `0x005321c8` |
| 17 | Talk about the job | automatic | `action == 0x65` | Event remark or planned line | The person is on a job of kind patrol of the surrounding land (he_RunUmlandPatrol) and says so. | `line = 0x1274 + variant` | `gm_RandomMod` `io_FormatTextBuffer` | `0x0053220e` |
| 18 | Talk about the job | automatic | `action == 0x1a && target_ok` | Event remark or planned line | The person is on a job of kind Pruegel (hired beating) and says so, naming the person to be beaten. | `line = 0x1277 + variant` | `gm_LookupEntityRecordById` `gm_RandomMod` `io_FormatTextBuffer` | `0x00532232` |
| 19 | Talk about the job | automatic | `action == 0x89 && target_ok` | Event remark or planned line | The person is on a job of kind Hauch des Verfalls (breath of decay) and says so, naming the target person. | `line = 0x127a + variant` | `gm_LookupEntityRecordById` `gm_RandomMod` `io_FormatTextBuffer` | `0x005322bc` |
| 20 | Talk about the job | automatic | `action == 0x8e` | Event remark or planned line | The person is on a job of kind collecting on a Pakt mit dem Tod (death pact) and says so. | `line = 0x127d + variant` | `gm_RandomMod` `io_FormatTextBuffer` | `0x00532300` |
| 21 | Talk about the job | automatic | `action == 0xa1` | Event remark or planned line | The person is on a job of kind the travelling circus troupe event and says so. | `line = 0x1280 + variant` | `gm_RandomMod` `io_FormatTextBuffer` | `0x00532324` |
| 22 | Talk about the job | automatic | `(action == 0x3f \|\| action == 0x75) && target_ok` | Event remark or planned line | The person is out for an Einbruch (burglary) or a Raubzug (robbery raid) and names the building and its owner. | `line = 0x1250 + variant` | `gm_SearchTable67` `gm_RandomMod` `io_FormatTextBuffer` | `0x00532276` |
| 23 | Talk about the job | automatic | `action == 0x14 && target_ok` | Event remark or planned line | A herb gatherer (Kraeuter) working for a tailor (class 0x20) talks about raw materials for the new collection; for all other employers about looking for herbs. | `line = (workplace_class == 0x20 ? 0x1286 : 0x1256) + variant` | `gm_RandomMod` `io_FormatTextBuffer` | `0x00531fe6` |
| 24 | Talk about the job | automatic | `action == 0x8c && target_ok && (workplace_class == 0x1d \|\| workplace_class == 0x1f)` | Event remark or planned line | Somebody searching raw materials (Rohstoffsuchen) speaks by employer: for a graveyard (class 0x1d) he looks for bones, for a Vagabonds' Camp (class 0x1f) he lies in wait for a hare; others stay silent. | `line = (workplace_class == 0x1d ? 0x1283 : 0x1289) + variant` | `gm_RandomMod` `io_FormatTextBuffer` | `0x00532348` |
| 25 | Talk about the job | automatic | `action == 0x49 \|\| action == 0x44 \|\| action == 0x3c \|\| action == 0x19 \|\| action == 0x18 \|\| action == 0x40 \|\| action == 0x64 \|\| action == 0x1a \|\| action == 0x89 \|\| action == 0x3f \|\| action == 0x75 \|\| action == 0x14 \|\| action == 0x8c` | Event remark or planned line | The person's job has its own lines, but the target or employer is gone, so there is no line for it. |  |  | `0x00531ef2` |
| 26 | Talk about the job | automatic |  | Event remark or planned line | Any other job is not talked about. The person picks a subject about the town instead. | `topic = (reserved_job && topic_roll == 3) ? 4 : topic_roll`<br>`line = topic * 0xf + 0x11e9` |  | `0x005323bd` |
| 27 | Event remark or planned line | automatic | `rumour_roll && event_active && event_due` | Line chosen | A recent historical event is the talk of the town. Half of the time, while action 0x52 runs, the person mentions it instead of anything else. | `line = event_line` | `he_StartHandlungSearch` `d2_SetHoverTooltip` | `0x00532496` |
| 28 | Event remark or planned line | automatic | `topic > 0 && !(rumour_roll && event_active)` | Line chosen | Small talk about unemployment, poverty, crime or the tax rate: the line fits how high the chosen town value is, in five levels from very low to very high, with three wordings each. | `line += town_level + variant` | `gm_GetCityStatsSummary` `gm_GetBuildingLevelRatio` `d2_SetHoverTooltip` | `0x00532433` |
| 29 | Event remark or planned line | automatic | `line != 0` | Line chosen | The prepared line about the person's job is shown over the head. |  | `d2_SetHoverTooltip` | `0x00532509` |
| 30 | Event remark or planned line | automatic |  | Nobody asked | There is nothing to say, so the click gets no answer. |  |  | `0x00532507` |
| 31 | Line chosen | automatic |  | Nobody asked | The text has been handed to the speech label list, which shows it over the character. |  |  | `0x00531c40` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `click` | left click on a person | The player clicks a person or a figure in the scene while the world accepts selection. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `addressable` | input | bool | 1 |  | The character object's flag byte +4 has mask 1 set, or no character object was found. |
| `in_building` | input | bool | 0 |  | The player is inside a building view. |
| `talk_room` | input | bool | 0 |  | The building view is one where people answer: the town hall line (class 0xf: Town Hall, Council Headquarters), or the tavern line (class 0x16) while the Bar Room (room object 0x120) is shown. |
| `known_person` | input | bool | 1 |  | The clicked figure belongs to a person record. Nameless passers-by have none. |
| `action` | input | int | 0 | 0 = none, 20 = Kraeuter (herb gathering), 24 = Spionage (spying), 25 = Sabotage, 26 = Pruegel (hired beating), 40 = Ernten (harvest; the lines are about felling trees), 60 = Entfuehren (kidnapping), 63 = Einbruch (burglary), 64 = GebSpionage (building espionage), 67 = Streife (patrol), 68 = Razzia (raid by the watch), 72 = Ueberfall (highway ambush), 73 = Angriff (attack), 97 = Taschendieb (pickpocket), 98 = Schutzgeld (protection money), 100 = Betriebspruefung (business inspection), 101 = patrol of the surrounding land (he_RunUmlandPatrol), 117 = Raubzug (robbery raid), 137 = Hauch des Verfalls (breath of decay), 140 = Rohstoffsuchen (raw material search), 142 = selling a Pakt mit dem Tod (pact with Death), 161 = begging with a dancing bear (the travelling entertainers' event) | Kind of the action the person is carrying out, 0 for none. |
| `target_ok` | input | bool | 1 |  | The building, person or employer the job refers to still exists. |
| `workplace_class` | input | int | 32 | 0..255 | Prototype class of the person's employer, read only for herb gathering and raw material search: 0x20 tailor line (Sewing-Room), 0x1d graveyard line, 0x1f Vagabonds' Camp line. |
| `reserved_job` | input | bool | 0 |  | The person's work belongs to category slot 0xb or 0xc. These people never talk about subject 3. |
| `topic_roll` | input | int | 1 | 1 = unemployment (city statistic 1), 2 = poverty (valued by gm_GetBuildingLevelRatio), 3 = crime (city statistic 2), 4 = tax rate (city statistic 0) | Random subject 1 to 4. Each subject has 15 lines from text 0x11e9 + subject * 0xf: five levels from very low to very high, three wordings each. |
| `variant` | input | int | 0 | 0..2 | Random wording 0 to 2. |
| `town_level` | input | int | 7 | 0..15 | The chosen town value scaled to 0..15. |
| `rumour_roll` | input | bool | 0 |  | A coin flip came up for the recent event. |
| `event_active` | input | bool | 0 |  | Action 0x52 (event commentary marker, 24 hours) is running. |
| `event_due` | input | bool | 0 |  | The history module has a current event (hst_DueEventReadOffset is not -1). |
| `event_line` | input | int | 256 |  | Text id of one of the non-empty commentary lines of the current event. |
| `topic` | internal | int | 0 |  | Chosen small talk subject, 0 when the person speaks about a job. |
| `line` | output | int | 0 |  | Text id of the spoken line, 0 for silence. Job lines get names filled in first. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateHoverTooltip` | native disassembly | RELOC | GOLDTL `0x00531d20` | [`d2_UpdateHoverTooltip.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateHoverTooltip.c) |

## Sub-machines

- [Speech label above a person](ui-d2-person-speech-label.md): One of 64 labels that show a spoken line above a character for 0x12c game ticks.

## Notes

- GOLDTL 0x00531d20 is NEAR_MATCHING. The gates, the byte table at 0x005325a8 with all 21 action kinds, the jump table at 0x00532554, every text base and the final selection were read from the native code and agree with the C.
- Action kinds were named from the actions slice and from the handler registration in he_RegisterEventHandlers.c. The spoken lines were read from the game's text data (Text_U_EwKommentare, keys _EINWOHNERKOMMENTARE_*): small talk bases 0x11f8 ARBEITSLOSIGKEIT (unemployment), 0x1207 ARMUT (poverty), 0x1216 KRIMINALITAET (crime), 0x1225 STEUERRATE (tax rate); job lines _TAETIGKEIT_* match the action kinds, for example 0x124a ANGRIFF_GEBAEUDE, 0x1250 EINBRUCH, 0x124d BAUM_FAELLEN for Ernten, 0x127d VERSICHERUNG (pact with Death) and 0x1280 BETTELN for action 0xa1. The base 0x11e9 itself (subject 0) holds lines on the citizens' distrust of the player (MISSTRAUEN_GEGENUEBER_SPIELER); the random roll gives only subjects 1 to 4. The ids 0x11e4..0x1228 are also used by Text_I3_Spezial_Meisterpruefung, which the text definition file does not load.
- The town value is multiplied by 15 before it is truncated, so wordings of neighbouring quality steps overlap and a full value of 1.0 reaches into the next subject's lines.
- When the event remark is chosen but no event is current, the native code keeps the planned line; for small talk that is the first text of the subject (line = topic * 0xf + 0x11e9).
- City statistics 0, 1 and 2 of gm_GetCityStatsSummary are named by the lines they select: 0 the tax rate, 1 unemployment, 2 crime. Subject 2 uses gm_GetBuildingLevelRatio but its lines speak of poverty and prosperity.
- The function name says hover, but it acts only on a left click (io_LeftButtonClicked).

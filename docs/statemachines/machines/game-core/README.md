# game-core: state machines

Generated. Do not edit.

[Atlas](../../README.md) · [Coverage](../../coverage.md)

32 machines, 209 states, 365 transitions. 10 of 10 source files ruled on.

## Hierarchy

- [World records overview](game-core-overview.md) (dispatcher, level 1, 7 states)
  - [Game clock and season](gm-game-clock.md) (fsm, level 2, 5 states)
  - [Game world tables lifecycle](gm-world-tables-lifecycle.md) (lifecycle, level 2, 4 states)
    - [gm_Open load sequence](gm-open-load-sequence.md) (sequence, level 3, 13 states)
    - [Character name table lifecycle](gm-head-icon-table.md) (lifecycle, level 4, 2 states)
      - [Head set portrait icon cache](gm-head-set-icon-cache.md) (fsm, level 4, 3 states)
  - [Gebaeude (building) record lifecycle](gm-gebaeude-lifecycle.md) (lifecycle, level 2, 5 states)
    - [Building filter search iterator](gm-gebaeude-filter-search.md) (fsm, level 3, 5 states)
      - [Building filter tag dispatcher](gm-gebaeude-filter-args.md) (dispatcher, level 4, 9 states)
    - [gm_AllocGebaeude setup sequence](gm-alloc-gebaeude-sequence.md) (sequence, level 3, 9 states)
      - [Component walk room flag](gm-alloc-gebaeude-room-mode.md) (flags, level 4, 3 states)
      - [gm_AllocGebaeude per type init](gm-alloc-gebaeude-type-init.md) (dispatcher, level 4, 14 states)
      - [gm_AllocRaum room setup](gm-alloc-raum-sequence.md) (sequence, level 4, 7 states)
    - [gm_AssignBuildingOwner steps](gm-assign-building-owner.md) (sequence, level 3, 8 states)
    - [Fallback public building cursor](sim-service-building-cursor.md) (fsm, level 4, 2 states)
    - [gm_CleanupBuildingEntity type dispatcher](gm-cleanup-gebaeude-type.md) (dispatcher, level 4, 8 states)
  - [Market availability refresh (gm_ObjectsAvailble)](gm-market-availability-refresh.md) (sequence, level 2, 8 states)
  - [Objekt (object) record lifecycle](gm-objekt-lifecycle.md) (lifecycle, level 2, 4 states)
    - [gm_AllocObjekt type specific init](gm-alloc-objekt-type-init.md) (dispatcher, level 3, 11 states)
      - [Karren (cart) object setup](gm-alloc-karren-spawn.md) (sequence, level 4, 9 states)
    - [gm_ff_Objekt object query iterator](gm-objekt-query-iterator.md) (fsm, level 3, 5 states)
      - [gm_ff_Objekt filter tag dispatcher](gm-objekt-query-filter-args.md) (dispatcher, level 4, 10 states)
      - [Object query traversal stack](gm-objekt-query-traversal.md) (fsm, level 4, 2 states)
  - [Spieler (character) slot lifecycle](gm-spieler-slot-lifecycle.md) (lifecycle, level 2, 5 states)
    - [Citizen creation by flags](sim-create-citizen.md) (sequence, level 3, 7 states)
      - [Random parent pair search](sim-find-and-match-parents.md) (sequence, level 4, 5 states)
    - [gm_AllocSpieler creation sequence](gm-alloc-spieler-sequence.md) (sequence, level 3, 12 states)
      - [Family number counters](gm-family-id-counters.md) (fsm, level 4, 2 states)
    - [gm_KillSpieler steps](gm-kill-spieler.md) (sequence, level 3, 9 states)
    - [Heir takes over (gm_ChangePlayerIdentityImpl)](gm-change-player-identity.md) (sequence, level 3, 12 states)
    - [Character home building link](gm-spieler-residence-link.md) (fsm, level 4, 2 states)
    - [Citizen reserved for hiring flag](gm-spieler-reserved-flag.md) (flags, level 4, 2 states)

## All machines

| Machine | Kind | Level | States | Transitions | Evidence | Summary |
| --- | --- | ---: | ---: | ---: | --- | --- |
| [Building filter search iterator](gm-gebaeude-filter-search.md) | fsm | 3 | 5 | 14 | source | One global iterator over the 0x100 building records. gm_StartFilteredEntitySearch resets the filter globals, parses tagged arguments and returns the first match. gm_FindNextFilteredEntity returns each further match. A new start overwrites a running search. |
| [Building filter tag dispatcher](gm-gebaeude-filter-args.md) | dispatcher | 4 | 9 | 16 | source | gm_StartFilteredEntitySearch reads arg_count tagged arguments. Each tag selects one filter global. Tags 0 to 5 consume one more argument word. |
| [Character home building link](gm-spieler-residence-link.md) | fsm | 4 | 2 | 14 | source | Slot field +0x170 points at the building a character lives in. For citizens it is a house (prototype category 1) whose byte +0x65 counts residents. For a dynasty it is its best residence (category 2), kept by gm_AssignBuildingOwner. |
| [Character name table lifecycle](gm-head-icon-table.md) | lifecycle | 4 | 2 | 4 | source | Client only. gm_HeadIconEntries is a heap table of 48-byte name entries with gm_HeadIconCount entries. init_LoadCharacterNames builds it in two passes over the character names file, gm_FreeHeadIconTable releases it. |
| [Citizen creation by flags](sim-create-citizen.md) | sequence | 3 | 7 | 12 | source | Creates a citizen for the simulation. Bit 0 of the flags asks for a child of two random existing citizens, otherwise a parentless person is generated. Bit 1 overrides occupation and worker role of the child. Bit 2, on the clients, also places the new figure in a building. |
| [Citizen reserved for hiring flag](gm-spieler-reserved-flag.md) | flags | 4 | 2 | 6 | source | Bit 0x2000 of the slot flags at +0x1c8 marks a free citizen that has been picked as a candidate worker, so a second search does not offer the same person. The employ command clears it. |
| [Component walk room flag](gm-alloc-gebaeude-room-mode.md) | flags | 4 | 3 | 7 | native | While gm_AllocGebaeude walks the up to 0x40 component words of the building prototype, one local flag records that a room component (object kind 2 or 6) has been seen. Before that, components marked 0x8000 are created directly in the building. After that only rooms are created here, and gm_AllocRaum creates the components that follow each room inside it. |
| [Fallback public building cursor](sim-service-building-cursor.md) | fsm | 4 | 2 | 5 | source | Picks a building for a character to visit. A character with a home building gets that building. Otherwise a global cursor walks the 0x100 building records round robin and returns the next building of prototype category 3, 0x16 or 0xf. |
| [Family number counters](gm-family-id-counters.md) | fsm | 4 | 2 | 10 | source | Two counters hand out family numbers. gm_CurrentHumanFamilyCount numbers the dynasties that own one of the 16 dynasty records (0xac bytes each, reached through gm_GetEntityTableEntry). gm_NextNonHumanFamilyId numbers all other families. gm_KillAllSpieler resets both. |
| [Game clock and season](gm-game-clock.md) | fsm | 2 | 5 | 5 | source | The game clock is a 14-byte block: round counter, hour, minute, second. Adding time carries seconds into minutes, minutes into hours and hours into the round counter. The round counter modulo 4 is the season, and gm_PackGameTime shows the counter as the year 1400 + n with month 1, 4, 7 or 10. |
| [Game world tables lifecycle](gm-world-tables-lifecycle.md) | lifecycle | 2 | 4 | 7 | source | Tracks the four heap tables every spiel.c function depends on: building prototypes (lpGebaeudePROT), building instances (lpGebaeudeINST), object prototypes (lpObjektePROT) and object instances (lpObjekteINST). gm_Open allocates and loads them, the reset functions empty them, gm_CleanupAllEntities frees them. |
| [Gebaeude (building) record lifecycle](gm-gebaeude-lifecycle.md) | lifecycle | 2 | 5 | 14 | native | Life of one record in lpGebaeudeINST (0x100 records of 0xa9 bytes). Byte 0 is the building prototype index and is 0 while the record is free. gm_AllocGebaeude fills a free record, gm_AssignBuildingOwner binds it to a character slot, gm_CleanupBuildingEntity releases it. |
| [gm_AllocGebaeude per type init](gm-alloc-gebaeude-type-init.md) | dispatcher | 4 | 14 | 24 | native | Switch on the building prototype index inside gm_AllocGebaeude. It presets the type specific fields at +0x65..+0x71 and for some types allocates extra data. Prototype index 0x26 is patched after the switch. |
| [gm_AllocGebaeude setup sequence](gm-alloc-gebaeude-sequence.md) | sequence | 3 | 9 | 9 | native | Steps gm_AllocGebaeude runs on a free building record: common defaults, on the clients a name pick, the walk over the prototype's component list, the interior object id, the per type init switch and finally worker limits and starting goods. |
| [gm_AllocObjekt type specific init](gm-alloc-objekt-type-init.md) | dispatcher | 3 | 11 | 18 | native | After the common fields are written and the 0x1f data bytes at +0x1c are zeroed, gm_AllocObjekt switches on the object type id to preset the type data. A final test on the prototype kind zeroes the first data dword for kinds 0x17, 0x20 and 0x25. |
| [gm_AllocRaum room setup](gm-alloc-raum-sequence.md) | sequence | 4 | 7 | 7 | source | Creates one room object (Raum) in a building and fills it: the components that follow the room in the prototype list, the storage slot limits, and for market stalls the product objects. |
| [gm_AllocSpieler creation sequence](gm-alloc-spieler-sequence.md) | sequence | 3 | 12 | 18 | native | Builds a new character in a slot. After the common fields, the path depends on the requested role: a preset citizen, a new dynasty head, a person generated from tables when no parent pair is known, or a child that inherits from mother and father. |
| [gm_AssignBuildingOwner steps](gm-assign-building-owner.md) | sequence | 3 | 8 | 11 | source | Binds a building to an owner and a character slot. It updates the slot's residence pointer, releases the master figure of the building, re-owns the building's carts and, on the clients, updates production settings, cart textures and the ownership pennant. |
| [gm_CleanupBuildingEntity type dispatcher](gm-cleanup-gebaeude-type.md) | dispatcher | 4 | 8 | 11 | source | Releases the type specific heap data of a building, then removes every reference to the building from the character slots, frees its object list and marks the record free. |
| [gm_ff_Objekt filter tag dispatcher](gm-objekt-query-filter-args.md) | dispatcher | 4 | 10 | 18 | source | gm_ff_Objekt reads arg_count tagged arguments from its variable argument list. Each tag byte selects one filter global. Tags 0, 1, 3 and 4 consume one more argument word as the value. |
| [gm_ff_Objekt object query iterator](gm-objekt-query-iterator.md) | fsm | 3 | 5 | 12 | source | One global iterator over object records. gm_ff_Objekt (client twin gm_QueryEntities) resets the filter globals, parses the tagged arguments, stores the start cursor and returns the first match. gm_NextEntityQueryMatch returns each further match. A new start overwrites a running query, so nested queries are not possible. |
| [gm_KillSpieler steps](gm-kill-spieler.md) | sequence | 3 | 9 | 10 | source | What happens when a character dies or is deleted. The first part marks the death and cleans up what the person held. The removeMode argument then decides whether the record stays for the family tree or is erased together with every reference to it. |
| [gm_Open load sequence](gm-open-load-sequence.md) | sequence | 3 | 13 | 17 | source | The fixed steps of gm_Open. Each step either advances or returns a distinct negative code. The step counter is the program position, there is no stored state variable. |
| [Head set portrait icon cache](gm-head-set-icon-cache.md) | fsm | 4 | 3 | 6 | source | Each head set (a character model name such as handwerker_MANN) caches the indexes of up to four portrait icons in head[0..3]. The static tables start every slot at 255. The first lookup searches the head icon table for <base>_HEAD<i>_<kind>_ICON.bmp and stores the hits; a portrait then picks one of the found icons by the character's seed. A set whose first icon is missing stays at 255 and is searched again on every lookup. |
| [Heir takes over (gm_ChangePlayerIdentityImpl)](gm-change-player-identity.md) | sequence | 3 | 12 | 12 | source | Swaps two characters so that the heir continues in the slot, id and role of the old dynasty head. The old head's data moves to the heir's former slot with the heir's id, gets role 9 and is killed with its data kept. |
| [Karren (cart) object setup](gm-alloc-karren-spawn.md) | sequence | 4 | 9 | 9 | native | Case 0x134, 0x135, 0x136 of gm_AllocObjekt. Fixes the owner id, finds the building the cart stands in, allocates the cart's load object and, on the clients, creates the puller character and the cart model in the building's scene. |
| [Market availability refresh (gm_ObjectsAvailble)](gm-market-availability-refresh.md) | sequence | 2 | 8 | 8 | source | Recomputes which of the 85 market slots of the active town are available. A slot is available when some building's production room holds the slot's product, or when it is one of the four ingredients of a product found that way (one level only, ingredients of ingredients are not marked). Missing product objects are then created in the market stalls and the stall counters are refreshed. |
| [Object query traversal stack](gm-objekt-query-traversal.md) | fsm | 4 | 2 | 8 | source | In list mode with tag 6 the iterator walks a tree depth first. It keeps a stack of child list heads in gm_ObjectQueryTraversalStack with the depth in gm_ObjectQueryTraversalDepth. The stack is pushed when a record with children is reached and popped when a sibling list ends. |
| [Objekt (object) record lifecycle](gm-objekt-lifecycle.md) | lifecycle | 2 | 4 | 16 | native | Life of one record in lpObjekteINST (0x5008 records of 0x43 bytes). Objekte are goods, rooms, storage areas, carts and other things that hang in a tree below a building, a character slot or another object. The record's type word is 0 while free. Amount changes go through gm_AddObjekt, gm_SubObjekt and gm_SubObjectNoKill. |
| [Random parent pair search](sim-find-and-match-parents.md) | sequence | 4 | 5 | 11 | source | Picks a mother and a father for a new citizen by trying random slots, up to 16 tries each. A candidate must be alive, adult and of a role below 6, and the more children it already has the less likely it is accepted. The child is then created from the pair. |
| [Spieler (character) slot lifecycle](gm-spieler-slot-lifecycle.md) | lifecycle | 2 | 5 | 14 | native | Life of one of the 0x300 character slots of 0x21c bytes. Spieler here means every person in the game, not only human players. The id word at +0 is 0xffff while the slot is free. The state byte at +2 is the character's role and becomes 0xf when the character is dead but its data is kept for family trees. |
| [World records overview](game-core-overview.md) | dispatcher | 1 | 7 | 12 | source | The records the whole game is built on: the world tables, buildings (Gebaeude), objects (Objekte), characters, the market availability and the game clock. |

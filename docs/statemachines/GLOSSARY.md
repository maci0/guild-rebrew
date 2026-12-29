# Glossary

Generated from [`glossary.json`](glossary.json). Do not edit.

German game terms kept as the code spells them.

| Term | Meaning |
| --- | --- |
| Action on a step | Assignments after `/` updating internal/output values. |
| Action points (AP) | Per-round order budget. |
| Amt, Aemter | Elected public office(s) granting privileges. |
| Amtsbewerbung | Public office application. |
| Bauplatz | Buyable empty plot. |
| Bepflanzung | Planting herbs/other plants on a plot. |
| Beweis | Evidence (collect, forge, blackmail, court). |
| Blutrache | Blood feud turning allies against a target/family. |
| Brauerei | Brewery. |
| Choice state | Eventless state exiting by first true guard. |
| Command packet | World-change message, <=0x99 bytes (byte 0 = handler; local & net). |
| Diebesgilde | Thieves' guild (burglary, kidnapping, beggars). |
| Dispatcher | Routes a code/key to a handler. |
| Domizil, Wohnsitz | Upgradeable dynasty residence with private rooms. |
| Duell | Two-person duel. |
| Dynasty | Player family; heir succeeds on death. |
| Einbruch | Building burglary. |
| Einkauf | Purchase: another owner's shop counter. |
| Entfuehrung | Kidnapping for ransom. |
| Entity | Person slot (`0x300` table: players, AI, family, workers, NPCs). |
| Ereignis | World event in the actions table. |
| Erpressung | Blackmail via evidence. |
| Event | External trigger that can change state (click, tick, command, finished animation). |
| Evidence: native | Read from shipped machine code. |
| Evidence: source | Read from reconstructed C with identical or near-identical machine code. |
| EXACT | Compiles byte-identically to shipped function. |
| Form | Resource-loaded dialog layout. |
| Friedhof | Graveyard business (rented graves, forbidden arts). |
| Game clock | Day hour/minute/second plus round counter. |
| Gebaeude | Building record (type, owner, rooms, condition). |
| Gegenspionage | Counter-espionage search in own house. |
| Geldleihe | Moneylender offering loans. |
| Geliebte | Married character's lover. |
| Gericht, Prozess | Court/trial judging crimes by evidence. |
| GOLD | English Gold (DirectDraw / legacy Direct3D). |
| GoldDETL | German Gold (D3D8). |
| GoldTL | English Gold (D3D8 transform and lighting, T&L; primary native reference). |
| Guard | Bracketed condition; transition fires only if true. |
| Handlung | Action: timed order/event record kept until completion. |
| Hotspot | Clickable named point in a 3D room. |
| HUD | 2D overlay controls (buttons, panels, map, messages). |
| Input | Read-only external value (skill, option, call result). |
| Interior | Building's 3D room. |
| Internal value | Private state kept across steps (counter, phase). |
| Kabinett | Cabinet: residence's private plotting room. |
| Kanone | Building cannon, aimed in its own view. |
| Kerker | Dungeon for serving sentences. |
| Kirche | Church: sermon (`Predigt`), confession (`Beichtstuhl`), indulgence (`Ablass`). |
| Kraeuter | Foraged/grown ingredient herbs. |
| Lager | Building storage room. |
| LOD | Level of detail: simpler mesh for distance. |
| Loesegeld | Kidnapping ransom. |
| Markt, Marktplatz | Market square with dynamic prices. |
| Meister | Master running an owner's workshop. |
| Meisterbrief | Master certificate permitting that trade's workshop. |
| Meisterpruefung | Master craftsman certificate exam. |
| Methode | AI plan (courting, bribing, building, etc.). |
| Mip chain | Downscaled textures for distance. |
| NEAR_MATCHING | >=60% of bytes match; read natively where diffs could affect behavior. |
| Objekt | Object: goods/rooms/storage/furniture/carts in a building/person tree. |
| Output | Value written for external readers (result, flag). |
| Personalbuch | Building worker roster. |
| Privileg | Office/title right (interrogation, raid, etc.). |
| Produktion | Workshop goods production. |
| Raeuberlager | Robber camp outside town. |
| Rathaus | Town hall (offices, laws, council). |
| Raubzug | Robber raid. |
| Razzia | Office-ordered building search. |
| RELOC | Matches except linker-filled addresses. |
| Round | One turn (1 clock day = 1 year; end runs elections, upkeep, aging). |
| Scene context (universe) | Loaded 3D scene (objects, camera, characters) for town or room. |
| Schmiede | Smithy. |
| Sensenmann | Grim reaper walking the town during plague. |
| Server | `server.dll`: shared world and command validation. |
| SIZE_MISMATCH | Size differs; read natively where source cannot be trusted. |
| Soeldnerbuch | Mercenary hiring book. |
| Spieler | Player; any person record (not just human players). |
| Stadtkasse | Town treasury. |
| Stammtisch | Tavern regulars' table (<=4 voting allies). |
| State | Condition held until an event occurs (double outline = final). |
| Steinmetz | Stonemason. |
| Straftat | Recorded crime usable as evidence until expiry. |
| Streife | Guard patrol. |
| STUB | Missing/low-match body; read from native code. |
| Tick | Timer step (unit of waits). |
| Tischlerei | Joinery. |
| Titel | Wealth-gated nobility title unlocking residences/privileges. |
| Transporter | Cart moving goods between buildings and market. |
| Umland | Countryside where robbers ambush carts. |
| Verhoer | Office-ordered interrogation. |
| Wachhof, Wachstube | Guard yard/room for training/equipping guards. |
| Werbung | Courtship; high enough affection leads to marriage. |
| Wirtshaus | Tavern (dice, cards, rumors). |
| Zigeuner | Game term for travelling camp (fortune, homage, curses); kept only to match code/files. |
| Zollamt | Customs office. |
| Zunft | Trade guild with elected master privileges. |

# Glossary

Generated from [`glossary.json`](glossary.json). Do not edit.

German game terms kept as the code spells them.

| Term | Meaning |
| --- | --- |
| Action on a step | The assignments after the slash on an arrow. They change internal or output values when the step is taken. |
| Action points (AP) | The budget a character spends on orders during a round. |
| Amt, Aemter | Public office, public offices. Held by a person after an election and tied to privileges. |
| Amtsbewerbung | Application for a public office. |
| Bauplatz | Building site, an empty plot that can be bought. |
| Bepflanzung | Planting of a plot with herbs or other plants. |
| Beweis | Evidence against a person. It can be collected, forged, used for blackmail or brought to court. |
| Blutrache | Blood feud. A character turns allies against a person or a whole family. |
| Brauerei | Brewery. |
| Choice state | A state that decides at once. It has no event of its own and leaves by the first true guard. |
| Command packet | A message of up to 0x99 bytes that asks for a change of the world. Its first byte selects the handler. Local games use the same packets without a network. |
| Diebesgilde | Thieves' guild. Burglary, kidnapping and beggars start here. |
| Dispatcher | A machine that reads a number or key and passes control to the matching handler. |
| Domizil, Wohnsitz | Residence of a dynasty. It has upgrade levels and private rooms. |
| Duell | Duel between two persons. |
| Dynasty | The family a player leads. When the head dies an heir takes over. |
| Einbruch | Burglary in a building. |
| Einkauf | Purchase. The shop counter of a building of another owner. |
| Entfuehrung | Kidnapping of a person for a ransom. |
| Entity | A character record. The table has 0x300 places and holds human players, computer players, family members, workers and other townspeople. |
| Ereignis | World event, stored in the same table as the actions. |
| Erpressung | Blackmail with collected evidence. |
| Event | Something that happens from outside, such as a click, a tick, a command or a finished animation. It can move the machine to another state. |
| Evidence: native | The steps were read from the machine code of the shipped program. |
| Evidence: source | The steps were read from the reconstructed C source, which compiles to the same or nearly the same machine code. |
| EXACT | The reconstructed C compiles to the same bytes as the shipped function. |
| Form | A dialog layout loaded from the resource files. |
| Friedhof | Graveyard, run as a business with rented graves and forbidden arts. |
| Game clock | Hour, minute and second of the current day plus the round counter. |
| Gebaeude | Building. A record with a type, an owner, rooms and a condition. |
| Gegenspionage | Counter espionage: a search for spies in the own house. |
| Geldleihe | Money lender's house, which gives loans. |
| Geliebte | Lover of a married character. |
| Gericht, Prozess | Court, trial. Judges decide on the evidence for recorded crimes. |
| GOLD | The English Gold edition of the game with the DirectDraw and older Direct3D renderer. |
| GoldDETL | The German Gold edition with the Direct3D 8 renderer. |
| GoldTL | The English Gold edition with the Direct3D 8 renderer (T&L, transform and lighting). Most native reading was done on this edition. |
| Guard | The condition in square brackets on an arrow. The step is taken only when it is true. |
| Handlung | Action. An order or event that takes time and is kept as a record until it ends. |
| Hotspot | A named spot in a 3D room that the player can point at and click. |
| HUD | The controls drawn over the 3D view: buttons, panels, map and messages. |
| Input | A value the machine reads but does not change: a skill, an option, the result of another function. |
| Interior | The 3D room of a building. |
| Internal value | A value the machine keeps for itself between steps, such as a counter or a phase. |
| Kabinett | Cabinet, the private room of the residence where plots are ordered. |
| Kanone | Cannon on a building. The player aims it in its own view. |
| Kerker | Dungeon. Convicted persons sit out their sentence here. |
| Kirche | Church, with sermon (Predigt), confession (Beichtstuhl) and indulgence (Ablass). |
| Kraeuter | Herbs, searched for or grown as ingredients. |
| Lager | Storage room of a building. |
| LOD | Level of detail: a simpler model or coarser mesh for things far away. |
| Loesegeld | Ransom paid for a kidnapped person. |
| Markt, Marktplatz | Market and market square. Goods are bought and sold here at changing prices. |
| Meister | Master. The person who runs a workshop for its owner. |
| Meisterbrief | Master craftsman's certificate. It allows a character to run a workshop of the trade. |
| Meisterpruefung | Exam for the master craftsman's certificate. |
| Methode | One of the plans a computer player can choose, such as courting, bribing or building. |
| Mip chain | Smaller copies of a texture used for distant surfaces. |
| NEAR_MATCHING | At least 60 percent of the bytes agree with the shipped function. Its machine was read from the native code where the difference could change the behavior. |
| Objekt | Object. Goods, rooms, storage places, furniture and carts are all Objekte. They hang in a tree below a building or a person. |
| Output | A value other code reads after the machine wrote it, such as a result code or a flag. |
| Personalbuch | Staff book. The list of the workers of a building. |
| Privileg | A right that comes with an office or a title, such as ordering an interrogation or a raid. |
| Produktion | Production of goods in a workshop. |
| Raeuberlager | Robber camp outside the town. |
| Rathaus | Town hall. Offices, laws and council sessions are handled here. |
| Raubzug | Raid by robbers. |
| Razzia | Search of a building ordered by an office holder. |
| RELOC | The bytes match except for addresses that the linker fills in. |
| Round | One turn of the game, a day on the clock that stands for a year of the characters' lives. Elections, upkeep and ageing happen at the round end. |
| Scene context (universe) | One loaded 3D scene with its own objects, camera and characters. The town and each visited room have one. |
| Schmiede | Smithy. |
| Sensenmann | Grim reaper who walks through the town during a plague. |
| Server | The program module server.dll. It runs the shared world of a game and checks the commands of the clients. |
| SIZE_MISMATCH | The compiled function has another size than the shipped one. Its machine was read from the native code where the source could not be trusted. |
| Soeldnerbuch | Mercenary book. Used to hire fighters. |
| Spieler | German for player. In the code it means any person record, not only the human player. |
| Stadtkasse | Town treasury. |
| Stammtisch | Regulars' table in the tavern, a circle of up to four people who vote together. |
| State | A situation the machine stays in until something happens. Drawn as a rounded shape; the double outline marks an end state. |
| Steinmetz | Stonemason. |
| Straftat | Crime on record. It can be used as evidence until it expires. |
| Streife | Patrol of guards. |
| STUB | The function has no body yet or agrees too little with the shipped one. Its machine was read from the native code. |
| Tick | One step of the game timer. Waiting times in the machines are given in ticks. |
| Tischlerei | Joinery. |
| Titel | Title of nobility. It depends on wealth and opens better residences and privileges. |
| Transporter | Cart that moves goods between buildings and the market. |
| Umland | The land around the town, where robbers wait for carts. |
| Verhoer | Interrogation ordered by an office holder. |
| Wachhof, Wachstube | Guard yard and guard room. Guards train and are equipped here. |
| Werbung | Courtship. It leads to a marriage when the affection is high enough. |
| Wirtshaus | Tavern. Guests play dice and cards here and hear rumours. |
| Zigeuner | Word the game uses for the travelling people whose camp offers fortune telling, homage and curses. The original name is kept here only because the code and files use it. |
| Zollamt | Customs office. |
| Zunft | Guild of a trade. Its elected master has special privileges. |

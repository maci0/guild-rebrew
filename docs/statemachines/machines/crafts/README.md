# crafts: state machines

Generated. Do not edit.

[Atlas](../../README.md) · [Coverage](../../coverage.md)

16 machines, 76 states, 239 transitions. 85 of 85 source files ruled on.

## Hierarchy

- [Crafts overview](crafts-overview.md) (dispatcher, level 1, 7 states)
  - [Alchemist laboratory lifecycle](alchemy-lab-lifecycle.md) (lifecycle, level 2, 2 states)
    - [Alchemist candidate draw](alchemy-candidate-deal.md) (fsm, level 3, 3 states)
    - [Alchemy command dispatcher](alchemy-command-dispatch.md) (dispatcher, level 3, 13 states)
      - [Alchemy essence setter](alchemy-essence-component.md) (dispatcher, level 4, 4 states)
    - [Alchemy recipe slot](alchemy-recipe-slot.md) (fsm, level 3, 3 states)
    - [Hire alchemist command (ahm_ExAllocAlchemist)](alchemy-alloc-alchemist.md) (sequence, level 3, 7 states)
  - [Command packet length by command id](command-payload-size.md) (dispatcher, level 2, 6 states)
  - [Graveyard (Friedhof) plot upkeep pass](graveyard-round-update.md) (sequence, level 2, 5 states)
    - [Grave plot tenancy and condition](graveyard-plot-lifecycle.md) (lifecycle, level 3, 2 states)
      - [Graveyard section activation](graveyard-section-flags.md) (flags, level 4, 4 states)
    - [Grave plot upkeep decision](graveyard-plot-round-update.md) (sequence, level 3, 11 states)
    - [Graveyard upkeep command throttle](graveyard-command-batch.md) (fsm, level 4, 2 states)
  - [Game pause](game-pause-loop.md) (fsm, level 3, 2 states)
  - [Building site vegetation visibility](bauplatz-vegetation-visibility.md) (fsm, level 4, 2 states)
  - [Kerkerplan (dungeon plan) hotspot loop](kerkerplan-hotspot-loop.md) (sequence, level 4, 3 states)

## All machines

| Machine | Kind | Level | States | Transitions | Evidence | Summary |
| --- | --- | ---: | ---: | ---: | --- | --- |
| [Alchemist candidate draw](alchemy-candidate-deal.md) | fsm | 3 | 3 | 9 | source | The game offers three alchemist candidates at a time in ahm_DrawSlots. They are dealt from a shuffled list of player prototypes at the start of a player turn. When the list is used up it is reshuffled with a new seed. The seed is saved so a loaded game rebuilds the same order. |
| [Alchemist laboratory lifecycle](alchemy-lab-lifecycle.md) | lifecycle | 2 | 2 | 8 | source | An alchemist laboratory (building category 0x1e) owns a 0x3c byte record at building+0x65: the id of its alchemist, a skill factor, four essence bytes and six recipe slots. The record is filled when an alchemist is hired and wiped when the alchemist is fired. All alchemy functions first test ahm_CheckFlag, which is true only for a character with flag bit 4 whose home building is such a laboratory with a record. |
| [Alchemy command dispatcher](alchemy-command-dispatch.md) | dispatcher | 3 | 13 | 17 | source | ahm_DispatchCommand executes one alchemy command on the laboratory of the named alchemist. The tag at cfg+0x10 is a four character code that selects one of six handlers. The reply record starts as failed (2) and becomes done (1) when the handler reports a change. |
| [Alchemy essence setter](alchemy-essence-component.md) | dispatcher | 4 | 4 | 6 | source | ahm_ApplyColorComponent stores one of the four essence values of a laboratory. The command carries a component index 0 to 3 and a fraction; the byte written is the fraction times gm_CharacterStatScale. |
| [Alchemy recipe slot](alchemy-recipe-slot.md) | fsm | 3 | 3 | 11 | source | One of the six recipe slots of a laboratory record (8 bytes at +0xc + i*8: recipe object id and a float). The float is the research progress of the recipe from 0.0 to 1.0. A slot is filled when a recipe is learned and emptied when it is dropped or the alchemist is fired. |
| [Building site vegetation visibility](bauplatz-vegetation-visibility.md) | fsm | 4 | 2 | 2 | source | lc_UpdateBuildingVegetation decides whether the decorative vegetation of a building site (Bauplatz) is shown. The plants are hidden as soon as a building stands on the site: the function compares the site's anchor object and every bk_ marker object with the positions of all buildings, using a tolerance of 100 units. |
| [Command packet length by command id](command-payload-size.md) | dispatcher | 2 | 6 | 98 | source | ahm_GetCommandPayloadSize returns the length in bytes of a command packet from its first byte, the command id. The command queue and the network code call it for every packet they enqueue or send. Most ids have a fixed length; four have a length that depends on the packet contents. |
| [Crafts overview](crafts-overview.md) | dispatcher | 1 | 7 | 12 | native | Special crafts and places: the laboratory of the alchemist, the graveyard, planting plots and the helpers that live in the same source files. |
| [Game pause](game-pause-loop.md) | fsm | 3 | 2 | 4 | source | d2_PauseGameLoop freezes the game. It stops the game timer, shows the Pause banner, leaves the world HUD state and runs the frame loop with changed flags until the space key (scancode 0x39) is pressed or the frame loop ends. |
| [Grave plot tenancy and condition](graveyard-plot-lifecycle.md) | lifecycle | 3 | 2 | 11 | native | A grave plot entry of a graveyard (Friedhof, building category 0x1d) has a holder id (+4, -1 for none), a paid-until time (+0xa) and a condition byte (+0xc, 0 to 255). The three slot command handlers in friedhof_logic.c change them: set holder, extend time and update condition. |
| [Grave plot upkeep decision](graveyard-plot-round-update.md) | sequence | 3 | 11 | 17 | native | The per plot part of gv_UpdateGraveyardPlots. A plot without a living holder is released unless bodies lie in it. A held plot decays, may cost the graveyard owner standing when it is in poor condition, and when its rent runs out today the holder renews it, is asked to renew it, or loses it. |
| [Graveyard (Friedhof) plot upkeep pass](graveyard-round-update.md) | sequence | 2 | 5 | 10 | native | gv_UpdateGraveyardPlots runs for a graveyard building from gm_UpdateOwnerBuildings. It visits every valid grave plot, lets its condition decay, settles rent that is due, then tops up the graveyard's occupants and tells a human owner about renewed and neglected plots. |
| [Graveyard section activation](graveyard-section-flags.md) | flags | 4 | 4 | 12 | source | A graveyard record has four section active bytes (+0x18 to +0x1b) for plot types 0 to 3. gv_ActivateSection opens sections 1 to 3. A plot command is only accepted when gv_CheckSlotActive finds the section of its plot type allocated and active. |
| [Graveyard upkeep command throttle](graveyard-command-batch.md) | fsm | 4 | 2 | 5 | native | The upkeep pass counts the commands it sends. Before handling a plot with 0x40 or more commands outstanding it waits until the last sent command has been executed, pumping the command queue itself, and then starts counting again. |
| [Hire alchemist command (ahm_ExAllocAlchemist)](alchemy-alloc-alchemist.md) | sequence | 3 | 7 | 11 | source | ahm_ExAllocAlchemist executes the hire command for an alchemist. It checks the target laboratory, takes a character table entry, fills in a new character, resets the laboratory record and gives the laboratory the alchemist's first recipe. The result is the new character's index, or 0xffff on failure. |
| [Kerkerplan (dungeon plan) hotspot loop](kerkerplan-hotspot-loop.md) | sequence | 4 | 3 | 6 | source | d2_RunKerkerplanHotspot is the modal loop of a building visit that offers the Kerkerplan (dungeon plan) object. Every frame it registers the hotspot text; a click on it opens the Kerkerplan dialog. The loop ends when the frame loop ends. |

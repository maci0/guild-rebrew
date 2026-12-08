/* Historical span declarations; excluded from the current server build.
 * Extern only: this file adds no initialized object, so raw .data
 * stayed where the historical split link put it. Each array is the hole between
 * two named globals, named for the global that follows it.
 */

/* .data */
#include "Develop/DieGildeAddOn/game/game_data.h"


/* .rdata */
/* Import slots. Names with a stdcall decoration are not C
 * identifiers; the marker's metadata name is the symbol. */


/* Historical import descriptors, name table, and exports. Retired postlink copied
 * this span from the reference; the raw link does not emit it. */


/* .bss */


unsigned char _dpad_10027110[488];
unsigned char _dpad_10030eec[1668];
unsigned char _dpad_10031b79[8223];
unsigned char _dpad_11766208[552];

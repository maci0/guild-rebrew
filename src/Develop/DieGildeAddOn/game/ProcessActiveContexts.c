/* clang-format off */
#include "../../game_structs.h"
#include "../../Units/Error/error.h"
#include "../../Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "rebrew_types.h"
#include "rebrew_globals.h"
#include "entity.h"
/* clang-format on */

#pragma intrinsic(memcpy, memset)

/* 0x43-byte node; same layout as LinkedNode in game_structs.h (the remove
 * helpers and gm_FreeObjectListRecursive spell it). This TU only reads the
 * two head fields, so it uses LinkedNode directly. */
#define Record LinkedNode

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
void* gm_FindNextFilteredEntity(void);
unsigned short* gm_StartFilteredEntitySearch(int, ...);

/* Inferred execution-context role/name; original source-unit ownership unresolved. */
extern char* evt_CurrentScript;
extern void evt_RunGfxScript(unsigned char*);
/* ADDRESS: GOLDDETL 0x004241e0 */
/* ADDRESS: GOLDDE 0x0042aef0 */
void ProcessActiveContexts(void)
{
	int i;
	unsigned char* e;
	for (i = 0; i < 0x64c00; i += 0xc98) {
		e = ((unsigned char*) evt_ScriptSlots) + i;
		if (e[0x124] & 1) {
			(*(unsigned char**) &evt_CurrentScript) = e;
			evt_RunGfxScript(e);
		}
	}
	(*(unsigned char**) &evt_CurrentScript) = 0;
}

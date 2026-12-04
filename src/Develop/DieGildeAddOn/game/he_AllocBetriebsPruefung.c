


#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
extern pos14_7f4c00 gm_GameTime;

BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int, int);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
void __cdecl cm_RequestChangeBits(int, int, int, int, int);

/* ADDRESS: GOLDDE 0x0053a010 */
void __cdecl he_AllocBetriebsPruefung(char* e)
{
	BUILDING_RECORD* t;

	t = gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xb0));
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 2, 0);
	if (t != 0) {
		cm_RequestChangeBits(t->entity_id.s32, 0x5a, 2, 0x800, 0);
	}
}

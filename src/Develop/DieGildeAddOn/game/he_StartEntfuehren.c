#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
char* __cdecl gm_LookupEntityRecordById(int);

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;




HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int, ...);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int, int);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDDE 0x0054ee30 */
void __cdecl he_StartEntfuehren(char* o)
{
	char* p;
	char* e;
	char* x;

	for (p = he_StartHandlungSearch(1, 0, 0x3c); p != 0; p = he_fn_Handlung()) {
		if (p != o && (((HE_ACTION_RECORD*) p)->f_b4.s32 == *(int*) (o + 0xb4) ||
		               ((HE_ACTION_RECORD*) p)->f_ac.s32 == *(int*) (o + 0xac))) {
			break;
		}
	}
	e = gm_StartFilteredEntitySearch(1, 1, *(int*) (o + 0xb4));
	if (p != 0 || (e != 0 && ((BUILDING_RECORD*) e)->f_65.s32 != -1)) {
		*(int*) (o + 0x70) = -1;
	}
	x = gm_LookupEntityRecordById(*(int*) (o + 0xac));
	if (x != 0 && x[0x1b1] != 0) {
		*(int*) (o + 0x70) = -1;
	}
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 0, 1);
}

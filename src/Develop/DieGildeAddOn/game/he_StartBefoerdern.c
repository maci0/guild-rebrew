#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
void __cdecl he_FreeAction(char*);

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;




HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int, ...);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
void __cdecl cm_RequestChangeBits(int, int, int, int, int);

/* ADDRESS: GOLDDE 0x0054c3b0 */
void __cdecl he_StartBefoerdern(char* o)
{
	char* p;
	char* e;

	for (p = he_StartHandlungSearch(1, 0, 0x32); p != 0; p = he_fn_Handlung()) {
		if (p != o && ((HE_ACTION_RECORD*) o)->f_ac.s32 == ((HE_ACTION_RECORD*) p)->f_ac.s32) {
			he_FreeAction(o);
			return;
		}
	}
	((HE_ACTION_RECORD*) o)->f_b0 = -1;
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 0, 1);
	e = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) o)->f_ac.s32);
	if (e == 0) {
		he_FreeAction(o);
		return;
	}
	if (o[0x78] & 2) {
		cm_RequestChangeBits(((ENTITY_SLOT*) e)->entity_id.s32, 0x1cc, 4, 0x1000000, 0);
	}
}

#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int a, int b, int c);
void* __cdecl gm_QueryEntities(int a, int b, int c, int d, int e);
void* __cdecl gm_LookupEntityRecordById(int id);
void __cdecl he_AssignActionSlot(int a, int b, int c, void* d);
void __cdecl he_FreeAction(void* p);
void __cdecl gm_AddTime(void* p, int a, int b, int c);

extern pos14_7f4c00 gm_GameTime;

/* ADDRESS: GOLDTL 0x00579690 */
/* ADDRESS: GOLDDE 0x0055f4f0 */
void __cdecl he_StartRohstoffsuchen(char* event)
{
	void* h;
	ENTITY_SLOT* q;
	int obj;
	int found;
	int i;
	int* p;

	found = 0;
	obj = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->f_10);
	h = gm_QueryEntities(((BUILDING_RECORD*) obj)->f_5d.s32, 2, found, 0xfd, 6);
	p = (int*) (event + 0x8c);
	for (i = 4; i != 0; i--) {
		q = gm_LookupEntityRecordById(*p);
		if (q != 0) {
			found++;
			he_AssignActionSlot(obj, (int) h, q->entity_index.u16, event);
		}
		p++;
	}
	if (found == 0) {
		he_FreeAction(event);
		return;
	}
	((HE_ACTION_RECORD*) event)->f_b0 = 0;
	*(pos14_7f4c00*) (event + 0xb8) = gm_GameTime;
	((HE_ACTION_RECORD*) event)->f_b4.s32 = 0x168;
	*(pos14_7f4c00*) (event + 0x52) = gm_GameTime;
	((HE_ACTION_RECORD*) event)->f_70 = 0;
	gm_AddTime(event + 0x52, 0, 5, 0);
}

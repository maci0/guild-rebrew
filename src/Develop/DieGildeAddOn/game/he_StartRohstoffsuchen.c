#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
int __cdecl gm_StartFilteredEntitySearch(int a, int b, int c);
void* __cdecl gm_QueryEntities(int a, int b, int c, int d, int e);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int id);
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
	obj = gm_StartFilteredEntitySearch(1, 1, *(int*) (event + 0x10));
	h = gm_QueryEntities(*(int*) (obj + 0x5d), 2, found, 0xfd, 6);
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
	*(int*) (event + 0xb0) = 0;
	*(pos14_7f4c00*) (event + 0xb8) = gm_GameTime;
	*(int*) (event + 0xb4) = 0x168;
	*(pos14_7f4c00*) (event + 0x52) = gm_GameTime;
	*(int*) (event + 0x70) = 0;
	gm_AddTime(event + 0x52, 0, 5, 0);
}

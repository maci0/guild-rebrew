


#include "Develop/DieGildeAddOn/game/entity_slot.h"
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl evt_FindScriptById(int);
void __cdecl evt_RequestScriptExit(int);

/* ADDRESS: GOLDDE 0x004ba350 */
int __cdecl cm_ExStopEntityScript(char* request, char* response)
{
	ENTITY_SLOT* entity;
	char* q;
	int v;

	entity = gm_LookupEntityRecordById(*(int*) (request + 0x10));
	if (entity == 0) {
		return 1;
	}
	q = entity->f_184.p;
	if (q != 0) {
		v = *(int*) (q + 0x28);
		if (v != -1) {
			evt_RequestScriptExit(evt_FindScriptById(v));
		}
	}
	if (response != 0) {
		response[0] = 1;
		response[1] = 0;
		*(int*) (response + 6) = 0;
	}
	return 0;
}

#include "Develop/DieGildeAddOn/command/command_internal.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
int evt_FindScriptById(int);
void evt_RequestScriptExit(int);

/* ADDRESS: GOLD 0x004cbff0 */
/* ADDRESS: GOLDTL 0x004ccb70 */
/* ADDRESS: GOLDDETL 0x004ba350 */
/* ADDRESS: GOLDDE 0x004cbff0 */
int cm_ExStopEntityScript(char* request, char* response)
{
	ENTITY_SLOT* entity;
	char* q;
	int v;

	entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) (request + 0x10));
	if (entity == 0) {
		return 1;
	}
	q = entity->character_instance.p;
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

#include "Develop/DieGildeAddOn/game/entity_slot.h"
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
float __cdecl gm_GetEntityHealth(char*);
float __cdecl gm_ApplyEntityHealthDelta(unsigned short, int);


/* ADDRESS: GOLD 0x004b05e0 */
/* ADDRESS: GOLDTL 0x004b0720 */
/* ADDRESS: GOLDDE 0x0049ea40 */
int __cdecl hst_HandleKillPlayer(char* record, int index)
{
	char* p;

	if (record != 0 && index < 8) {
		p = gm_LookupEntityRecordById(*(int*) (record + index * 8 + 4));
		if (p != 0) {
			gm_ApplyEntityHealthDelta(((ENTITY_SLOT*) p)->entity_index.s16, -(gm_GetEntityHealth(p) + 1.0f));
			return 1;
		}
	}
	return 0;
}

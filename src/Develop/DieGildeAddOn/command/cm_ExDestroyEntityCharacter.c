#include "Develop/DieGildeAddOn/game/entity_slot.h"
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
void __cdecl ch_DestroyCharacter(char*);


/* ADDRESS: GOLD 0x004cc920 */
/* ADDRESS: GOLDTL 0x004cd4a0 */
/* ADDRESS: GOLDDE 0x004bac80 */
int __cdecl cm_ExDestroyEntityCharacter(char* packet, char* reply)
{
	ENTITY_SLOT* e;

	if (reply != 0) {
		reply[0] = 2;
		reply[1] = 0;
		*(int*) (reply + 6) = 0;
	}
	e = gm_LookupEntityRecordById(*(int*) (packet + 0x10));
	if (e != 0 && e->f_184.p != 0) {
		ch_DestroyCharacter(e->f_184.p);
		e->f_184.p = 0;
		if (reply != 0)
			reply[0] = 1;
		return 0;
	}
	return 1;
}

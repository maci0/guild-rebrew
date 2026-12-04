


#include "Develop/DieGildeAddOn/game/entity_slot.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);

/* ADDRESS: GOLDDE 0x004bae00 */
int __cdecl cm_ExModifyHealth(char* cmd, char* result)
{
	ENTITY_SLOT* e;
	int v;

	e = gm_LookupEntityRecordById(*(int*) (cmd + 0x10));
	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	if (e == 0)
		return 1;
	v = *(int*) (cmd + 0x14) + e->f_194.s32;
	e->f_194.s32 = MIN(MAX(v, 0), 0x32);
	if (result != 0)
		result[0] = 1;
	return 0;
}

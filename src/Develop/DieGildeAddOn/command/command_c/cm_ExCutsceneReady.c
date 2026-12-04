#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/cutscene_record.h"
void* __cdecl cm_ChkCutsceneReady(void* p);
CUTSCENE_RECORD* __cdecl cut_FindCutsceneById(int id);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int id);

/* Attach counterpart of 0x004cd500: rejects an already attached command, marks
 * the result as failure, then links the fresh record into up to 16 entities and
 * reports success into the result packet. */
/* ADDRESS: GOLD 0x004cca10 */
/* ADDRESS: GOLDTL 0x004cd590 */
/* ADDRESS: GOLDDE 0x004bad70 */
int __cdecl cm_ExCutsceneReady(int* a, unsigned char* result)
{
	CUTSCENE_RECORD* rec;
	ENTITY_SLOT* e;
	int i;

	if (cm_ChkCutsceneReady(a) != 0) {
		if (result != 0) {
			result[0] = 2;
		}
		return 1;
	}
	if (result != 0) {
		result[0] = 2;
	}
	rec = cut_FindCutsceneById(*(int*) ((char*) a + 0x10));
	if (rec != 0) {
		rec->f_28 = 1;
	}
	for (i = 0; i < 16; i++) {
		e = gm_LookupEntityRecordById(*(int*) ((char*) a + 0x14 + i * 4));
		if (e != 0) {
			e->cutscene_id = *(int*) ((char*) a + 0x10);
		}
	}
	if (result != 0) {
		result[0] = 1;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}

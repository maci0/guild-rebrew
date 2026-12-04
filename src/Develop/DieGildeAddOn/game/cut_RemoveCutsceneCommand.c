#include "Develop/DieGildeAddOn/game/entity_slot.h"
void* __cdecl cut_FindCutsceneById(int id);
#include "Develop/DieGildeAddOn/game/cutscene.h"
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int id);

/* Releases the record behind the command's 0x10 field: clears the back-pointer
 * 0x20c of every entity named in the 0x34 count table, then tears the record
 * down and reports success into the result packet. */
/* ADDRESS: GOLDTL 0x004cd500 */
/* ADDRESS: GOLDDE 0x004bace0 */
int __cdecl cut_RemoveCutsceneCommand(int* cmd, unsigned char* result)
{
	unsigned char* rec;
	int h;
	ENTITY_SLOT* p;
	int i;

	rec = (unsigned char*) cut_FindCutsceneById(*(int*) ((char*) cmd + 0x10));
	if (rec == 0) {
		return 1;
	}
	for (i = 0; i < (int) rec[0x30]; i++) {
		h = *(int*) (rec + 0x34 + i * 4);
		if (h != -1) {
			p = gm_LookupEntityRecordById(h);
			if (p != 0 && p->cutscene_id == *(int*) rec) {
				p->cutscene_id = -1;
			}
		}
	}
	cut_FreeCutscene(*(int*) ((char*) cmd + 0x10));
	if (result != 0) {
		result[0] = 1;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}

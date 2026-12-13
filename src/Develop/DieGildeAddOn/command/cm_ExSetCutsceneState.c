


#include "Develop/DieGildeAddOn/game/cutscene_record.h"
CUTSCENE_RECORD* cut_FindCutsceneById(int);

/* ADDRESS: GOLD 0x004cd130 */
/* ADDRESS: GOLDTL 0x004cdcb0 */
/* ADDRESS: GOLDDE 0x004bb490 */
int cm_ExSetCutsceneState(char* request, char* result)
{
	CUTSCENE_RECORD* p;

	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	p = cut_FindCutsceneById(*(int*) (request + 0x10));
	if (p == 0) {
		return 1;
	}
	p->f_c = *(int*) (request + 0x14);
	if (result != 0) {
		*result = 1;
	}
	return 0;
}

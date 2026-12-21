#include "Develop/DieGildeAddOn/game/cutscene_record.h"
CUTSCENE_RECORD* cut_FindCutsceneById(int);

/* ADDRESS: GOLD 0x004cd130 */
/* ADDRESS: GOLDTL 0x004cdcb0 */
/* ADDRESS: GOLDDETL 0x004bb490 */
/* ADDRESS: GOLDDE 0x004cd130 */
int cm_ExSetCutsceneState(char* request, char* result)
{
	CUTSCENE_RECORD* cutscene_record;

	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	cutscene_record = cut_FindCutsceneById(*(int*) (request + 0x10));
	if (cutscene_record == 0) {
		return 1;
	}
	cutscene_record->f_c = *(int*) (request + 0x14);
	if (result != 0) {
		*result = 1;
	}
	return 0;
}

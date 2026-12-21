#include "Develop/DieGildeAddOn/command/cm_cutscene_participant_cmd.h"
#include "Develop/DieGildeAddOn/game/cutscene.h"
char* cut_FindCutsceneById(int);

/* ADDRESS: GOLD 0x004c9400 */
/* ADDRESS: GOLDTL 0x004c9fa0 */
/* ADDRESS: GOLDDETL 0x004b7780 */
/* ADDRESS: GOLDDE 0x004c9400 */
int cm_ExRemoveCutsceneParticipant(CM_CUTSCENE_PARTICIPANT_CMD* request, char* output)
{
	if (cut_FindCutsceneById(request->cutscene_id) == 0) {
		return 1;
	}
	if (cut_RemoveParticipant(request->cutscene_id, request->participant_id) == 0) {
		return 1;
	}
	if (output != 0) {
		*output = 1;
	}
	return 0;
}

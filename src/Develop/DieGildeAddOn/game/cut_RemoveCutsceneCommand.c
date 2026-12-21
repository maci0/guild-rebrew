#include "Develop/DieGildeAddOn/game/entity_slot.h"
void* cut_FindCutsceneById(int id);
#include "Develop/DieGildeAddOn/game/cutscene.h"
ENTITY_SLOT* gm_LookupEntityRecordById(int id);

/* Releases the record behind the command's 0x10 field: clears the back-pointer
 * 0x20c of every entity named in the 0x34 count table, then tears the record
 * down and reports success into the result packet. */
/* ADDRESS: GOLDTL 0x004cd500 */
/* ADDRESS: GOLDDETL 0x004bace0 */
/* ADDRESS: GOLDDE 0x004cc980 */
int cut_RemoveCutsceneCommand(int* command, unsigned char* result)
{
	unsigned char* cutscene;
	int participant_id;
	ENTITY_SLOT* participant;
	int participant_index;

	cutscene = cut_FindCutsceneById(*(int*) ((char*) command + 0x10));
	if (cutscene == 0) {
		return 1;
	}
	for (participant_index = 0; participant_index < (int) cutscene[0x30]; participant_index++) {
		participant_id = *(int*) (cutscene + 0x34 + participant_index * 4);
		if (participant_id != -1) {
			participant = gm_LookupEntityRecordById(participant_id);
			if (participant != 0 && participant->cutscene_id == *(int*) cutscene) {
				participant->cutscene_id = -1;
			}
		}
	}
	cut_FreeCutscene(*(int*) ((char*) command + 0x10));
	if (result != 0) {
		result[0] = 1;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}

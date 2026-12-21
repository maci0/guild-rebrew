/* SIZE 0x114 */
typedef struct CUTSCENE_SLOT_RECORD {
	int cutscene_id;
	char pad4[4];
	char type;
	char pad9[3];
	int field0c;
	char pad10[4];
	int field14;
	char saved_game_time[0xe];
	char field26;
	char pad27[9];
	char participant_count;
	char pad31[3];
	int participant_entity_ids[16];
	char field74;
	char pad75[7];
	char field7c[0x98];
} CUTSCENE_SLOT_RECORD;

#include "Develop/DieGildeAddOn/game/game_data.h"

unsigned int vfs_fwrite(void* p, int size, int n, int f);

/* ADDRESS: GOLDDETL 0x0050a590 */
/* ADDRESS: GOLDDE 0x0051c2f0 */
int ls_SaveCutscenes(int saveStream)
{
	int activeCutsceneCount;
	int cutsceneIndex;
	CUTSCENE_SLOT_RECORD* cutsceneRecord;

	activeCutsceneCount = 0;
	for (cutsceneIndex = 0; cutsceneIndex < 96; cutsceneIndex++) {
		if (((CUTSCENE_SLOT_RECORD*) cut_Cutscenes)[cutsceneIndex].cutscene_id != -1) {
			activeCutsceneCount++;
		}
	}
	if (vfs_fwrite(&activeCutsceneCount, 4, 1, saveStream) <= 0) {
		return 0;
	}
	for (cutsceneIndex = 0; cutsceneIndex < 96; cutsceneIndex++) {
		cutsceneRecord = &((CUTSCENE_SLOT_RECORD*) cut_Cutscenes)[cutsceneIndex];
		if (cutsceneRecord->cutscene_id == -1) {
			continue;
		}
		if (vfs_fwrite(&cutsceneRecord->cutscene_id, 4, 1, saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&cutsceneRecord->type, 1, 1, saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&cutsceneRecord->field14, 4, 1, saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&cutsceneRecord->field26, 1, 1, saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&cutsceneRecord->participant_count, 1, 1, saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(cutsceneRecord->participant_entity_ids, 4, 0x10, saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&cutsceneRecord->field74, 1, 1, saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(cutsceneRecord->field7c, 0x98, 1, saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(cutsceneRecord->saved_game_time, 0xe, 1, saveStream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(&cutsceneRecord->field0c, 4, 1, saveStream) <= 0) {
			return 0;
		}
	}
	return 1;
}

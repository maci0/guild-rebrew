#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/client_types.h"

#include <string.h>

extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/game_data.h"

void gm_AddTime(void*, int, int, int);

typedef struct CUTSCENE_SLOT_RECORD {
	char pad0[0x14];
	int field14;
	char saved_game_time[0xe];
	char pad26[1];
	char pad27[0x9];
	char participant_count;
	char pad31[3];
	int participant_entity_ids[0x10];
	char field74;
	char pad75[0x7];
	char field7c[0x98];
} CUTSCENE_SLOT_RECORD;

/* Reads the 0x114-byte slot records of the table at g_9a9660 from a save
 * stream. Records written by version 0x1003f and later carry a timestamp;
 * older ones reuse g_7f4c00. */
/* ADDRESS: GOLD 0x00520030 */
/* ADDRESS: GOLDTL 0x00524fc0 */
/* ADDRESS: GOLDDETL 0x0050e290 */
/* ADDRESS: GOLDDE 0x00520000 */
int ls_LoadCutscenes(void* saveStream)
{
	char legacyStateBuffer[0x1000];
	CUTSCENE_SLOT_RECORD* cutsceneRecord;
	int savedCutsceneCount;
	int cutsceneIndex;
	int participantIndex;

	if (!ls_ReadVfsDataChecked(&savedCutsceneCount, 4, 1, saveStream)) {
		return 0;
	}
	cutsceneIndex = 0;
	if (savedCutsceneCount <= 0) {
		return 1;
	}
	cutsceneRecord = (CUTSCENE_SLOT_RECORD*) cut_Cutscenes;
	for (; cutsceneIndex < savedCutsceneCount; cutsceneIndex++, cutsceneRecord++) {
		if (!ls_ReadVfsDataChecked(&cutsceneRecord->pad0[0], 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&cutsceneRecord->pad0[8], 1, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&cutsceneRecord->field14, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&cutsceneRecord->pad26[0], 1, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&cutsceneRecord->participant_count, 1, 1, saveStream)) {
			return 0;
		}
		if (ls_FileVersion >= 0x10059) {
			if (!ls_ReadVfsDataChecked(&cutsceneRecord->participant_entity_ids[0], 4, 0x10, saveStream)) {
				return 0;
			}
		}
		else {
			if (!ls_ReadVfsDataChecked(legacyStateBuffer, 0x40, 0x10, saveStream)) {
				return 0;
			}
			for (participantIndex = 0; participantIndex < 16; participantIndex++) {
				cutsceneRecord->participant_entity_ids[participantIndex] = ((int*) legacyStateBuffer)[participantIndex];
			}
		}
		if (!ls_ReadVfsDataChecked(&cutsceneRecord->field74, 1, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&cutsceneRecord->field7c[0], 0x98, 1, saveStream)) {
			return 0;
		}
		if (ls_FileVersion >= 0x1003f) {
			if (!ls_ReadVfsDataChecked(&cutsceneRecord->saved_game_time[0], 0xe, 1, saveStream)) {
				return 0;
			}
		}
		else {
			*(pos14_7f4c00*) (&cutsceneRecord->saved_game_time[0]) = gm_GameTime;
			gm_AddTime(&cutsceneRecord->saved_game_time[0], cutsceneIndex + 1, 0, 0);
		}
		if (ls_FileVersion >= 0x10040) {
			if (!ls_ReadVfsDataChecked(&cutsceneRecord->pad0[0xc], 4, 1, saveStream)) {
				return 0;
			}
		}
		else {
			*(int*) (&cutsceneRecord->pad0[0xc]) = -1;
		}
	}
	return 1;
}

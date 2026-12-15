#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/client_types.h"

#include <string.h>

extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/game_data.h"

void gm_AddTime(void*, int, int, int);

typedef struct CUTSCENE_LOAD_SLOT {
	char pad0[0x14];
	int field14;
	char saved_game_time[0xe];
	char pad26[1];
	char pad27[0x9];
	char field30;
	char pad31[3];
	int field34[0x10];
	char field74;
	char pad75[0x7];
	char field7c[0x98];
} CUTSCENE_LOAD_SLOT;

/* Reads the 0x114-byte slot records of the table at g_9a9660 from a save
 * stream. Records written by version 0x1003f and later carry a timestamp;
 * older ones reuse g_7f4c00. */
/* ADDRESS: GOLD 0x00520030 */
/* ADDRESS: GOLDTL 0x00524fc0 */
/* ADDRESS: GOLDDE 0x0050e290 */
int ls_LoadCutscenes(void* fp)
{
	char legacyStateBuffer[0x1000];
	CUTSCENE_LOAD_SLOT* slotRecord;
	int slotCount;
	int slotIndex;
	int stateIndex;

	if (!ls_ReadVfsDataChecked(&slotCount, 4, 1, fp)) {
		return 0;
	}
	slotIndex = 0;
	if (slotCount <= 0) {
		return 1;
	}
	slotRecord = (CUTSCENE_LOAD_SLOT*) cut_Cutscenes;
	for (; slotIndex < slotCount; slotIndex++, slotRecord++) {
		if (!ls_ReadVfsDataChecked(&slotRecord->pad0[0], 4, 1, fp)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&slotRecord->pad0[8], 1, 1, fp)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&slotRecord->field14, 4, 1, fp)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&slotRecord->pad26[0], 1, 1, fp)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&slotRecord->field30, 1, 1, fp)) {
			return 0;
		}
		if (ls_SaveVersion >= 0x10059) {
			if (!ls_ReadVfsDataChecked(&slotRecord->field34[0], 4, 0x10, fp)) {
				return 0;
			}
		}
		else {
			if (!ls_ReadVfsDataChecked(legacyStateBuffer, 0x40, 0x10, fp)) {
				return 0;
			}
			for (stateIndex = 0; stateIndex < 16; stateIndex++) {
				slotRecord->field34[stateIndex] = ((int*) legacyStateBuffer)[stateIndex];
			}
		}
		if (!ls_ReadVfsDataChecked(&slotRecord->field74, 1, 1, fp)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&slotRecord->field7c[0], 0x98, 1, fp)) {
			return 0;
		}
		if (ls_SaveVersion >= 0x1003f) {
			if (!ls_ReadVfsDataChecked(&slotRecord->saved_game_time[0], 0xe, 1, fp)) {
				return 0;
			}
		}
		else {
			*(pos14_7f4c00*) (&slotRecord->saved_game_time[0]) = gm_GameTime;
			gm_AddTime(&slotRecord->saved_game_time[0], slotIndex + 1, 0, 0);
		}
		if (ls_SaveVersion >= 0x10040) {
			if (!ls_ReadVfsDataChecked(&slotRecord->pad0[0xc], 4, 1, fp)) {
				return 0;
			}
		}
		else {
			*(int*) (&slotRecord->pad0[0xc]) = -1;
		}
	}
	return 1;
}

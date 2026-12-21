/* SIZE 0x8 */
typedef struct {
	int entity_id;
	int context_index;
} Pair;

/* SIZE 0x44 */
typedef struct {
	int enabled;
	Pair pairs[8];
} Group;

extern char hst_HistoryTextActive;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"

/* ADDRESS: GOLD 0x00520230 */
/* ADDRESS: GOLDTL 0x005251c0 */
/* ADDRESS: GOLDDETL 0x0050e490 */
/* ADDRESS: GOLDDE 0x00520200 */
int ls_LoadHistoryState(void* file)
{
	int savedRelativeOffset;
	int entryIndex;
	int pairIndex;

	if (!ls_ReadVfsDataChecked(&(*(unsigned char*) &hst_HistoryTextActive), 1, 1, file)) {
		return 0;
	}
	hst_LoadHistoryText();
	if (!ls_ReadVfsDataChecked(&savedRelativeOffset, 4, 1, file)) {
		return 0;
	}
	hst_HistoryTextCursor = hst_HistoryTextBase + savedRelativeOffset;
	if (!ls_ReadVfsDataChecked(&savedRelativeOffset, 4, 1, file)) {
		return 0;
	}
	hst_DueEventReadOffset = hst_DueEventStartOffset + savedRelativeOffset;
	for (entryIndex = 0; entryIndex < 16; entryIndex++) {
		if (!ls_ReadVfsDataChecked(&((unsigned char*) hst_EventHistoryFlags)[entryIndex], 1, 1, file)) {
			return 0;
		}
	}
	for (entryIndex = 0; entryIndex < 4; entryIndex++) {
		if (!ls_ReadVfsDataChecked(&((Group*) hst_HistoryGroups)[entryIndex].enabled, 4, 1, file)) {
			return 0;
		}
		for (pairIndex = 0; pairIndex < 8; pairIndex++) {
			if (!ls_ReadVfsDataChecked(
					&((Group*) hst_HistoryGroups)[entryIndex].pairs[pairIndex].entity_id,
					4,
					1,
					file
				)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(
					&((Group*) hst_HistoryGroups)[entryIndex].pairs[pairIndex].context_index,
					4,
					1,
					file
				)) {
				return 0;
			}
		}
	}
	return 1;
}

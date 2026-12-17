typedef struct {
	int entity_id;
	int context_index;
} pair8;
/* SIZE 0x8 */

typedef struct {
	int enabled;
	pair8 slot[8];
} rec44;
/* SIZE 0x44 */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/vfs.h"
extern char str_historie_text_H_s[];
extern int hst_DueEventEndOffset;

int sprintf(char*, char*, ...);

/* ADDRESS: GOLDDETL 0x004a02a0 */
void hst_ResetHistoryState(void)
{
	char buf[0x40];
	int i;
	int j;

	for (i = 0; i < 4; i++) {
		((rec44*) hst_HistoryGroups)[i].enabled = 1;
		for (j = 0; j < 4; j++) {
			((rec44*) hst_HistoryGroups)[i].slot[j].entity_id = -1;
			((rec44*) hst_HistoryGroups)[i].slot[j].context_index = 0xffff;
		}
	}
	sprintf(buf, str_historie_text_H_s, gm_TownTable + gm_ActiveTownIndex * 0x2f4);
	txt_ReleaseTextBank(buf);
	hst_HistoryTextBase = -1;
	hst_HistoryTextSize = -1;
	hst_HistoryTextCursor = -1;
	hst_DueEventStartOffset = -1;
	hst_DueEventEndOffset = -1;
	hst_DueEventReadOffset = -1;
}

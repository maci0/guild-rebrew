typedef struct {
	int a;
	int b;
} pair8;
// SIZE 0x8

typedef struct {
	int flag;
	pair8 slot[8];
} rec44;
// SIZE 0x44

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/vfs.h"
extern char str_historie_text_H_s[];
extern int hst_HistoryTextSize;
extern int hst_DueEventEndOffset;

int __cdecl sprintf(char*, char*, ...);

/* ADDRESS: GOLDDE 0x004a02a0 */
void __cdecl hst_ResetHistoryState(void)
{
	char buf[0x40];
	int i;
	int j;

	for (i = 0; i < 4; i++) {
		((rec44*)hst_HistoryGroups)[i].flag = 1;
		for (j = 0; j < 4; j++) {
			((rec44*)hst_HistoryGroups)[i].slot[j].a = -1;
			((rec44*)hst_HistoryGroups)[i].slot[j].b = 0xffff;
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

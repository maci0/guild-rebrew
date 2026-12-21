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

unsigned int vfs_fwrite(void* p, int size, int n, void* file);

/* ADDRESS: GOLDDETL 0x0050a6f0 */
/* ADDRESS: GOLDDE 0x0051c450 */
int ls_SaveHistoryState(void* file)
{
	int v;
	int i;
	int k;

	if (vfs_fwrite(&(*(unsigned char*) &hst_HistoryTextActive), 1, 1, file) <= 0) {
		return 0;
	}
	v = hst_HistoryTextCursor - hst_HistoryTextBase;
	if (vfs_fwrite(&v, 4, 1, file) <= 0) {
		return 0;
	}
	v = hst_DueEventReadOffset - hst_DueEventStartOffset;
	if (vfs_fwrite(&v, 4, 1, file) <= 0) {
		return 0;
	}
	for (i = 0; i < 16; i++) {
		if (vfs_fwrite(&((unsigned char*) hst_EventHistoryFlags)[i], 1, 1, file) <= 0) {
			return 0;
		}
	}
	for (i = 0; i < 4; i++) {
		if (vfs_fwrite(&((Group*) hst_HistoryGroups)[i].enabled, 4, 1, file) <= 0) {
			return 0;
		}
		for (k = 0; k < 8; k++) {
			if (vfs_fwrite(&((Group*) hst_HistoryGroups)[i].pairs[k].entity_id, 4, 1, file) <= 0) {
				return 0;
			}
			if (vfs_fwrite(&((Group*) hst_HistoryGroups)[i].pairs[k].context_index, 4, 1, file) <= 0) {
				return 0;
			}
		}
	}
	return 1;
}

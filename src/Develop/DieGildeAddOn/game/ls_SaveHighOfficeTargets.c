/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

unsigned int vfs_fwrite(void*, int, int, void*);

/* ADDRESS: GOLDDETL 0x0049bf80 */
/* ADDRESS: GOLDDE 0x004adb20 */
int ls_SaveHighOfficeTargets(void* stream)
{
	if (!(vfs_fwrite(&gm_CurrentHistoricalOfficeId, 4, 1, stream) > 0)) {
		return 0;
	}
	if (!(vfs_fwrite(&gm_NextHistoricalOfficeId, 4, 1, stream) > 0)) {
		return 0;
	}
	if (!(vfs_fwrite(&gm_CurrentHistoricalRulerId, 4, 1, stream) > 0)) {
		return 0;
	}
	if (!(vfs_fwrite(&gm_NextHistoricalRulerId, 4, 1, stream) > 0)) {
		return 0;
	}
	return vfs_fwrite(&amt_SelectedSpecialOfficeIdx, 4, 1, stream) > 0;
}

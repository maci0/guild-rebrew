


#include "Develop/DieGildeAddOn/game/game_data.h"

unsigned int __cdecl vfs_fwrite(void*, int, int, void*);

/* ADDRESS: GOLDDE 0x0049bf80 */
int __cdecl ls_SaveHighOfficeTargets(void* stream)
{
	if (!(vfs_fwrite(&gm_CurrentHistoricalOfficeId, 4, 1, stream) > 0))
		return 0;
	if (!(vfs_fwrite(&gm_NextHistoricalOfficeId, 4, 1, stream) > 0))
		return 0;
	if (!(vfs_fwrite(&gm_CurrentHistoricalRulerId, 4, 1, stream) > 0))
		return 0;
	if (!(vfs_fwrite(&gm_NextHistoricalRulerId, 4, 1, stream) > 0))
		return 0;
	return vfs_fwrite(&amt_SelectedSpecialOfficeIdx, 4, 1, stream) > 0;
}

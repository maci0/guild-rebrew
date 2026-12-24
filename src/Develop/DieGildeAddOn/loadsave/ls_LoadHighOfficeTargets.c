#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"

/* ADDRESS: GOLD 0x004ada80 */
/* ADDRESS: GOLDTL 0x004adba0 */
/* ADDRESS: GOLDDETL 0x0049bee0 */
/* ADDRESS: GOLDDE 0x004ada80 */
int ls_LoadHighOfficeTargets(void* saveStream, int version)
{
	(void) version;
	if (!ls_ReadVfsDataChecked(&gm_CurrentHistoricalOfficeId, 4, 1, saveStream)) {
		amt_SelectedSpecialOfficeIdx = gm_NextHistoricalRulerId = gm_NextHistoricalOfficeId =
			gm_CurrentHistoricalRulerId = gm_CurrentHistoricalOfficeId = -1;
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&gm_NextHistoricalOfficeId, 4, 1, saveStream)) {
		amt_SelectedSpecialOfficeIdx = gm_NextHistoricalRulerId = gm_NextHistoricalOfficeId =
			gm_CurrentHistoricalRulerId = gm_CurrentHistoricalOfficeId = -1;
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&gm_CurrentHistoricalRulerId, 4, 1, saveStream)) {
		amt_SelectedSpecialOfficeIdx = gm_NextHistoricalRulerId = gm_NextHistoricalOfficeId =
			gm_CurrentHistoricalRulerId = gm_CurrentHistoricalOfficeId = -1;
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&gm_NextHistoricalRulerId, 4, 1, saveStream)) {
		amt_SelectedSpecialOfficeIdx = gm_NextHistoricalRulerId = gm_NextHistoricalOfficeId =
			gm_CurrentHistoricalRulerId = gm_CurrentHistoricalOfficeId = -1;
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&amt_SelectedSpecialOfficeIdx, 4, 1, saveStream)) {
		amt_SelectedSpecialOfficeIdx = gm_NextHistoricalRulerId = gm_NextHistoricalOfficeId =
			gm_CurrentHistoricalRulerId = gm_CurrentHistoricalOfficeId = -1;
		return 0;
	}
	return 1;
}

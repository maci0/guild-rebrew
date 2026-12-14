#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"

/* ADDRESS: GOLDDE 0x0049bee0 */
int ls_LoadHighOfficeTargets(void* stream)
{
	if (!ls_ReadVfsDataChecked(&gm_CurrentHistoricalOfficeId, 4, 1, stream)) {
		amt_SelectedSpecialOfficeIdx = gm_NextHistoricalRulerId = gm_NextHistoricalOfficeId =
			gm_CurrentHistoricalRulerId = gm_CurrentHistoricalOfficeId = -1;
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&gm_NextHistoricalOfficeId, 4, 1, stream)) {
		amt_SelectedSpecialOfficeIdx = gm_NextHistoricalRulerId = gm_NextHistoricalOfficeId =
			gm_CurrentHistoricalRulerId = gm_CurrentHistoricalOfficeId = -1;
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&gm_CurrentHistoricalRulerId, 4, 1, stream)) {
		amt_SelectedSpecialOfficeIdx = gm_NextHistoricalRulerId = gm_NextHistoricalOfficeId =
			gm_CurrentHistoricalRulerId = gm_CurrentHistoricalOfficeId = -1;
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&gm_NextHistoricalRulerId, 4, 1, stream)) {
		amt_SelectedSpecialOfficeIdx = gm_NextHistoricalRulerId = gm_NextHistoricalOfficeId =
			gm_CurrentHistoricalRulerId = gm_CurrentHistoricalOfficeId = -1;
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&amt_SelectedSpecialOfficeIdx, 4, 1, stream)) {
		amt_SelectedSpecialOfficeIdx = gm_NextHistoricalRulerId = gm_NextHistoricalOfficeId =
			gm_CurrentHistoricalRulerId = gm_CurrentHistoricalOfficeId = -1;
		return 0;
	}
	return 1;
}

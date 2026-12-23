extern signed char gm_SelectedMissionIndex;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/nt_connection.h"

int d2_RunActiveHistoryMissionDialog(void);
int d2_RunMissionDialog();

int d2_WaitHistoryMissionDialog(void);
int d2_ShowMissionDialog(void);
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
extern int d2_DispatchMissionBriefing(void);
extern int d2_DispatchMissionDialog(void);

#ifdef REBREW_GOLD
#define VA_4B60C0 ((int) d2_DispatchMissionDialog)
#define VA_4B62C0 ((int) d2_DispatchMissionBriefing)
#else
#define VA_4B60C0 ((int) d2_DispatchMissionDialog)
#define VA_4B62C0 ((int) d2_DispatchMissionBriefing)
#endif

int d2_DispatchMissionDialog(void);
int d2_DispatchMissionBriefing(void);
int d2_FinishHistoryMissionDialog(void);

/* ADDRESS: GOLD 0x004b5ef0 */
/* ADDRESS: GOLDTL 0x004b60c0 */
/* ADDRESS: GOLDDETL 0x004a4350 */
/* ADDRESS: GOLDDE 0x004b5ef0 */
int d2_DispatchMissionDialog(void)
{
	if (gm_SelectedMissionIndex == 5) {
		return d2_RunActiveHistoryMissionDialog();
	}
	return d2_RunMissionDialog();
}

/* ADDRESS: GOLD 0x004b60f0 */
/* ADDRESS: GOLDTL 0x004b62c0 */
/* ADDRESS: GOLDDETL 0x004a4550 */
/* ADDRESS: GOLDDE 0x004b60f0 */
int d2_DispatchMissionBriefing(void)
{
	if (gm_SelectedMissionIndex == 5) {
		return d2_WaitHistoryMissionDialog();
	}
	return d2_ShowMissionDialog();
}

/* ADDRESS: GOLD 0x004b62a0 */
/* ADDRESS: GOLDTL 0x004b6470 */
/* ADDRESS: GOLDDETL 0x004a4700 */
/* ADDRESS: GOLDDE 0x004b62a0 */
int d2_HandleMissionTurnEnd(void)
{
	if (nt_ClientSocket != -1) {
		if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id == gm_ActiveMissionEntityId) {
			return d2_DispatchMissionDialog();
		}
		return d2_DispatchMissionBriefing();
	}
	return d2_FinishHistoryMissionDialog();
}

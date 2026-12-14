#include "Develop/DieGildeAddOn/game/client_straftat.h"
/* command.h declares cm_SendRemoveStraftat void and cm_GetCommandStatus
 * int, but this caller uses the send handle; keep int prototypes here.
 * cm_StepCommandQueue has no header declaration. */
int cm_SendRemoveStraftat(int crime_id, int entity_id);
char* he_StartHandlungSearch(int a1, int a2, int a3);
int cm_GetCommandStatus(int i);
void cm_StepCommandQueue(void);

/* ADDRESS: GOLD 0x004f3700 */
/* ADDRESS: GOLDTL 0x004f5830 */
/* ADDRESS: GOLDDE 0x004e18d0 */
void cm_PruneCompletedStraftaten(void)
{
	int i;
	int handle;
	int count;

	handle = -1;
	count = 0;
	for (i = 0; i < 512; i++) {
		if (cm_CrimeRecords[i].state == 1) {
			handle = cm_SendRemoveStraftat(cm_CrimeRecords[i].id, 0);
			count++;
		}
		else if (cm_CrimeRecords[i].state > 1) {
			if (he_StartHandlungSearch(1, 1, cm_CrimeRecords[i].state) == 0) {
				handle = cm_SendRemoveStraftat(cm_CrimeRecords[i].id, 1);
				count++;
			}
		}
		if (count >= 0x20) {
			if (handle != -1) {
				while (1) {
					if (cm_GetCommandStatus(handle) != 0) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
			handle = -1;
			count = 0;
		}
	}
}

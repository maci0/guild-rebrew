#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLD 0x004cd1e0 */
/* ADDRESS: GOLDTL 0x004cdd60 */
/* ADDRESS: GOLDDETL 0x004bb540 */
/* ADDRESS: GOLDDE 0x004cd1e0 */
int cm_ExAdjustResourceSlots(char* command, char* result)
{
	int execution_result;

	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	execution_result = gm_ExecCannonFire((int*) (command + 0x10), (int) result);
	if (result != 0 && execution_result != 0) {
		result[0] = 1;
	}
	if (execution_result != 0) {
		return 0;
	}
	return -1;
}

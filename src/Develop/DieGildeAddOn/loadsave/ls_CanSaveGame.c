#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern char gm_InWorldHud;
#endif

/* ADDRESS: GOLD 0x005d7530 */
/* ADDRESS: GOLDTL 0x005e4060 */
/* ADDRESS: GOLDDETL 0x005c5470 */
/* ADDRESS: GOLDDE 0x005d73e0 */
int ls_CanSaveGame(void)
{
	unsigned char* entity;
	int canSave;

	canSave = 1;
	if (*(&gm_InWorldHud) != 0) {
		for (entity = (unsigned char*) gm_EntitySlotTable + 2; (int) entity < (int) gm_EntitySlotTable + 0x65402;
			 entity += 0x21c) {
			if (entity[6] > 0 && (entity[0] == 6 || entity[0] == 7) && *(int*) (entity + 0x20a) != -1) {
				canSave = 0;
				break;
			}
		}
	}
	else {
		canSave = 0;
	}
	return canSave;
}

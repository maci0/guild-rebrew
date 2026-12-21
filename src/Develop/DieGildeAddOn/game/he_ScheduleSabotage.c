/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

void gm_AddTime(pos14_7f4c00*, int, int, int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
int cm_SendAllocCharacter(int, int, int, int, int, int, char*);

/* ADDRESS: GOLDDETL 0x005474b0 */
/* ADDRESS: GOLDDE 0x00558e70 */
void he_ScheduleSabotage(char* e)
{
	BUILDING_RECORD* t;

	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 1, 0);
	if (*(int*) (e + 0x10) == -1) {
		t = gm_StartFilteredEntitySearch(1, 5, 0x16);
		if (t != 0 || (t = gm_StartFilteredEntitySearch(1, 5, 0xf)) != 0) {
			*(int*) (e + 0x10) = t->entity_id.s32;
		}
	}
	*(int*) (e + 0xc4) = -1;
	*(int*) (e + 0xc8) = cm_SendAllocCharacter(0, *(int*) (e + 0x10), -1, 0, 1, 0x174, "SABOTAGE");
}

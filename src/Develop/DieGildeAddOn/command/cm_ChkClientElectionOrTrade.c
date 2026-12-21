#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"

BUILDING_RECORD* gm_StartFilteredEntitySearch(int, ...);
char* gm_QueryEntities(int, int, int, int, int);

/* ADDRESS: GOLD 0x004c67c0 */
/* ADDRESS: GOLDTL 0x004c7350 */
/* ADDRESS: GOLDDETL 0x004b4b40 */
/* ADDRESS: GOLDDE 0x004c67c0 */
int cm_ChkClientElectionOrTrade(char* x)
{
	BUILDING_RECORD* e;
	char* r;
	int i;

	if (*(int*) (x + 0x10) == 0x636c6572) {
		e = gm_StartFilteredEntitySearch(1, 1, *(int*) (x + 0x18));
		if (e == 0) {
			return 1;
		}
		r = gm_QueryEntities(e->object_list_head.s32, 2, 6, 0, 0x12c);
		if (r == 0) {
			return 1;
		}
		return (*(int*) &gm_GameTime) - *(int*) (r + 0x28) <= 1;
	}
	if (*(int*) (x + 0x10) == 0x62757920) {
		e = gm_StartFilteredEntitySearch(1, 1, *(int*) (x + 0x18));
		if (e == 0) {
			return 1;
		}
		r = gm_QueryEntities(e->object_list_head.s32, 2, 6, 0, 0x12c);
		if (r == 0) {
			return 1;
		}
		for (i = 0; i < 3; i++) {
			if (*(int*) (r + 0x1c + i * 4) == *(int*) (x + 0x1c)) {
				return 0;
			}
		}
	}
	return 1;
}

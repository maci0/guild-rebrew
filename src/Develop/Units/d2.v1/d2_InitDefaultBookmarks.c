/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

unsigned char* gm_StartFilteredEntitySearch(int, int, int);
unsigned char* gm_AddObjekt(void);
unsigned char* gm_FindNextFilteredEntity(void);

/* ADDRESS: GOLDDETL 0x005782e0 */
/* ADDRESS: GOLDDE 0x00589e50 */
void d2_InitDefaultBookmarks(void)
{
	int i;
	int n;
	unsigned char* e;

	for (i = 0; i < 768; i++) {
		if (gm_EntitySlotTable[i * 540 + 2] == 6) {
			break;
		}
	}
	n = 1;
	d2_SetBookmarkSlotEntity(0, (*(char**) &gm_MarketEntity));
	e = gm_StartFilteredEntitySearch(1, 5, 0xf);
	if (e != 0) {
		n = 2;
		d2_SetBookmarkSlotEntity(1, (char*) e);
	}
	if (*(int*) (gm_EntitySlotTable + i * 540 + 0x170) != 0) {
		d2_SetBookmarkSlotEntity(n, *(char**) (gm_EntitySlotTable + i * 540 + 0x170));
	}
	n = 3;
	for (e = gm_StartFilteredEntitySearch(1, 4, i); e != 0; e = gm_FindNextFilteredEntity()) {
		if (((char) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e].category)) != 2) {
			d2_SetBookmarkSlotEntity(n++, (char*) e);
		}
	}
}

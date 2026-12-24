extern char* lpObjektePROT;
extern int gm_AllEntitiesControllable;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDDETL 0x00542440 */
/* ADDRESS: GOLDDE 0x00553e10 */
void he_StartUpgradeDummy(char* o)
{
	char* t;

	t = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) (o + 0xac)]);
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	if (gm_AllEntitiesControllable != 0) {
		gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 0, 1);
	}
	else {
		gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, *(int*) &((OBJECT_PROTOTYPE*) t)->value_022, 0);
	}
}

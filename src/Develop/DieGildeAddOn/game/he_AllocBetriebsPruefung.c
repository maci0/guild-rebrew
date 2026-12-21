/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
void cm_RequestChangeBits(int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x0053a010 */
/* ADDRESS: GOLDDE 0x0054b9b0 */
void he_AllocBetriebsPruefung(char* e)
{
	BUILDING_RECORD* t;

	t = gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xb0));
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 2, 0);
	if (t != 0) {
		cm_RequestChangeBits(t->entity_id.s32, 0x5a, 2, 0x800, 0);
	}
}

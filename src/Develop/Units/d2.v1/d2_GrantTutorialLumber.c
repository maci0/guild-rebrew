/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"

#include "Develop/DieGildeAddOn/game/object_instance.h"
/* clang-format on */
char* gm_FindCityItemHolder(int);
void cm_RequestTransferCurrencyNoKill(int, int, int, int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);

/* ADDRESS: GOLDDETL 0x00565860 */
/* ADDRESS: GOLDDE 0x00577230 */
void d2_GrantTutorialLumber(int a)
{
	char* e;

	if (a == 0) {
		e = gm_FindCityItemHolder(0x155);
		cm_RequestTransferCurrencyNoKill(
			*(int*) (gm_EntityIdField + *(unsigned short*) ((char*) &gm_LocalPlayerSlot) * 0x21c),
			-1,
			0,
			0x2bc0
		);
		cm_SendSellObjekt(((OBJECT_INSTANCE*) e)->entity_id.s32, -1, 0x155, 3, gm_ActiveTownIndex, 0);
	}
}

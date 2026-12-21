/* clang-format off */
#include <string.h>
/* clang-format on */

/* SIZE 0x10 */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
struct offer {
	int good;
	int b;
	int c;
	char* seller;
};

/* SIZE 0xc */
struct level {
	int value;
	int b;
	int c;
};

void gm_CheckEntityObjectSlots(char*, int, struct offer*, struct level*);
float gm_GetSeasonPrice(int, unsigned char);
void cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);

/* ADDRESS: GOLDDETL 0x00563a60 */
/* ADDRESS: GOLDDE 0x00575430 */
void he_RewardRandomItemOrGold0a4(ENTITY_SLOT* h)
{
	struct level lv;
	struct offer o;

	memset(&o, 0, sizeof(o));
	o.good = gm_PickRandomOfferId(3, 6);
	gm_CheckEntityObjectSlots((char*) h, 1, &o, &lv);
	if (o.seller != 0) {
		if (*(int*) (o.seller + 0xe) >= 3) {
			cm_RequestTransferCurrencyNoKill(
				h->entity_id.s32,
				-1,
				gm_ActiveTownIndex,
				gm_GetSeasonPrice((unsigned short) o.good, gm_ActiveTownIndex)
			);
		}
		else {
			cm_SendSellObjekt(h->entity_id.s32, -1, o.good, 1, gm_ActiveTownIndex, 0);
		}
	}
	else if (lv.value >= 6) {
		cm_RequestTransferCurrencyNoKill(
			h->entity_id.s32,
			-1,
			gm_ActiveTownIndex,
			gm_GetSeasonPrice(o.good, gm_ActiveTownIndex)
		);
	}
	else {
		cm_SendSellObjekt(h->entity_id.s32, -1, o.good, 1, gm_ActiveTownIndex, 0);
	}
}

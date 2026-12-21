#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"

#include <string.h>
#pragma intrinsic(memset)

#include "Develop/client_types.h"

/* SIZE 0xe */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
extern unsigned char cm_LastCartEscortCount;

/* HE_MESSAGE_HEADER (0x58) plus the cart-transfer tail written below. */
#pragma pack(push, 1)
typedef struct {
	HE_MESSAGE_HEADER header;
	int cart_id;
	int origin_id;
	int dest_id;
	char pad_64[0x14];
	int escort_count;
} CART_TRANSFER_MSG;
#pragma pack(pop)

char* he_StartHandlungSearch(int, int, int, int, int);
char* he_fn_Handlung(void);
void gm_AddTime(pos14_7f4c00*, int, int, int);
void cm_SendCopyEntityData(char*);
void gm_CalcEntityInventoryStats(char*, char*);
int cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
void d2_DispatchTutorialInput(int, int, int, int);

/* ADDRESS: GOLD 0x005ae800 */
/* ADDRESS: GOLDTL 0x005b9df0 */
/* ADDRESS: GOLDDETL 0x0059c5f0 */
/* ADDRESS: GOLDDE 0x005ae6b0 */
int cm_DispatchCartTransfer(int playerIdx, char* cart, char* origin, char* dest)
{
	int res;
	char* e;
	char msg[0xf8];
	char info[0xb8];

	res = 0;
	for (e = he_StartHandlungSearch(2, 3, *(int*) (cart + 2), 0, 0x11); e != 0; e = he_fn_Handlung()) {
		*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
		((HE_ACTION_RECORD*) e)->action_state = -1;
	}
	if (d2_DispatchTutorialEvent(0x24, (int) dest, 0, 0) == 1) {
		memset(msg, 0, sizeof(msg));
		msg[4] = 0xf;
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[playerIdx].entity_id;
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
		((HE_MESSAGE_HEADER*) msg)->f_36.c = 2;
		*(pos14_7f4c00*) (msg + 0x28) = (*&gm_GameTime);
		gm_AddTime((pos14_7f4c00*) (msg + 0x28), 0, 0, 1);
		((CART_TRANSFER_MSG*) msg)->cart_id = *(int*) (cart + 2);
		((CART_TRANSFER_MSG*) msg)->origin_id = *(int*) (origin + 1);
		((CART_TRANSFER_MSG*) msg)->dest_id = *(int*) (dest + 1);
		((CART_TRANSFER_MSG*) msg)->escort_count = cart[0x28];
		cm_LastCartEscortCount = ((CART_TRANSFER_MSG*) msg)->escort_count;
		cm_SendCopyEntityData(msg);
		if (cart[0x28] != 0) {
			gm_CalcEntityInventoryStats(cart, info);
			res = gm_CalcEscortCost(*(int*) (info + 0xb0), cart[0x28]);
			cm_RequestTransferCurrencyNoKill(
				-1,
				((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[playerIdx].entity_id,
				gm_ActiveTownIndex,
				res
			);
		}
		if (playerIdx == gm_LocalPlayerSlot) {
			d2_DispatchTutorialInput(0x24, (int) dest, 0, 0);
		}
	}
	return res;
}

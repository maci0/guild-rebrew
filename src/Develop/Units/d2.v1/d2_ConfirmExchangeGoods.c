/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_message_header.h"
/* clang-format on */
#if defined(REBREW_GOLD)
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity.h"
/* clang-format on */
#endif

/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

typedef struct {
	char b[0x2f4];
} D2_GOODS_PROTO_ROW;
/* SIZE 0x2f4 */

extern char str_locations_geldleihe_geldleihe_WechselGeldbote[];
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
extern double dbl_0_03;

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void*, int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void cm_SendCopyEntityData(char*);
void d2_DestroyForm(int);

#if defined(REBREW_GOLD)
#define CONFIRM_FORM str_locations_geldleihe_geldleihe_WechselGeldbote
#define CONFIRM_FEE 0.03
#define CONFIRM_ACCEPT 0
#define CONFIRM_OWNER_ID (((ENTITY_SLOT*) g_slot_table)[((BUILDING_RECORD*) who)->slot_index.u16].entity_id.s32)
#else
#define CONFIRM_FORM str_locations_geldleihe_geldleihe_WechselGeldbote
#define CONFIRM_FEE dbl_0_03
#define CONFIRM_ACCEPT 2
#define CONFIRM_OWNER_ID (((ENTITY_RECORD*) gm_EntitySlotTable)[((BUILDING_RECORD*) who)->slot_index.u16].entity_id)
#endif

/* ADDRESS: GOLD 0x0059d560 */
/* ADDRESS: GOLDDETL 0x0058b3c0 */
/* ADDRESS: GOLDDE 0x0059d410 */
int d2_ConfirmExchangeGoods(char* who, int n, int w, unsigned char k)
{
	int res;
	int h;
	int a;
	int b;
	float fa;
	char msg[0xf8];

	res = 0;
	h = d2_LoadForm(0, 0, CONFIRM_FORM);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1909), w, n * 2 + 0x9a8, &((D2_GOODS_PROTO_ROW*) gm_TownTable)[k], k);
	if (main_RunFrameLoop(d2_ConfirmExchangeGoods, 0x677c7) != 0) {
		do {
			if (io_RightButtonReleased != 0 || d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
			}
			if (d2_DialogButtonAction == CONFIRM_ACCEPT) {
				a = gm_TradeUnitsToAmount(w, n);
				fa = (a * CONFIRM_FEE);
				b = gm_TradeUnitsToAmount(1, n);
				if (!((float) b < fa)) {
					b = gm_TradeUnitsToAmount(1, n);
					fa = b;
				}
				cm_SendSellObjekt(-1, ((BUILDING_RECORD*) who)->entity_id.s32, n, a, gm_ActiveTownIndex, 0);
				memset(msg, 0, sizeof(msg));
				msg[4] = 0x27;
				((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
				msg[0x36] = 1;
				((HE_MESSAGE_HEADER*) msg)->f_8.s32 = CONFIRM_OWNER_ID;
				*(int*) (msg + 0x58) = ((BUILDING_RECORD*) who)->entity_id.s32;
				msg[0x5c] = k;
				*(int*) (msg + 0x60) = (a - fa);
				cm_SendCopyEntityData(msg);
				res = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop(d2_ConfirmExchangeGoods, 0x677c7) != 0);
	}
	d2_DestroyForm(h);
	return res;
}

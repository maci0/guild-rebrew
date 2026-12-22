typedef unsigned char u8;
typedef unsigned short u16;
/* Preserve the source order of the translation unit includes. */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"
#include "Develop/DieGildeAddOn/command/command.h"
extern char* txt_TextEntries[];
/* clang-format on */

struct BUILDING_RECORD;
void* ahm_GetWorkshopOwner(struct BUILDING_RECORD* building);
int gm_CheckEntityStock(void* tbl, int amount, char item_id);
int d2_ShowModalMessageBox(void* buf, int a2);
void io_FormatTextBuffer(void* buf, int id, ...);
int main_RunFrameLoop(int handler_fn, int flags);
void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);

#if defined(REBREW_GOLD)
#define AHM_ERR_BUSY_STR ((int) txt_TextEntries + 0x10120)
#define AHM_ORDER_NAME1_TBL ((int) txt_TextEntries + 0x105e8)
#define AHM_ORDER_NAME2_TBL ((int) txt_TextEntries + 0x1064c)
#elif defined(REBREW_GOLDDETL)
#define AHM_ERR_BUSY_STR ((int) txt_TextEntries + 0x10120)
#define AHM_ORDER_NAME1_TBL ((int) txt_TextEntries + 0x105e8)
#define AHM_ORDER_NAME2_TBL ((int) txt_TextEntries + 0x1064c)
#else
#define AHM_ERR_BUSY_STR ((int) txt_TextEntries + 0x10120)
#define AHM_ORDER_NAME1_TBL ((int) txt_TextEntries + 0x105e8)
#define AHM_ORDER_NAME2_TBL ((int) txt_TextEntries + 0x1064c)
#endif

/* ADDRESS: GOLDTL 0x00584f00 */
/* ADDRESS: GOLDDETL 0x0056abc0 */
/* ADDRESS: GOLD 0x0057c820 */
/* ADDRESS: GOLDDE 0x0057c560 */
int d2_DispatchAlchemyOrder(char* building, ALCHEMY_DRAW_SLOT* order, int cost)
{
	char buf[0x200];
	int r;
	void* h;

	h = ahm_GetWorkshopOwner((struct BUILDING_RECORD*) building);
	if (gm_CheckEntityStock((void*) (540 * gm_LocalPlayerSlot + (int) gm_EntitySlotTable), cost, gm_ActiveTownIndex) !=
		0) {
		if (h != 0) {
			d2_ShowModalMessageBox((void*) *(int*) AHM_ERR_BUSY_STR, 0x100);
		}
		else {
			io_FormatTextBuffer(
				buf,
				0x4044,
				*(int*) (AHM_ORDER_NAME1_TBL + order->screen_y * 4),
				*(int*) (AHM_ORDER_NAME2_TBL + order->screen_x * 4)
			);
			if (d2_ShowModalMessageBox(buf, 1) != 0) {
				r = ahm_DispatchAlchemistCommand(building, order);
				while (r != -1 && cm_GetCommandStatus(r) == 0) {
					main_RunFrameLoop(0, 0x20007);
				}
				if (cm_GetCommandStatus(r) == 1) {
					ahm_ClearDrawSlot(order);
					cm_RequestMoveCredits(
						-1,
						*(int*) (gm_EntityIdField + 540 * gm_LocalPlayerSlot),
						gm_ActiveTownIndex,
						cost
					);
					return 1;
				}
			}
		}
	}
	return 0;
}

int d2_CreateWindow(int x, int y, int w, int h, int flags);
void d2_SetElementFont(int i, int v);
int main_RunFrameLoop(void* handler_fn, int flags);
int io_AppendText(char*, ...);
float eval_ObjektPreis2Credits(int id, int pct);
int d2_UpdateWindowDrag(void* win);
void d2_CloseWindow(int);
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/season_slots.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"

extern char str_N_s_A[];
extern char str_sep_equals_dollar_A[];
extern char str_s_3T_i_5T_2f_7T_T_9T_T_i_i_i_i_A[];

/* ADDRESS: GOLDTL 0x005b39c0 */
void d2_ShowLagerInventoryDebug(void)
{
	MARKET_STOCK_SLOT* stock_slot;
	char* town_slot_start;
	char* slot_cursor;
	char* town;
	int window_id;
	int slots_remaining;
	int object_id;
	char* prototype;
	int fourth_stat;
	int third_stat;
	D2_WIN* window;

	window_id = d2_CreateWindow(0x20, 0x60, 0x280, 0x190, 0x414);
	d2_SetElementFont(((D2_WIN*) d2_Windows)[window_id].slot, 0x54);
	if (main_RunFrameLoop((void*) d2_ShowLagerInventoryDebug, 0x657c7) != 0) {
		window = &((D2_WIN*) d2_Windows)[window_id];
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
			d2_CurrentWindowId = window_id;
			io_AppendText(str_dollar_C);
			/* First stock slot + 0x1c. The linked market table is a stub. */
			town_slot_start = (char*) 0x85abac;
			town = gm_TownTable;
			do {
				if (*town == 0) {
					break;
				}
				io_AppendText(str_N_s_A, town);
				io_AppendText(str_sep_equals_dollar_A);
				slots_remaining = 0x55;
				slot_cursor = town_slot_start;
				do {
					stock_slot = (MARKET_STOCK_SLOT*) (slot_cursor - 0x1c);
					if (*(volatile unsigned short*) (slot_cursor - 0x1c) != 0 && stock_slot->active != 0) {
						object_id = stock_slot->objekt_id;
						prototype = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[object_id];
						third_stat = ((SEASON_SLOT*) stock_slot)->unk_1c;
						fourth_stat = ((SEASON_SLOT*) stock_slot)->unk_18;

						io_AppendText(
							str_s_3T_i_5T_2f_7T_T_9T_T_i_i_i_i_A,
							prototype + 1,
							(int) stock_slot->basis,
							stock_slot->price_factor,
							(int) stock_slot->price,
							(int) eval_ObjektPreis2Credits(object_id, 100),
							stock_slot->unk_010,
							stock_slot->unk_014,
							third_stat,
							fourth_stat
						);
					}
					slot_cursor += 0x80;
					slots_remaining--;
				} while (slots_remaining);
				town += 0x2f4;
				town_slot_start += 0x2a90;
			} while ((int) town < 0x868c30);
			d2_UpdateWindowDrag(window);
		} while (main_RunFrameLoop((void*) d2_ShowLagerInventoryDebug, 0x657c7) != 0);
	}
	d2_CloseWindow(window_id);
}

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
#include "Develop/Units/d2.v1/client_dialog_state.h"

typedef struct {
	unsigned short f00;
	char pad02[2];
	int f04;
	char pad08[8];
	int f10;
	int f14;
	int f18;
	int f1c;
	float f20;
	float f24;
	char pad28[0x10];
	float f38;
	char pad3c[0x44];
} Rec80;
/* SIZE 0x80 */

extern char str_N_s_A[];
extern char str_sep_equals_dollar_A[];
extern char str_s_3T_i_5T_2f_7T_T_9T_T_i_i_i_i_A[];

/* ADDRESS: GOLDTL 0x005b39c0 */
void d2_ShowLagerInventoryDebug(void)
{
	Rec80* rec;
	char* save;
	char* p;
	char* base;
	int idx;
	int n;
	int id;
	int slot;
	int v1c;
	D2_WIN* win;

	idx = d2_CreateWindow(0x20, 0x60, 0x280, 0x190, 0x414);
	d2_SetElementFont(((D2_WIN*) d2_Windows)[idx].slot, 0x54);
	if (main_RunFrameLoop((void*) d2_ShowLagerInventoryDebug, 0x657c7) != 0) {
		win = &((D2_WIN*) d2_Windows)[idx];
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
			d2_CurrentWindowId = idx;
			io_AppendText(str_dollar_C);
			save = (char*) 0x85abac;
			base = gm_TownTable;
			do {
				if (*base == 0) {
					break;
				}
				io_AppendText(str_N_s_A, base);
				io_AppendText(str_sep_equals_dollar_A);
				n = 0x55;
				p = save;
				do {
					rec = (Rec80*) (p - 0x1c);
					if (*(volatile unsigned short*) (p - 0x1c) != 0 && rec->f04 != 0) {
						id = *(unsigned short*) (p - 0x1c);
						slot = (int) ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id]);
						v1c = rec->f1c;
						io_AppendText(
							str_s_3T_i_5T_2f_7T_T_9T_T_i_i_i_i_A,
							slot + 1,
							(int) rec->f20,
							rec->f24,
							(int) rec->f38,
							(int) eval_ObjektPreis2Credits(id, 100),
							rec->f14,
							rec->f10,
							v1c,
							rec->f18
						);
					}
					p += 0x80;
					n--;
				} while (n);
				base += 0x2f4;
				save += 0x2a90;
			} while ((int) base < 0x868c30);
			d2_UpdateWindowDrag(win);
		} while (main_RunFrameLoop((void*) 0x5b39c0, 0x657c7) != 0);
	}
	d2_CloseWindow(idx);
}

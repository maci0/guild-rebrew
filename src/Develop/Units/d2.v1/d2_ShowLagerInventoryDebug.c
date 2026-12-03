int __cdecl d2_CreateWindow(int x, int y, int w, int h, int a5);
void __cdecl d2_SetElementFont(int i, int v);
int __cdecl main_RunFrameLoop(void* fn, int line);
int __cdecl io_AppendText(char*, ...);
float __cdecl eval_ObjektPreis2Credits(int id, int pct);
int __cdecl d2_UpdateWindowDrag(void* win);
void __cdecl d2_CloseWindow(int);
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char gm_TownTable[];

typedef struct
{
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

/* ADDRESS: GOLDTL 0x005b39c0 */
void __cdecl d2_ShowLagerInventoryDebug(void)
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

	idx = d2_CreateWindow(0x20, 0x60, 0x280, 0x190, 0x414);
	d2_SetElementFont(((D2_WIN*)d2_Windows)[idx].slot, 0x54);
	if (main_RunFrameLoop((void*) 0x5b39c0, 0x657c7) != 0) {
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
				io_AppendText((char*) (0x6ab848), base);
				io_AppendText((char*) (0x6ab834));
				n = 0x55;
				p = save;
				do {
					rec = (Rec80*) (p - 0x1c);
					if (*(unsigned short*) (p - 0x1c) != 0 && rec->f04 != 0) {
						id = rec->f00;
						slot = (int) ((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[id]);
						v1c = rec->f1c;
						io_AppendText((char*) (0x6ab804), slot + 1, (int) rec->f20, rec->f24,
							(int) rec->f38, (int) eval_ObjektPreis2Credits(id, 100), rec->f10,
							rec->f14, v1c, rec->f18);
					}
					p += 0x80;
					n--;
				} while (n);
				base += 0x2f4;
				save += 0x2a90;
			} while ((int) base < 0x868c30);
			d2_UpdateWindowDrag(&((D2_WIN*)d2_Windows)[idx]);
		} while (main_RunFrameLoop((void*) 0x5b39c0, 0x657c7) != 0);
	}
	d2_CloseWindow(idx);
}

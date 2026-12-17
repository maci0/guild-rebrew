/* clang-format off */
#include "Develop/Units/d2.v1/d2_window_view.h"
/* clang-format on */

/* SIZE 0x3cc */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_instance.h"
/* clang-format on */
typedef struct {
	unsigned short x0;
	char pad2[0x2e];
	char name[0x148];
	int x178;
	char pad17c[0xa0];
} Player;
/* SIZE 0x21c */

/* clang-format off */
#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
extern char s_6811b0[];
extern char s_6ab848[];
extern char s_6ab834[];
extern char s_6ab8fc[];

int d2_CreateWindow(int, int, int, int, int);
void d2_SetElementFont(int, int);
int main_RunFrameLoop(void*, int);
int io_AppendText(char*, ...);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int gm_LookupSpecialObject(int);
int d2_UpdateWindowDrag(char*);
void d2_CloseWindow(int);

void d2_ShowPlayerObjektCounts(void)
{
	int w;
	D2_WIN* win;
	int i;
	OBJECT_INSTANCE* e;
	int n;

	w = d2_CreateWindow(0x20, 0x60, 0x280, 0x190, 0x414);
	d2_SetElementFont(((D2_WIN*) d2_Windows)[w].slot, 0x54);
	if (main_RunFrameLoop((void*) d2_ShowPlayerObjektCounts, 0x657c7) != 0) {
		win = &((D2_WIN*) d2_Windows)[w];
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
			d2_CurrentWindowId = w;
			io_AppendText(s_6811b0);
			for (i = 0; i < 768; i++) {
				if (((Player*) gm_EntitySlotTable)[i].x0 != 0xffff) {
					n = 0;
					for (e = gm_QueryEntities(((Player*) gm_EntitySlotTable)[i].x178, 1, 5); e != 0;
						 e = gm_NextEntityQueryMatch()) {
						if (gm_LookupSpecialObject(e->type.u16) != 0 && e->f_21.s32 != 0) {
							if (n == 0) {
								io_AppendText(s_6ab848, ((Player*) gm_EntitySlotTable)[i].name);
								io_AppendText(s_6ab834);
							}
							n++;
							io_AppendText(s_6ab8fc, e->type.u16 * 2 + 0x9a8, e->f_1c.s32);
						}
					}
				}
			}
			d2_UpdateWindowDrag((char*) win);
		} while (main_RunFrameLoop((void*) d2_ShowPlayerObjektCounts, 0x657c7) != 0);
	}
	d2_CloseWindow(w);
}

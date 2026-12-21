#if defined(REBREW_GOLD)
#include <string.h>

typedef struct {
	void* x0;
	char pad4[0xc];
	int x10;
	int x14;
	char pad18[0x18];
	int x30;
	int x34;
} Item;

typedef struct {
	char pad[0x21c];
} Player;

extern int d2_CurrentWindowId;
extern int d2_DialogButtonAction;
extern unsigned char g_slot_table[];
extern char* d2_CurrentWindow;
extern char* d2_FileObjTable;
extern int io_RightButtonReleased;
extern int d2_DialogCloseRequested;
extern char* g_143b3f4;

int d2_LoadForm(short, short, char*);
void d2_CenterTopLevelWindows(int);
int d2_SetForm(int, int);
void d2_UpdateWindowSpriteBounds(int);
void d2_SetOverlayAnimation(int, int);
void gm_GetKircheTop5(int*, int*);
int d2_ClearWindowChildren(int, int);
int io_AppendText(char*, ...);
void d2_BuildPersonStatusDesc(Item*);
int d2_DrawPersonTile(int, int, int, Item*);
void io_FormatTextBuffer(char*, int, ...);
void d2_ShowTxtLeftAligned(char*, int, int, int, int);
int main_RunFrameLoop(void*, int);
void d3_EndCameraAndUiMode(void);
void d2_FreeWindowSlot(int);
/* ADDRESS: GOLD 0x005a2a40 */
/* ADDRESS: GOLDDE 0x005a28f0 */
void d2_ShowKircheTop5(void)
{
	int dlg;
	int b[5];
	int a[5];
	int pb[5];
	int pa[5];
	char buf[0x200];
	Item items[5];
	int dirty;
	int i;
	int half;
	int x;
	int left;

	dlg = d2_LoadForm(0, 0, "Locations\\Kirche\\Top5");
	d2_CenterTopLevelWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_UpdateWindowSpriteBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	dirty = 1;
	d2_DialogButtonAction = -1;
	do {
		gm_GetKircheTop5(a, b);
		for (i = 0; i < 5; i++) {
			if (pa[i] != a[i] || pb[i] != b[i]) {
				dirty = 1;
			}
			pa[i] = a[i];
			pb[i] = b[i];
			items[i].x0 = 0;
			if (a[i] != 0xffff) {
				items[i].x0 = &((Player*) g_slot_table)[a[i]];
			}
		}
		if (dirty != 0) {
			d2_SetForm(dlg, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText((char*) 0x196b);
			half = *(short*) (d2_CurrentWindow + 8) / 2;
			x = half - *(short*) (d2_FileObjTable + 0x1ebd8) - 0x87;
			left = half - 0x64;
			for (i = 0; i < 5; i++) {
				items[i].x14 = i * 0x4c + 0x2c;
				items[i].x10 = x;
				items[i].x30 = items[i].x0 != 0;
				d2_BuildPersonStatusDesc(&items[i]);
				items[i].x30 = items[i].x0 != 0;
				d2_DrawPersonTile(items[i].x10, items[i].x14, d2_CurrentWindowId, &items[i]);
				if (items[i].x0 != 0) {
					io_FormatTextBuffer(buf, 0x196d, a[i]);
				}
				else {
					strcpy(buf, g_143b3f4);
				}
				d2_ShowTxtLeftAligned(buf, left, i * 0x4c + 0x34, *(short*) (d2_CurrentWindow + 8) - left + 0x14, 0x53);
				io_FormatTextBuffer(buf, 0x196e, b[i]);
				d2_ShowTxtLeftAligned(buf, left, i * 0x4c + 0x4d, *(short*) (d2_CurrentWindow + 8) - left + 0x14, 0x53);
			}
			dirty = 0;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowKircheTop5, 0x677c7) != 0);
	d3_EndCameraAndUiMode();
	d2_FreeWindowSlot(dlg);
}
#else
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include <string.h>
/* clang-format on */

typedef struct {
	void* x0;
	char pad4[0xc];
	int x10;
	int x14;
	char pad18[0x18];
	int x30;
	int x34;
} Item;
/* SIZE 0x38 */

typedef struct {
	char pad[0x21c];
} Player;
/* SIZE 0x21c */

extern char* d2_CurrentWindow;
extern char* txt_TextEntries_view_at_4660;
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern char s_6ab048[];

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
void d2_SetOverlayAnimation(int, int);
void d2_ClearWindowChildren(int, int);
int io_AppendText(char*, ...);
void d2_BuildPersonStatusDesc(Item*);
void io_FormatTextBuffer(char*, int, ...);
void d2_ShowWrappedText(char*, int, int, int, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x00590870 */
void d2_ShowKircheTop5(void)
{
	int dlg;
	int b[5];
	int a[5];
	int pb[5];
	int pa[5];
	char buf[0x200];
	Item items[5];
	int dirty;
	int i;
	int half;
	int x;
	int left;

	dlg = d2_LoadForm(0, 0, s_6ab048);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	dirty = 1;
	d2_DialogButtonAction = -1;
	do {
		gm_GetKircheTop5(a, b);
		for (i = 0; i < 5; i++) {
			if (pa[i] != a[i] || pb[i] != b[i]) {
				dirty = 1;
			}
			pa[i] = a[i];
			pb[i] = b[i];
			items[i].x0 = 0;
			if (a[i] != 0xffff) {
				items[i].x0 = &((Player*) gm_EntitySlotTable)[a[i]];
			}
		}
		if (dirty != 0) {
			d2_SetForm(dlg, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText((char*) (0x196b));
			half = *(int*) (d2_CurrentWindow + 0xc) / 2;
			x = half - *(short*) (d2_FileObjTable + 0x1ebd8) - 0x87;
			left = half - 0x64;
			for (i = 0; i < 5; i++) {
				items[i].x14 = i * 0x4c + 0x2c;
				items[i].x10 = x;
				items[i].x30 = items[i].x0 != 0;
				d2_BuildPersonStatusDesc(&items[i]);
				items[i].x30 = items[i].x0 != 0;
				d2_DrawPersonTile(items[i].x10, items[i].x14, d2_CurrentWindowId, &items[i]);
				if (items[i].x0 != 0) {
					io_FormatTextBuffer(buf, 0x196d, a[i]);
				}
				else {
					strcpy(buf, txt_TextEntries_view_at_4660);
				}
				d2_ShowWrappedText(buf, left, i * 0x4c + 0x34, *(int*) (d2_CurrentWindow + 0xc) - left + 0x14, 0x53);
				io_FormatTextBuffer(buf, 0x196e, b[i]);
				d2_ShowWrappedText(buf, left, i * 0x4c + 0x4d, *(int*) (d2_CurrentWindow + 0xc) - left + 0x14, 0x53);
			}
			dirty = 0;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowKircheTop5, 0x677c7) != 0);
	d3_EndCameraAndUiMode();
	d2_DestroyForm(dlg);
}
#endif

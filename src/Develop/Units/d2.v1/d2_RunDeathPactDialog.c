#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
struct D2_DEATH_PACT_MSG {
	char pad0[4];
	unsigned char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x18];
	pos14_7f4c00 stamp;
	unsigned char b36;
	char pad37;
	int f38;
	char pad3c[0x1c];
	int f58;
	char pad5c[0x9c];
};
extern int io_RightButtonReleased, d2_CurrentElementId;
void __cdecl d2_InitPlayerBar(void* a1, int a2);
int __cdecl d2_LoadForm(int a1, int a2, char* path);
void __cdecl d2_SetOverlayAnimation(int a1, int a2);
void __cdecl d2_CenterDialogWindows(int a1);
void __cdecl d2_SetForm(int a1, int a2);
void __cdecl d2_InitWindowBounds(int a1);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int a1, int a2, int a3);
int __cdecl main_RunFrameLoop(void* a1, int a2);
void __cdecl cm_SendCopyEntityData(struct D2_DEATH_PACT_MSG* m);
void __cdecl d2_DestroyForm(int a1);
void __cdecl d2_RestoreHudAfterDialog(void);
void __cdecl sv_ClearObjectSelection(void);
int __cdecl d3_EndCameraAndUiMode(void);
void __cdecl d2_ShowModalMessageBox(int a1, int a2);
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x575890: addresses read from its body (D18) */
#define ADDR_6A96D8 0x65387c
#define ADDR_7F4E28 0x79cec8
#define ADDR_85A228 0x8022c8
#define ADDR_7F4CA0 0x79cd40
#define ADDR_7F4CA4 0x79cd44
#define ADDR_14B556C 0x145a4cc
#else
#define ADDR_6A96D8 0x6a96d8
#define ADDR_7F4E28 0x7f4e28
#define ADDR_85A228 0x85a228
#define ADDR_7F4CA0 0x7f4ca0
#define ADDR_7F4CA4 0x7f4ca4
#define ADDR_14B556C 0x14b556c
#endif
/* ADDRESS: GOLDTL 0x0058fbd0 */
/* ADDRESS: GOLDDE 0x00575890 */
int __cdecl d2_RunDeathPactDialog(char* gebaeude)
{
	int id1;
	struct D2_DEATH_PACT_MSG m;
	int id2;
	int dlg;
	int i;
	int one;
	int sel;

	d2_InitPlayerBar(gebaeude, 0);
	dlg = d2_LoadForm(0, 0, (char*) ADDR_6A96D8);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	one = 1;
	d2_SetForm(dlg, one);
	io_AppendText((char*) (0x40f6), 0x40f5, 0x228);
	d2_SetForm(dlg, 2);
	i = io_AppendText((char*) (0x40f7));
	id1 = d2_GetWindowListItem(dlg, 2, i);
	id2 = d2_GetWindowListItem(dlg, 2, i + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = one;
		} else if (d2_DialogButtonAction != -1) {
			sel = d2_CurrentElementId;
			if (sel == id1) {
				char* p;
				ENTITY_SLOT* h;

				i = 0;
				p = (char*) ADDR_7F4E28;
				h = 0;
				do {
					if (*(char*) p != 0) {
						h = (ENTITY_SLOT*) (ADDR_7F4CA0 + i * 0x21c);
						break;
					}
					p += 0x21c;
					i++;
				} while ((int) p < ADDR_85A228);
				if (h == 0) {
					d2_ShowModalMessageBox(*(int*) ADDR_14B556C, 0);
				} else {
					memset(&m, 0, sizeof(m));
					m.b4 = 0x8a;
					m.b36 = 1;
					m.f8 = *(int*) (*(unsigned short*) (gebaeude + 0x27) * 0x21c + ADDR_7F4CA4);
					m.fc = *(int*) (gebaeude + 1);
					m.stamp = gm_GameTime;
					m.f58 = h->entity_id.s32;
					m.f38 = h->entity_id.s32;
					cm_SendCopyEntityData(&m);
					d2_DialogCloseRequested = 1;
				}
			} else if (sel == id2) {
				d2_DialogCloseRequested = one;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunDeathPactDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
	return d3_EndCameraAndUiMode();
}

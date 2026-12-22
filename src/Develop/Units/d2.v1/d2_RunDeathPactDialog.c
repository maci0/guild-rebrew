#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>
extern char* txt_TextEntries[];
extern char str_Locations_Friedhof_Friedhof[28];
extern unsigned char g_entity_base[];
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
void d2_InitPlayerBar(void* unused, int entity_filter_mode);
int d2_LoadForm(int a1, int a2, char* path);
void d2_SetOverlayAnimation(int unused_arg, int resource_id);
void d2_CenterDialogWindows(int form_index);
void d2_SetForm(int form_index, int window_index);
void d2_InitWindowBounds(int window_index);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int a1, int a2, int a3);
int main_RunFrameLoop(void* handler_fn, int flags);
void cm_SendCopyEntityData(struct D2_DEATH_PACT_MSG* m);
void d2_DestroyForm(int dialogIndex);
void d3_EndCameraAndUiMode(void);
void d2_ShowModalMessageBox(int text, int flags);
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x575890: addresses read from its body (D18) */
#define ADDR_7F4E28 ((int) gm_EntitySlotTable + 0x188)
#define ADDR_14B556C ((int) txt_TextEntries + 0x1024c)
#else
#define ADDR_7F4E28 ((int) gm_EntitySlotTable + 0x188)
#define ADDR_14B556C ((int) txt_TextEntries + 0x1024c)
#endif
/* ADDRESS: GOLDTL 0x0058fbd0 */
/* ADDRESS: GOLDDETL 0x00575890 */
/* ADDRESS: GOLDDE 0x00587370 */
/* ADDRESS: GOLD 0x00587630 */
void d2_RunDeathPactDialog(char* gebaeude)
{
	int id1;
	struct D2_DEATH_PACT_MSG m;
	int id2;
	int dlg;
	int i;
	int one;
	int sel;

	d2_InitPlayerBar(gebaeude, 0);
	dlg = d2_LoadForm(0, 0, str_Locations_Friedhof_Friedhof);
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
		}
		else if (d2_DialogButtonAction != -1) {
			sel = d2_CurrentElementId;
			if (sel == id1) {
				char* p;
				ENTITY_SLOT* h;

				i = 0;
				p = (char*) ADDR_7F4E28;
				h = 0;
				do {
					if (*p != 0) {
						h = ((ENTITY_SLOT*) (gm_EntitySlotTable + i * 0x21c));
						break;
					}
					p += 0x21c;
					i++;
				} while ((int) p < ((int) g_entity_base + 0x188));
				if (h == 0) {
					d2_ShowModalMessageBox(*(int*) ADDR_14B556C, 0);
				}
				else {
					memset(&m, 0, sizeof(m));
					m.b4 = 0x8a;
					m.b36 = 1;
					m.f8 = *(int*) (*(unsigned short*) (gebaeude + 0x27) * 0x21c + gm_EntityIdField);
					m.fc = *(int*) (gebaeude + 1);
					m.stamp = gm_GameTime;
					m.f58 = h->entity_id.s32;
					m.f38 = h->entity_id.s32;
					cm_SendCopyEntityData(&m);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (sel == id2) {
				d2_DialogCloseRequested = one;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunDeathPactDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
	d3_EndCameraAndUiMode();
}

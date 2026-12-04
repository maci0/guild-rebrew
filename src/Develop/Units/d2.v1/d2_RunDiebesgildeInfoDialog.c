

#include <string.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
typedef D2_RADIO_GROUP Group;
// SIZE 0x8c

// SIZE 0x2f4
typedef struct {
	char pad0[0x38];
	int shown;
	int active;
	char pad40[0x2b0];
	unsigned char* obj;
} Slot5ada;

extern D2_RADIO_GROUP g_102cbc4[8];
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char g_6ab1e4[];
extern char g_6811b0[];

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_ResetSelectionAndInput(void);
int __cdecl d2_GetWindowListItem(int, int, int);
int __cdecl d2_GetFormWindow(int k, int j);
int __cdecl d2_GetWindowChildByIndex(int, int);
void __cdecl d2_AddWindowScrollButtons(int x, int y, int win, int target, int id);
void __cdecl d2_ClearRadioGroup(int i);
unsigned char* __cdecl gm_QueryEntities(int, int, int, int);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, ...);
void* __cdecl gm_NextEntityQueryMatch(void);
int __cdecl gm_EvalEntityInventoryValue(unsigned char* o, int* out);
void __cdecl cm_RequestFreeEntity(int);
int __cdecl d2_CreateRadioGroup(int n, ...);
void __cdecl d2_AddToRadioGroup(int g, int id);
int __cdecl d2_GetRadioGroupSelection(int a);
int __cdecl cm_SendRemoveLinkedObject(int a1, int a2, int a3);
int __cdecl cm_GetCommandStatus(int);
void __cdecl cm_StepCommandQueue(void);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d3_EndCameraAndUiMode(void);
void __cdecl d2_DestroyForm(int);

#if defined(REBREW_GOLD)
#define GUILD_FORM ((char*) 0x62c0a4)
#define GUILD_CLEAR g_6811b0
#define GUILD_WINDOW d2_CurrentWindowId
#define GUILD_CHILD d2_GetWindowChildByIndex
#define GUILD_CONTROL(i) (((D2_CONTROL_GOLD*) g_00f8f080)[i])
#define GUILD_OBJECT(i) (*(unsigned char**) GUILD_CONTROL(i).unknown_2e8)
#define GUILD_SHOWN(i) GUILD_CONTROL(i).value_028
#define GUILD_ACTIVE(i) GUILD_CONTROL(i).value_02c
#define GUILD_SELECTION(i) (((D2_RADIO_GROUP*) 0xfa5aa4)[i].sel)
#else
#define GUILD_FORM g_6ab1e4
#define GUILD_CLEAR str_dollar_C
#define GUILD_WINDOW d2_CurrentWindowId
#define GUILD_CHILD d2_GetFormWindow
#define GUILD_OBJECT(i) (*(unsigned char**)&((D2_CONTROL_TL*)d2_Controls)[i].associated_object)
#define GUILD_SHOWN(i) (((D2_CONTROL_TL*)d2_Controls)[i].value_038)
#define GUILD_ACTIVE(i) (((D2_CONTROL_TL*)d2_Controls)[i].value_03c)
#define GUILD_SELECTION(i) (g_102cbc4[i].sel)
#endif

/* ADDRESS: GOLDDE 0x00592540 */
/* ADDRESS: GOLD 0x005a4710 */
void __cdecl d2_RunDiebesgildeInfoDialog(char* p)
{
	int n;
	int i;
	int back;
	int val[2];
	unsigned char* carts[8];
	int btns[16];
	unsigned char* e;
	unsigned char* q;
	int refresh;
	int grp;
	int d;
	int j;
	int b;
	int r;

	refresh = 1;
	n = 0;
	grp = -1;
	d = d2_LoadForm(0, 0, GUILD_FORM);
	d2_CenterDialogWindows(d);
	d2_SetForm(d, 1);
	io_AppendText((char*) (0x19fb));
	d2_SetOverlayAnimation(0, 0);
	d2_ResetSelectionAndInput();
	d2_SetForm(d, 3);
	back = d2_GetWindowListItem(d, 3, io_AppendText((char*) (0x1ba6)));
	d2_AddWindowScrollButtons(-1, -1, GUILD_WINDOW, GUILD_CHILD(d, 2), 0x767);
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (refresh != 0) {
			memset(carts, 0, sizeof(carts));
			if (grp != -1) {
				d2_ClearRadioGroup(grp);
				grp = -1;
			}
			d2_SetForm(d, 2);
			io_AppendText(GUILD_CLEAR);
			j = 0;
			for (e = gm_QueryEntities(((BUILDING_RECORD*) p)->f_5d.s32, 1, 0, 0xca); e != 0 && j < 8; e = gm_NextEntityQueryMatch()) {
				q = gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0x2a));
				if (q != 0 && ((BUILDING_RECORD*) q)->slot_index.u16 != 0xffff) {
					carts[j] = e;
					j++;
				}
			}
			for (i = 0; i < 8; i++) {
				e = carts[i];
				if (e != 0) {
					q = gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0x2a));
					if (q != 0) {
						if (((BUILDING_RECORD*) q)->slot_index.u16 == 0xffff) {
							continue;
						}
						gm_EvalEntityInventoryValue(q, val);
						b = d2_GetWindowListItem(d, 2, io_AppendText((char*) (0x19fc), *q + 0x427, ((BUILDING_RECORD*) q)->slot_index.u16, q, e + 0x1c, val[0], val[1], e[0x37], e[0x36]));
						btns[n] = b;
						GUILD_OBJECT(b) = q;
						if (grp == -1) {
							grp = d2_CreateRadioGroup(1, b);
							GUILD_SHOWN(b) = 1;
							GUILD_ACTIVE(b) = 1;
							GUILD_OBJECT(b) = q;
							GUILD_SELECTION(grp) = 0;
							n++;
						}
						else {
							d2_AddToRadioGroup(grp, b);
							n++;
						}
					}
					else {
						cm_RequestFreeEntity(*(int*) (e + 2));
					}
				}
			}
			refresh = 0;
		}
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == back && grp != -1) {
			i = d2_GetRadioGroupSelection(grp);
			if (i >= 0) {
				r = cm_SendRemoveLinkedObject(((BUILDING_RECORD*) p)->entity_id.s32, -1, *(int*) (carts[i] + 2));
				while (cm_GetCommandStatus(r) == 0) {
					cm_StepCommandQueue();
				}
				refresh = 1;
			}
		}
	} while (main_RunFrameLoop(d2_RunDiebesgildeInfoDialog, 0x677c7) != 0);
	if (grp != -1) {
		d2_ClearRadioGroup(grp);
	}
	d3_EndCameraAndUiMode();
	d2_DestroyForm(d);
}

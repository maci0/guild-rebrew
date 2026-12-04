

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
typedef struct
{
	int btn;
	char* rel;
	char* obj;
	int flags;
} Row;
// SIZE 0x10

typedef struct
{
	char pad[0x21c];
} Player;
// SIZE 0x21c

#include "Develop/Units/d2.v1/d2_win.h"






// SIZE 0x3cc

#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
#include "Develop/DieGildeAddOn/game/game_player.h"
extern unsigned char gm_ActiveTownIndex;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char s_6aade4[];
extern char s_6811b0[];
extern char s_6b5c60[];

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
void __cdecl d2_AddWindowScrollButtons(int, int, int, int, int);
void __cdecl d2_SetOverlayAnimation(int, int);
int __cdecl io_AppendText(char*, ...);
void __cdecl d2_ClearWindowChildren(int, int);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int);
char* __cdecl gm_AddObjekt(void);
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);
int __cdecl d2_GetWindowListItem(int, int, int);
void __cdecl d3_EndCameraAndUiMode(void);
int __cdecl gm_CheckEntityStock(Player*, int, char);
void __cdecl d2_EnterBuildingObjekt(char*, int, char*);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);

/* ADDRESS: GOLDDE 0x0058d930 */
void __cdecl d2_OpenRathausGebInfo(void)
{
	int flag;
	Row rows[128];
	int dlg;
	int w;
	int n;
	BUILDING_RECORD* e;
	HE_ACTION_RECORD* r;
	int i;

	n = 0;
	flag = 1;
	dlg = d2_LoadForm(0, 0, s_6aade4);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 2);
	w = d2_CurrentWindowId;
	d2_SetForm(dlg, 0);
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
	d2_SetOverlayAnimation(0, 0);
#if defined(REBREW_GOLD)
	*(unsigned int*) (w * 0x3c4 + 0xf8f384) = 0x5a;
#else
	*(int*) &((D2_WIN*)d2_Windows)[w].pad3c[0x238] = 0x5a;
#endif
	do {
		if (flag != 0) {
			d2_SetForm(dlg, 1);
			io_AppendText((char*) (0x17f6));
			d2_SetForm(dlg, 2);
			io_AppendText((char*) ((int) s_6811b0));
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			n = 0;
			for (e = gm_StartFilteredEntitySearch(1, 6); e != 0; e = (BUILDING_RECORD*) gm_FindNextFilteredEntity()) {
				if (e->f_5a.c[0] & 2) {
					for (r = he_StartHandlungSearch(1, 0, 0x1b); r != 0; r = he_fn_Handlung()) {
						if (r->f_ac.s32 == e->entity_id.s32) {
							rows[n].rel = (char *) r;
							rows[n].btn = d2_GetWindowListItem(dlg, 2, io_AppendText((char*) (0x17f5), (unsigned char) e->type.c + 0x427, e->slot_index.u16, e, r->f_b0));
							rows[n].obj = (char *) e;
							rows[n].flags = e->f_5a.u16;
							n++;
							break;
						}
					}
				}
			}
			flag = 0;
		}
		for (i = 0; i < n; i++) {
			if (rows[i].flags != *(unsigned short*) (rows[i].obj + 0x5a)) {
				flag = 1;
				break;
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
			d3_EndCameraAndUiMode();
		}
		if (d2_DialogButtonAction != -1) {
			for (i = 0; i < n; i++) {
				if (d2_CurrentElementId == rows[i].btn && *(unsigned short*) (rows[i].obj + 0x27) != gm_LocalPlayerSlot &&
				    gm_CheckEntityStock(((Player*)&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[gm_LocalPlayerSlot]), *(int*) (rows[i].rel + 0xb0), (*(char*)&gm_ActiveTownIndex)) != 0) {
					d2_EnterBuildingObjekt(rows[i].obj, -1, s_6b5c60);
				}
			}
		}
	} while (main_RunFrameLoop((void*) d2_OpenRathausGebInfo, 0x677c7) != 0);
	d2_DestroyForm(dlg);
}

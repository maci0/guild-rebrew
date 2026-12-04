#include "Develop/DieGildeAddOn/game/spiel.h"

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern unsigned char gm_ActiveTownIndex;
extern double g_6660d8;
extern double g_664ee8;
extern double g_6629a0;
extern char g_6811b0[];

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl cm_AppendCommandSyncField(unsigned char, unsigned char, short, void*);
void __cdecl cm_BeginPacketFieldDelta(char*, int);
void __cdecl cm_RequestModifyHealth(int, int);
void __cdecl cm_RequestChangeAttribute(void);
int __cdecl cm_SendSetAttribute(void);
int __cdecl cm_RequestMoveCredits(int, int, char, int);
int __cdecl cm_GetCommandStatus(int);
void __cdecl cm_StepCommandQueue(void);
void __cdecl d2_DestroyForm(int);
int __cdecl d2_CenterDialogWindows(int);
int __cdecl d2_SetForm(int, int);
int __cdecl d2_GetWindowListItem(int, int, int);
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetOverlayAnimation(int, int);
int __cdecl main_RunFrameLoop(void*, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_CheckActionBlocker(void*, int);
int __cdecl gm_CheckEntityStock(void*, int, char);
int __cdecl gm_AccumulateTyped2(char*);

typedef struct {
	int sel;
	int mode;
	int n;
} DivorceDlgSel;

#if defined(REBREW_GOLD)
#define DIVORCE_ACCEPT 0
#define DIVORCE_FORM ((char*) 0x62d4ac)
#define g_6660d8 0.12
#define g_664ee8 0.08
#define g_6629a0 (-0.04)
#define str_dollar_C g_6811b0
#else
#define DIVORCE_ACCEPT 2
#define DIVORCE_FORM "privillegien\\scheidung"
#endif

/* ADDRESS: GOLDTL 0x005d52d0 */
/* ADDRESS: GOLDDE 0x005b6b30 */
int __cdecl d2_RunDivorceAction(char* p)
{
	float w;
	DivorceDlgSel s;
	ENTITY_SLOT* obj;
	int dlg;
	int m;
	int x;
	int base;

	s.sel = -1;
	s.mode = 0;
	if (((ENTITY_SLOT*) p)->entity_state.u8 != 6 && ((ENTITY_SLOT*) p)->entity_state.u8 != 7) {
		if (((ENTITY_SLOT*) p)->f_194.s32 < 8) {
			return 0x22;
		}
		w = gm_CalcPersonWealth(((ENTITY_SLOT*) p)->entity_index.u16);
		s.n = gm_AccumulateTyped2(p);
		if ((float) s.n / w < g_6660d8) {
			return 0x22;
		}
		obj = gm_LookupEntityRecordById(((ENTITY_SLOT*) p)->f_5c);
		cm_RequestModifyHealth(((ENTITY_SLOT*) p)->entity_id.s32, -8);
		cm_BeginPacketFieldDelta(p, ((ENTITY_SLOT*) p)->entity_id.s32);
		cm_AppendCommandSyncField(4, 1, 0x5c, &s.sel);
		cm_RequestChangeAttribute();
		cm_BeginPacketFieldDelta((char *) obj, obj->entity_id.s32);
		cm_AppendCommandSyncField(4, 1, 0x5c, &s.sel);
		cm_AppendCommandSyncField(2, 1, 0x50, &s.sel);
		cm_RequestChangeAttribute();
		m = (w * g_664ee8);
		x = cm_RequestMoveCredits(obj->entity_id.s32, ((ENTITY_SLOT*) p)->entity_id.s32, gm_ActiveTownIndex, m);
		while (cm_GetCommandStatus(x) == 0) {
			cm_StepCommandQueue();
		}
		return 0x11;
	}
	w = gm_CalcPersonWealth(((ENTITY_SLOT*) p)->entity_index.u16);
	s.n = (w * g_664ee8);
	obj = gm_LookupEntityRecordById(((ENTITY_SLOT*) p)->f_5c);
	dlg = d2_LoadForm(0, 0, DIVORCE_FORM);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	base = 0x114 + (((ENTITY_SLOT*) p)->gender.u8 ? 0xa : 0);
	x = io_AppendText((char*) (0x1d8f), base + ((ENTITY_SLOT*) p)->is_active.u8, 8, s.n - (int) (w * g_6629a0), obj->entity_index.u16, obj->entity_index.u16);
	d2_GetWindowListItem(dlg, 1, x);
	d2_GetWindowListItem(dlg, 1, x + 1);
	d2_DialogButtonAction = -1;
	for (;;) {
		if (d2_DialogButtonAction != -1) {
			if (d2_DialogButtonAction == DIVORCE_ACCEPT) {
				if (d2_CheckActionBlocker(p, 8) == 0 || gm_CheckEntityStock(p, s.n, gm_ActiveTownIndex) == 0) {
					goto tail;
				}
				cm_RequestModifyHealth(((ENTITY_SLOT*) p)->entity_id.s32, -8);
				cm_BeginPacketFieldDelta(p, ((ENTITY_SLOT*) p)->entity_id.s32);
				cm_AppendCommandSyncField(4, 1, 0x5c, &s.sel);
				x = cm_SendSetAttribute();
				while (cm_GetCommandStatus(x) == 0) {
					cm_StepCommandQueue();
				}
				cm_BeginPacketFieldDelta((char *) obj, obj->entity_id.s32);
				cm_AppendCommandSyncField(4, 1, 0x5c, &s.sel);
				cm_AppendCommandSyncField(2, 1, 0x50, &s.sel);
				x = cm_SendSetAttribute();
				while (cm_GetCommandStatus(x) == 0) {
					cm_StepCommandQueue();
				}
				x = cm_RequestMoveCredits(obj->entity_id.s32, ((ENTITY_SLOT*) p)->entity_id.s32, gm_ActiveTownIndex, s.n);
				while (cm_GetCommandStatus(x) == 0) {
					cm_StepCommandQueue();
				}
				io_AppendText((char*) ((int) str_dollar_C));
				io_AppendText((char*) (0x1d90));
				d2_DialogCloseRequested = 1;
				s.mode = 0x81;
			} else if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
				s.mode = 2;
			}
		}
tail:
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
			s.mode = 2;
		}
		if (main_RunFrameLoop(d2_RunDivorceAction, 0x657c7) == 0) {
			break;
		}
	}
	d2_DestroyForm(dlg);
	return s.mode;
}

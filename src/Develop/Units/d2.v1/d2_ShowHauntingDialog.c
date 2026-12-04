#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/he_message_88.h"
extern char str_Locations_Friedhof_Friedhof[];
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern int d2_CurrentWindowId;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern int d2_DialogButtonAction;
extern int d2_CurrentElementId;
extern int io_RightButtonReleased;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int main_LoopFlags;
extern int g_14b556c;
extern int g_14b5574;
extern int g_14b5588;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern char gm_EntityIdField[];

void* __cdecl d2_OpenTargetPicker(void*, char*, int, int);
int __cdecl d3_EndCameraAndUiMode(void);
void __cdecl d2_InitPlayerBar(char*, int);
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
void __cdecl d2_InitWindowBounds(int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int, int, int);
#if defined(REBREW_GOLD)
void __cdecl d2_SetElementValue(int, int, int, int);
#define D2_SET_CONTROL_PROP d2_SetElementValue
#else
void __cdecl d2_CreateGuiWindow(int, int, int, int);
#define D2_SET_CONTROL_PROP d2_CreateGuiWindow
#endif
int __cdecl d2_GetControlValue(int);
int __cdecl d2_CheckActionBlocker(char*, int);
void __cdecl d2_ShowModalMessageBox(int, int);
typedef struct F8 {
	int mask;
	int b;
} F8;
/* SIZE 0x8 */
int __cdecl ai_FindEntityInFavorRange(char*, int, F8, int, float, int*);
int __cdecl cm_SendCopyEntityData(void*);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);
void __cdecl d2_RestoreHudAfterDialog(void);
void __cdecl sv_ClearObjectSelection(void);

/* ADDRESS: GOLDTL 0x0058f310 */
/* ADDRESS: GOLDDE 0x00574fd0 */
int __cdecl d2_ShowHauntingDialog(char* subject)
{
	int q[20];
	char req[0xf8];
	int flag;
	int b1;
	int b2;
	int b3;
	int n;

	int i;

	int id;
	int h;
	char* v;
	ENTITY_SLOT* hh;

	for (i = 0; i < 20; i++) {
		q[i] = 0;
	}
	for (i = 7; i < 15; i++) {
		q[i] = -1;
	}
	q[0] = 1;
	q[1] = 0x400;
	q[4] = 6;
	v = d2_OpenTargetPicker(q, (char*) g_14b5574, 0, 0);
	if (v == 0) {
		return d3_EndCameraAndUiMode();
	}
	d2_InitPlayerBar(subject, 0);
	h = d2_LoadForm(0, 0, (char*) &str_Locations_Friedhof_Friedhof);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 1);
	n = io_AppendText((char*) (0x4098), 0x4097, ((ENTITY_SLOT*) v)->entity_index.u16, ((ENTITY_SLOT*) v)->entity_index.u16);
	b1 = d2_GetWindowListItem(h, 1, n);
	d2_SetForm(h, 2);
	n = io_AppendText((char*) (0x4099));
	b2 = d2_GetWindowListItem(h, 2, n);
	b3 = d2_GetWindowListItem(h, 2, n + 1);
	D2_SET_CONTROL_PROP(b1, 4, 0xc, 4);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		} else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == b2) {
				flag = 0;
				n = d2_GetControlValue(b1);

				if (d2_CheckActionBlocker(((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gm_LocalPlayerSlot]), n) == 0) {
					flag = 1;
				}
				hh = 0;
				for (i = 0; i < 768; i++) {
					if (*(unsigned char*) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[i].unk_17c[0xc]) != 0) {
						hh = ((ENTITY_SLOT*) &((ENTITY_RECORD*)gm_EntitySlotTable)[i]);
						break;
					}
				}
				if (hh == 0) {
					d2_ShowModalMessageBox(g_14b556c, 0);
				} else if (flag == 0) {
					for (i = 0; i < 0x3e; i++) {
						*(int*) (req + i * 4) = 0;
					}
					req[4] = 0x88;
					req[0x36] = 2;
					((HE_MESSAGE_88*) req)->f_64 = n;
					((HE_MESSAGE_HEADER*) req)->f_8.s32 = *&((ENTITY_RECORD*)(gm_EntityIdField - 4))[*(unsigned short*) (subject + 0x27)].entity_id;
					((HE_MESSAGE_HEADER*) req)->f_c.s32 = *(int*) (subject + 1);
					((HE_MESSAGE_HEADER*) req)->f_28 = gm_GameTime;
					((HE_MESSAGE_HEADER*) req)->f_2c.s32 = gm_GameTimeHour;
					((HE_MESSAGE_HEADER*) req)->f_30 = gm_GameTimeSliceDword;
					((HE_MESSAGE_HEADER*) req)->f_34.s16 = gm_GameTimeTailWord;
					((HE_MESSAGE_88*) req)->f_5c = ((ENTITY_SLOT*) v)->entity_id.s32;
					((HE_MESSAGE_88*) req)->f_60 = hh->entity_id.s32;
					((HE_MESSAGE_HEADER*) req)->f_38 = hh->entity_id.s32;
					if (((ENTITY_SLOT*) v)->current_building.s32 != 0) {
						((HE_MESSAGE_88*) req)->f_58 = *(int*) (((ENTITY_SLOT*) v)->current_building.s32 + 1);
					} else if (((ENTITY_SLOT*) v)->home_building.s32 != 0) {
						((HE_MESSAGE_88*) req)->f_58 = *(int*) (((ENTITY_SLOT*) v)->home_building.s32 + 1);
					} else {
						F8 f;
						flag = -1;
						f.mask = 0x7b4c4a0;
						f.b = 0;
						ai_FindEntityInFavorRange(((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gm_LocalPlayerSlot]), 0, f, 0,
						    100.0f, &flag);
						((HE_MESSAGE_88*) req)->f_58 = flag;
					}
					id = cm_SendCopyEntityData(req);
					while (id != -1 && cm_GetCommandStatus(id) == 0) {
						main_RunFrameLoop(0, 0x20007);
					}
					main_LoopFlags = 0x677c7;
					d2_DialogCloseRequested = 1;
					d2_ShowModalMessageBox(g_14b5588, 0);
				}
			} else if (d2_CurrentElementId == b3) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_ShowHauntingDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
	return d3_EndCameraAndUiMode();
}

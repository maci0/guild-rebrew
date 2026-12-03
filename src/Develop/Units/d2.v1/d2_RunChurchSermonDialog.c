extern int d2_DialogCloseRequested;
extern int d2_CurrentElementId;
extern int io_RightButtonReleased;
#include <string.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"

#pragma pack(push, 1)
typedef struct tag7 {
	char a;
	char b;
	int id;
	char c;
} tag7;
#pragma pack(pop)
/* SIZE 0x7 */

/* packet body built for cm_SendCopyEntityData: church sermon (type 0x2b) */
typedef struct SERMON_ACTION_PKT {
	int f0;
	char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad37[0x25];
	char b5c;
	char pad5d[0x9b];
} SERMON_ACTION_PKT;
/* SIZE 0xf8 */

/* picture/text description passed to d2_BuildPersonStatusDesc and d2_DrawPersonCard */
typedef struct SERMON_TARGET_SEL {
	char* e;
	char pad4[0xc];
	int x;
	int y;
	char pad18[0x18];
	int f30;
	char pad34[4];
} SERMON_TARGET_SEL;
/* SIZE 0x38 */

#include "Develop/DieGildeAddOn/game/game_player.h"
extern char* gm_CityEntity;
extern int d2_CurrentWindowId;
extern char* d2_FileObjTable;
extern char* d2_CurrentWindow;
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/command/command.h"
extern char gm_EntityIdField[];
char str_dollar_C[] = "$C";
extern volatile int gm_GameTicks;
extern int d2_DialogButtonAction;
extern int gm_TargetPersonTypeMask;
extern int g_66601c;

unsigned short* __cdecl gm_QueryEntities(int container, int count, int arg, int arg2);
char* __cdecl cm_GetCommandResult(int rc);
int __cdecl cm_GetCommandStatus(int rc);
int __cdecl cm_AreQueuedCommandsDone(void);
int __cdecl cm_PollCommandQueue(void);
int __cdecl cm_ExecCommand(void);
int __cdecl cm_RequestAllocThemaPredigt(int entity_id, tag7 key);
int __cdecl cm_SendCopyEntityData(SERMON_ACTION_PKT* m);
int __cdecl cm_RequestChangeAttribute(void);
void __cdecl cm_BeginPacketFieldDelta(char* base, int entity_id);
int __cdecl cm_AppendPacketFieldDelta(unsigned char size, unsigned char count, unsigned short off, char* src);
char* __cdecl he_StartHandlungSearch(int kind, int first, int id, int arg, int entity_id);
char* __cdecl gm_LookupEntityRecordById(int description_id);
int __cdecl d2_LoadForm(int x, int y, char* title);
int __cdecl d2_SetOverlayAnimation(int a1, int a2);
void __cdecl d2_CenterDialogWindows(int dlg);
void __cdecl d2_DestroyForm(int dlg);
void __cdecl d2_SetForm(int dlg, int page);
int __cdecl d2_GetWindowListItem(int dlg, int page, int id);
void __cdecl d2_SetElementEnabled(int button, int state);
int __cdecl d2_ClearWindowChildren(int win, int keep);
void __cdecl d2_InitWindowBounds(int win);
int __cdecl io_AppendText(char*, ...);
int __cdecl main_RunFrameLoop(void* fn, int msg);
int __cdecl d2_CheckActionBlocker(char* house, int mode);
void __cdecl gm_ModifyHealth(int id, int amount);
int __cdecl d2_BuildPersonStatusDesc(SERMON_TARGET_SEL* sel);
int __cdecl d2_DrawPersonCard(int x, int y, int win, int id, SERMON_TARGET_SEL* sel, int flag);
int __cdecl io_FormatTextBuffer(char* buf, int id, ...);
char* __cdecl d2_OpenTargetPicker(void* m, char* text, int a2, int a3);
int __cdecl gm_RandomMod(unsigned short range);
void __cdecl d3_EndCameraAndUiMode(void);

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
void __cdecl d2_UpdateWindowSpriteBounds(int);
void __cdecl d2_SetElementEnabledVisibility(int, int);
#define SERMON_FORM ((char*)0x62bf4c)
#define SERMON_BOUNDS d2_UpdateWindowSpriteBounds
#define SERMON_ENABLED d2_SetElementEnabledVisibility
#define SERMON_TIME (*(pos14_7f4c00*)0x770ae0)
#define SERMON_CITY_ID ((*(ENTITY_SLOT**)0x6f1bf8)->entity_id.s32)
#define SERMON_CLEAR ((char*)0x602548)
/* Preserve the existing volatile clock contract at Gold's native address. */
#define SERMON_TICKS (*(volatile int*)0x6333cc)
#define SERMON_WIDTH ((*(GOLD_GUI_WINDOW**)0x6ed980)->width)
#define SERMON_FILES (*(char**)0x6ed918)
#define SERMON_PLAYER ((char*)&((ENTITY_SLOT*)0x770b80)[gm_LocalPlayerSlot])
#define SERMON_PLAYER_ID (((ENTITY_SLOT*)0x770b80)[gm_LocalPlayerSlot].entity_id.s32)
#define SERMON_MASK (*(int*)0x5eed68)
#define SERMON_FILTER (*(int*)0x5eed6c)
#else
#define SERMON_FORM "Locations\\Kirche\\Predigt"
#define SERMON_BOUNDS d2_InitWindowBounds
#define SERMON_ENABLED d2_SetElementEnabled
#define SERMON_TIME gm_GameTime
#define SERMON_CITY_ID (*(int*)(gm_CityEntity + 4))
#define SERMON_CLEAR str_dollar_C
#define SERMON_TICKS gm_GameTicks
#define SERMON_WIDTH (*(int*)(d2_CurrentWindow + 0xc))
#define SERMON_FILES d2_FileObjTable
#define SERMON_PLAYER ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gm_LocalPlayerSlot])
#define SERMON_PLAYER_ID (((ENTITY_RECORD*)(gm_EntityIdField - 4))[gm_LocalPlayerSlot].entity_id)
#define SERMON_MASK gm_TargetPersonTypeMask
#define SERMON_FILTER g_66601c
#endif
#define SERMON_BUILDING_ID (((BUILDING_RECORD*)building)->entity_id.s32)
#define SERMON_OWNER (((BUILDING_RECORD*)building)->slot_index.u16)
#define SERMON_INVENTORY (((BUILDING_RECORD*)building)->f_5d.s32)
#define SERMON_OBJECT_ID (((OBJECT_INSTANCE*)obj)->entity_id.s32)

/* ADDRESS: GOLD 0x005a2fb0 */
/* ADDRESS: GOLDTL 0x005ac2d0 */
/* ADDRESS: GOLDDE 0x00590de0 */
void __cdecl d2_RunChurchSermonDialog(char* building)
{
	SERMON_ACTION_PKT pkt;
	char text[0x20];
	char pkt2[0x50];
	SERMON_TARGET_SEL sel;
	int prev;
	int btnState0;
	int btnState2;
	int btnState1;
	char* info;
	int btnCancel;
	char* unit;
	int state;
	int flag;
	char* obj;
	int rc;
	int dlg;
	int i;

	btnState1 = 0;
	btnState2 = 0;
	btnCancel = 0;
	btnState0 = 0;
	if (building == 0) {
		return;
	}
	if (SERMON_OWNER == 0xffff) {
		return;
	}
	if (SERMON_OWNER != gm_LocalPlayerSlot) {
		return;
	}
	obj = (char*) gm_QueryEntities(SERMON_INVENTORY, 1, 0, 0x1b5);
	if (obj == 0) {
		tag7 t;

		t.a = -1;
		t.b = -1;
		t.id = -1;
		obj = cm_GetCommandResult(cm_RequestAllocThemaPredigt(SERMON_BUILDING_ID, t));
		while (cm_AreQueuedCommandsDone() == 0) {
			cm_FlushCommandQueue();
			cm_PollCommandQueue();
			cm_ExecCommand();
		}
	}
	unit = he_StartHandlungSearch(2, 0, 0x2b, 3, SERMON_BUILDING_ID);
	if (unit == 0) {
		pkt.b4 = 0x2b;
		pkt.pos = SERMON_TIME;
		pkt.b36 = 2;
		pkt.f8 = SERMON_CITY_ID;
		pkt.fc = SERMON_BUILDING_ID;
		pkt.b5c = 0;
		rc = cm_SendCopyEntityData(&pkt);
		while (rc != -1 && cm_GetCommandStatus(rc) == 0) {
			main_RunFrameLoop((void*) 0, 0x677c7);
		}
		unit = cm_GetCommandResult(rc);
	}
	info = 0;
	if (obj[0x22] == 0) {
		state = 0;
	} else if (obj[0x1c] != -1 && obj[0x1d] != -1
	    && (info = gm_LookupEntityRecordById(*(int*) (obj + 0x1e))) != 0) {
		state = 2;
	} else {
		state = 1;
	}
	dlg = d2_LoadForm(0, 0, SERMON_FORM);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	SERMON_BOUNDS(d2_CurrentWindowId);
	flag = 1;
	d2_DialogButtonAction = -1;
	prev = SERMON_TICKS;
	do {
		if ((unsigned int) (SERMON_TICKS - prev) > 0x64 && state != 3) {
			flag = 1;
			prev = SERMON_TICKS;
			obj = (char*) gm_QueryEntities(SERMON_INVENTORY, 1, 0, 0x1b5);
			if (obj == 0 || SERMON_OWNER != gm_LocalPlayerSlot) {
				state = 3;
				flag = 0;
				goto post;
			}
			if (obj[0x22] == 0) {
				state = 0;
			} else if (obj[0x1c] != -1 && obj[0x1d] != -1
			    && *(int*) (obj + 0x1e) != -1) {
				info = gm_LookupEntityRecordById(*(int*) (obj + 0x1e));
				if (info != 0) {
					state = 2;
				} else {
					state = 1;
				}
			}
		} else if (flag == 0) {
			goto post;
		}
		if (state == 3) {
			goto post;
		}
		btnState0 = -1;
		btnState2 = -1;
		btnState1 = -1;
		btnCancel = -1;
		if (state == 0) {
			d2_SetForm(dlg, 1);
			io_AppendText((char*) ((int) SERMON_CLEAR));
			io_AppendText((char*) (0x19a5), 1, unit + 0x52);
			d2_SetForm(dlg, 2);
			io_AppendText((char*) ((int) SERMON_CLEAR));
			i = io_AppendText((char*) (0x19a6));
			btnState0 = d2_GetWindowListItem(dlg, 2, i);
			btnCancel = d2_GetWindowListItem(dlg, 2, i + 1);
		} else if (state == 1) {
			d2_SetForm(dlg, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText((char*) ((int) SERMON_CLEAR));
			io_AppendText((char*) (0x19a0), unit + 0x52);
			d2_SetForm(dlg, 2);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText((char*) ((int) SERMON_CLEAR));
			i = io_AppendText((char*) (0x19a1));
			btnState1 = d2_GetWindowListItem(dlg, 2, i);
			btnCancel = d2_GetWindowListItem(dlg, 2, i + 1);
			if (*(int*) (unit + 0x70) > 0) {
				SERMON_ENABLED(btnState1, 0);
			} else {
				SERMON_ENABLED(btnState1, 1);
			}
		} else if (state == 2) {
			d2_SetForm(dlg, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText((char*) ((int) SERMON_CLEAR));
			io_AppendText((char*) (0x198e), unit + 0x52, obj[0x1c] + 0x1990,
			    obj[0x1d] + 0x1998, *(unsigned short*) info);
			sel.x = SERMON_WIDTH / 2 - *(short*) (SERMON_FILES + 0x1ebd8) / 2;
			sel.y = 0xc3;
			sel.f30 = 1;
			sel.e = info;
			d2_BuildPersonStatusDesc(&sel);
			d2_DrawPersonCard(sel.x, sel.y, d2_CurrentWindowId, 0x54, &sel, 1);
			d2_SetForm(dlg, 2);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText((char*) ((int) SERMON_CLEAR));
			i = io_AppendText((char*) (0x198f));
			btnState2 = d2_GetWindowListItem(dlg, 2, i);
			btnCancel = d2_GetWindowListItem(dlg, 2, i + 1);
			if (*(int*) (unit + 0x70) > 0) {
				SERMON_ENABLED(btnState2, 0);
			} else {
				SERMON_ENABLED(btnState2, 1);
			}
		}
		flag = 0;
	post:
		if (io_RightButtonReleased != 0 || state == 3) {
			d2_DialogCloseRequested = 1;
		} else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btnState0) {
				if (d2_CheckActionBlocker(SERMON_PLAYER, 1) != 0) {
					char v12;

					v12 = 1;
					gm_ModifyHealth(SERMON_PLAYER_ID, -1);
					cm_BeginPacketFieldDelta(obj, SERMON_OBJECT_ID);
					cm_AppendPacketFieldDelta(1, 1, 0x22, &v12);
					rc = cm_RequestChangeAttribute();
					flag = 1;
					state = 1;
					while (rc != -1 && cm_GetCommandStatus(rc) == 0) {
						main_RunFrameLoop((void*) 0, 0x677c7);
					}
				}
			} else if (d2_CurrentElementId == btnState1) {
				memset(pkt2, 0, 0x50);
				*(int*) (pkt2 + 4) = 0x400;
				*(int*) (pkt2 + 0x10) = 6;
				*(int*) (pkt2 + 8) = SERMON_MASK;
				*(int*) (pkt2 + 0xc) = SERMON_FILTER;
				io_FormatTextBuffer(text, 0x19a2);
				info = d2_OpenTargetPicker(pkt2, text, 0, 0);
				obj = (char*) gm_QueryEntities(SERMON_INVENTORY, 1, 0, 0x1b5);
				if (info != 0 && *(int*) (info + 4) != -1 && obj != 0) {
					char v15;
					char v16;

					v15 = gm_RandomMod(8);
					v16 = gm_RandomMod(8);
					cm_BeginPacketFieldDelta(obj, SERMON_OBJECT_ID);
					cm_AppendPacketFieldDelta(4, 1, 0x1e, info + 4);
					cm_RequestChangeAttribute();
					cm_BeginPacketFieldDelta(obj, SERMON_OBJECT_ID);
					cm_AppendPacketFieldDelta(1, 1, 0x1c, &v15);
					cm_RequestChangeAttribute();
					cm_BeginPacketFieldDelta(obj, SERMON_OBJECT_ID);
					cm_AppendPacketFieldDelta(1, 1, 0x1d, &v16);
					rc = cm_RequestChangeAttribute();
					state = 2;
					flag = 1;
					while (rc != -1 && cm_GetCommandStatus(rc) == 0) {
						main_RunFrameLoop((void*) 0, 0x677c7);
					}
				}
			} else if (d2_CurrentElementId == btnState2) {
				char c1;
				char c2;
				int id;

				c1 = -1;
				c2 = -1;
				id = -1;
				cm_BeginPacketFieldDelta(obj, SERMON_OBJECT_ID);
				cm_AppendPacketFieldDelta(4, 1, 0x1e, (char*) &id);
				cm_RequestChangeAttribute();
				cm_BeginPacketFieldDelta(obj, SERMON_OBJECT_ID);
				cm_AppendPacketFieldDelta(1, 1, 0x1c, &c1);
				cm_RequestChangeAttribute();
				cm_BeginPacketFieldDelta(obj, SERMON_OBJECT_ID);
				cm_AppendPacketFieldDelta(1, 1, 0x1d, &c2);
				rc = cm_RequestChangeAttribute();
				flag = 1;
				state = 1;
				while (rc != -1 && cm_GetCommandStatus(rc) == 0) {
					main_RunFrameLoop((void*) 0, 0x677c7);
				}
			} else if (d2_CurrentElementId == btnCancel) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunChurchSermonDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
unsigned char _dpad_681114[24] = {
    0x54, 0x52, 0x41, 0x45, 0x47, 0x45, 0x5f, 0x56, 0x45, 0x52, 0x47, 0x41, 0x42, 0x45, 0x5f, 0x48,
    0x53, 0x5f, 0x25, 0x2e, 0x32, 0x64, 0x00, 0x00
};
unsigned char _dpad_68112d[3] = {
    0x4e, 0x00, 0x00
};
unsigned char _dpad_681131[15] = {
    0x70, 0x65, 0x63, 0x69, 0x61, 0x6c, 0x5c, 0x6d, 0x69, 0x73, 0x73, 0x69, 0x6f, 0x6e, 0x00
};
unsigned char _dpad_681141[11] = {
    0x69, 0x61, 0x5b, 0x25, 0x73, 0x5d, 0x24, 0x4e, 0x00, 0x00, 0x00
};
unsigned char _dpad_68114d[23] = {
    0x70, 0x65, 0x63, 0x69, 0x61, 0x6c, 0x5c, 0x43, 0x48, 0x4f, 0x4f, 0x53, 0x45, 0x5f, 0x4d, 0x49,
    0x53, 0x53, 0x49, 0x4f, 0x4e, 0x00, 0x00
};
unsigned char _dpad_681165[7] = {
    0x69, 0x74, 0x5b, 0x25, 0x73, 0x5d, 0x00
};
unsigned char _dpad_68116e[66] = {
    0x6e, 0x75, 0x5c, 0x43, 0x48, 0x4f, 0x4f, 0x53, 0x45, 0x48, 0x49, 0x53, 0x54, 0x4f, 0x52, 0x59,
    0x00, 0x00, 0x5f, 0x41, 0x55, 0x46, 0x54, 0x52, 0x41, 0x45, 0x47, 0x45, 0x5f, 0x45, 0x52, 0x46,
    0x4f, 0x4c, 0x47, 0x5f, 0x48, 0x53, 0x5f, 0x25, 0x2e, 0x32, 0x64, 0x00, 0x00, 0x00, 0x41, 0x55,
    0x46, 0x54, 0x52, 0x41, 0x45, 0x47, 0x45, 0x5f, 0x41, 0x4c, 0x4c, 0x47, 0x45, 0x4d, 0x45, 0x49,
    0x4e, 0x00
};


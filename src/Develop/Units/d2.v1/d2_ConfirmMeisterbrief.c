#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"


void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)





// SIZE 0xe

typedef struct
{
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	pos14_7f4c00 name;
	unsigned char x36;
	char pad37[0x21];
	unsigned char x58;
	char pad59[3];
	int x5c;
	int x60;
	char pad64[0x94];
} Packet;
// SIZE 0xf8

typedef struct
{
	int x0;
	int x4;
	char pad8[0x214];
} Player;
// SIZE 0x21c

typedef struct
{
	char pad0[0x223];
	unsigned char x223;
	char pad224[0x29];
} Shop;
// SIZE 0x24d

#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned char* lpGebaeudePROT;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char* sv_SelectedBuilding;
extern char s_6aca6c[];

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetForm(int, int);
void __cdecl d2_InitWindowBounds(int);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetOverlayAnimation(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int, int, int);
char* __cdecl he_StartHandlungSearch(int, int, int, int, int);
char* __cdecl he_fn_Handlung(void);
int __cdecl gm_CheckEntityType(unsigned char*);
int __cdecl cm_SendCopyEntityData(Packet*);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl d2_ResetSelectionAndInput(void);
int __cdecl d2_ShowModalMessageBox(char*, int);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);

/* ADDRESS: GOLDDE 0x005b0540 */
void __cdecl d2_ConfirmMeisterbrief(unsigned char* obj, int mode)
{
	int btn2;
	int btn1;
	Packet pkt;
	char buf[0x200];
	int dlg;
	int s;
	char* p;

	btn2 = -1;
	dlg = d2_LoadForm(0, 0, s_6aca6c);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	switch (mode) {
	case 0x20:
		s = io_AppendText((char*) (0x1938));
		btn1 = d2_GetWindowListItem(dlg, 1, s);
		btn2 = d2_GetWindowListItem(dlg, 1, s + 1);
		break;
	case 0x10:
		io_AppendText((char*) (0x1949));
		io_AppendText((char*) (0x194b));
		btn1 = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x194d)));
		break;
	default:
		d2_DestroyForm(dlg);
		return;
	}
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btn1) {
				for (p = he_StartHandlungSearch(2, 0, 7, 3, *(int*) (obj + 1)); p != 0; p = he_fn_Handlung()) {
					if (p[0xac] == 0) {
						break;
					}
				}
				if (p == 0) {
					memset(&pkt, 0, sizeof(pkt));
					pkt.type = 7;
					pkt.x8 = (*(int*)&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id);
					pkt.xc = *(int*) (obj + 1);
					pkt.x36 = 1;
					pkt.name = (*(pos14_7f4c00*)&gm_GameTime);
					pkt.x5c = 1;
					if (gm_CheckEntityType(obj) != 0) {
						pkt.x60 = -1;
					}
					else {
						pkt.x60 = *(int*) (sv_SelectedBuilding + 2);
					}
					pkt.x58 = 0;
					cm_SendCopyEntityData(&pkt);
					io_FormatTextBuffer(buf, 0x1939, ((BUILDING_PROTOTYPE*)lpGebaeudePROT)[obj[0]].worker_kind[0] + 0x130);
					d2_ResetSelectionAndInput();
					d2_ShowModalMessageBox(buf, 0);
				}
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == btn2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_ConfirmMeisterbrief, 0x677c7) != 0);
	d2_DestroyForm(dlg);
}

#include "Develop/client_types.h"






// SIZE 0xe

#include "Develop/DieGildeAddOn/game/he_action_record.h"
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
	char pad37;
	int ids[8];
	int x58;
	int x5c;
	char pad60[0x98];
} Packet;
// SIZE 0xf8

typedef struct
{
	unsigned short x0;
	char pad2[2];
	int x4;
	char pad8[0x180];
	unsigned char x188;
	char pad189[0x93];
} Player;
// SIZE 0x21c

#include "Develop/DieGildeAddOn/game/entity_record.h"
extern char* ch_ContextCharacters[32];
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern int g_14abc44;
extern int d2_DialogButtonAction;
extern int d2_CurrentElementId;
extern int io_RightButtonReleased;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char* d2_VisitedBuilding;
extern char s_6aa490[];

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int, int, int);
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int, int, int, int, int);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);
int __cdecl cm_SendCopyEntityData(Packet*);
void __cdecl d3snd_PlayWorkerOrderVoice(void);
int __cdecl d2_ShowModalMessageBox(int, int);
void __cdecl he_AssignActionSlot(int, int, int, char*);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);

/* ADDRESS: GOLDDE 0x00592850 */
int __cdecl d2_OpenTaschendiebstahlDialog(int unused, char* e)
{
	int r;
	int btn1;
	int btn2;
	Packet pkt;
	int dlg;
	int s;
	char* p;
	int n;
	int i;

	r = 0;
	dlg = d2_LoadForm(0, 0, s_6aa490);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	s = io_AppendText((char*) (0x19ee), *(unsigned short*) (e + 0x27), e);
	btn1 = d2_GetWindowListItem(dlg, 1, s);
	btn2 = d2_GetWindowListItem(dlg, 1, s + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btn1) {
				for (p = he_StartHandlungSearch(3, 0, 0x49, 2, *(unsigned short*) (d2_VisitedBuilding + 0x27), 3, *(int*) (d2_VisitedBuilding + 1)); p != 0; p = he_fn_Handlung()) {
					if (((HE_ACTION_RECORD*) p)->f_ac.s32 == *(int*) (e + 1)) {
						break;
					}
				}
				if (p == 0) {
					pkt.type = 0x49;
					pkt.x8 = (*&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[*(unsigned short*) (d2_VisitedBuilding + 0x27)].entity_id);
					pkt.xc = *(int*) (d2_VisitedBuilding + 1);
					pkt.name = (*&gm_GameTime);
					pkt.x36 = 1;
					pkt.x58 = *(int*) (e + 1);
					pkt.x5c = *(int*) (d2_VisitedBuilding + 1);
					for (i = 0; i < 8; i++) {
						pkt.ids[i] = -1;
					}
					n = 0;
					for (i = 0; i < 32; i++) {
						if (n >= 8) {
							break;
						}
						if (((Player**)ch_ContextCharacters)[i] != 0 && ((Player**)ch_ContextCharacters)[i]->x188 != 0) {
							pkt.ids[n] = ((Player**)ch_ContextCharacters)[i]->x4;
							n++;
						}
					}
					if (n == 0) {
						d2_ShowModalMessageBox(g_14abc44, 0);
					}
					else {
						r = 1;
						cm_SendCopyEntityData(&pkt);
						d3snd_PlayWorkerOrderVoice();
						d2_DialogCloseRequested = 2;
					}
				}
				else {
					r = 1;
					d2_DialogCloseRequested = 2;
					for (i = 0; i < 32; i++) {
						if (((Player**)ch_ContextCharacters)[i] != 0 && ((Player**)ch_ContextCharacters)[i]->x188 != 0) {
							he_AssignActionSlot(0, 0, ((Player**)ch_ContextCharacters)[i]->x0, p);
						}
					}
				}
			}
			else if (d2_CurrentElementId == btn2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_OpenTaschendiebstahlDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return r;
}

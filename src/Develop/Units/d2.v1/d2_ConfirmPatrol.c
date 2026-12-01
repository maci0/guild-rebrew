#include "Develop/client_types.h"



#include <string.h>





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
	char pad37;
	int ids[6];
	char pad50[8];
	char str[0x20];
	int x78;
	int x7c;
	char pad80[0x78];
} Packet;
// SIZE 0xf8

typedef struct
{
	int x0;
	int x4;
	char pad8[0x180];
	unsigned char x188;
	char pad189[0x93];
} Player;
// SIZE 0x21c

extern char gm_EntitySlotTable[];
extern char* ch_ContextCharacters[32];
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern int g_14abc98;
extern int d2_DialogButtonAction;
extern int d2_CurrentElementId;
extern int io_RightButtonReleased;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char* d2_VisitedBuilding;
extern char* sv_SelectedBuilding;
extern char s_6ab348[];

int __cdecl d2_ShowModalMessageBox(int, int);
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int, int, int);
int __cdecl cm_SendCopyEntityData(Packet*);
void __cdecl d3snd_PlayWorkerOrderVoice(void);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);

/* ADDRESS: GOLDDE 0x005941f0 */
int __cdecl d2_ConfirmPatrol(int unused, char* str)
{
	int btn2;
	int btn1;
	Packet pkt;
	int i;
	int n;
	int dlg;
	int s;

	if (str == 0) {
		return 0;
	}
	for (i = 0; i < 768; i++) {
		if (((Player*)gm_EntitySlotTable)[i].x188 != 0) {
			break;
		}
	}
	if (i >= 768) {
		d2_ShowModalMessageBox(g_14abc98, 0);
		return 0;
	}
	dlg = d2_LoadForm(0, 0, s_6ab348);
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	s = io_AppendText((char*) (0x1a70));
	btn1 = d2_GetWindowListItem(dlg, 1, s);
	btn2 = d2_GetWindowListItem(dlg, 1, s + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btn1) {
				pkt.type = 0x65;
				pkt.x8 = ((Player*)gm_EntitySlotTable)[gm_LocalPlayerSlot].x4;
				pkt.xc = *(int*) (d2_VisitedBuilding + 1);
				pkt.name = (*(pos14_7f4c00*)&gm_GameTime);
				pkt.x36 = 2;
				strcpy(pkt.str, str);
				for (i = 0; i < 6; i++) {
					pkt.ids[i] = -1;
				}
				n = 0;
				pkt.x78 = *(int*) (d2_VisitedBuilding + 1);
				pkt.x7c = *(int*) (sv_SelectedBuilding + 2);
				for (i = 0; i < 32; i++) {
					if (n >= 6) {
						break;
					}
					if (((Player**)ch_ContextCharacters)[i] != 0 && ((Player**)ch_ContextCharacters)[i]->x188 != 0) {
						pkt.ids[n] = ((Player**)ch_ContextCharacters)[i]->x4;
						n++;
					}
				}
				if (n != 0) {
					cm_SendCopyEntityData(&pkt);
					d3snd_PlayWorkerOrderVoice();
				}
				d2_DialogCloseRequested = 2;
			}
			else if (d2_CurrentElementId == btn2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_ConfirmPatrol, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return 0;
}

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)
/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */

/* SIZE 0xe */

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	pos14_7f4c00 name;
	unsigned char x36;
	char pad37[0x21];
	int x58;
	int x5c;
	int x60;
	char pad64[0xc];
	int x70;
	char pad74[0x84];
} Packet;
/* SIZE 0xf8 */

typedef struct {
	unsigned char x0;
	char pad1[0x24c];
} Shop;
/* SIZE 0x24d */

typedef struct {
	unsigned short x0;
	char pad2[2];
	int x4;
	char pad8[0x174];
	char* x17c;
	char pad180[8];
	unsigned char x188;
	char pad189[0x93];
} Player;
/* SIZE 0x21c */

extern unsigned char* lpGebaeudePROT;
extern char* d2_CurrentWindow;
extern int gm_GameTicks;
extern int io_RightButtonReleased;
extern int g_14abc44;
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
extern char* sv_SelectedBuilding;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */

extern char gm_EntitySlotTable[];
extern char gm_EntityIdField[];
extern char s_6aa194[];
extern char s_6ac79c[];
extern char s_6ac7dc[];
extern char s_6ac7ec[];
extern char s_6ac7fc[];
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

void d2_SetBackgroundTexture(const char*, int);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_DestroyForm(int);
void d2_SetElementEnabled(int, int);
void d2_SetForm(int, int);
int cm_SendCopyEntityData(Packet*);
int main_RunFrameLoop(void*, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, int, int);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int, int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int io_AppendText(char*, ...);
void io_FormatTextBuffer(char*, int, ...);
int d2_ShowModalMessageBox(char*, int);
void d2_InitPlayerBar(unsigned char*, int);
int sv_ClearObjectSelection(void);
void d2_DrawPanelFrame(int, int, int);

#if defined(REBREW_GOLD)
#define WINDOW_FADE_OFFSET 0x394
#else
#define WINDOW_FADE_OFFSET 0x3a4
#endif

/* ADDRESS: GOLDTL 0x005c79a0 */
/* ADDRESS: GOLDDETL 0x005a9840 */
/* ADDRESS: GOLD 0x005bbb50 */
/* ADDRESS: GOLDDE 0x005bba00 */
void d2_RunWorkerTrainingDialog(unsigned char* obj)
{
	unsigned char _mk_53 = 0x6c;
	int _t925;
	char buf[0x800];
	Packet pkt;
	int out[9];

	int btnA;
	int btnB;
	int btnC;
	int dlg;
	unsigned int start;
	int cnt2;
	int cnt3;
	int cnt6c;
	int sum;
	int i;
	double alpha;
	int hwnd;
	BUILDING_PROTOTYPE* t;
	int j;
	HE_ACTION_RECORD* p;
	ENTITY_SLOT* e;

	btnB = 0;
	btnA = 0;
	btnC &= 0;
	t = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[obj[0]];
	dlg = d2_LoadForm(0, 0, s_6ac79c);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x72f, 0);
	d2_SetForm(dlg, 3);
	io_AppendText((char*) (0x1a46));
	d2_InitPlayerBar(obj, 1);
	d2_SetForm(dlg, 2);
	hwnd = d2_CurrentWindowId;
	d2_CreateItemRowControls(0, 0x762, out, hwnd);
	d2_CreateItemRowControls(1, 0x763, out + 3, hwnd);
	_t925 = out + 6;
	d2_CreateItemRowControls(2, 0x764, _t925, hwnd);
	d2_SetForm(dlg, 1);
	if (!((*t).category != 4 && t->category != 0x10)) {
		d2_SetBackgroundTexture(s_6ac7fc, *(int*) d2_CurrentWindow);
	}
	else {
		d2_SetBackgroundTexture(s_6ac7ec, *(int*) d2_CurrentWindow);
	}
	*(int*) (d2_CurrentWindow + WINDOW_FADE_OFFSET) = 0;
	start = gm_GameTicks;
	if (gm_QueryEntities(*(int*) (obj + 0x5d), 2, 6, 0, 0x35) != 0) {
		btnA = 1;
	}
	if (gm_QueryEntities(*(int*) (obj + 0x5d), 2, 6, 0, 0x34) != 0) {
		btnB = 1;
	}
	if ((t->category == 4) && !((t->category == 0x10) && !(t->category == 4))) {
		if (gm_QueryEntities(*(int*) (obj + 0x5d), 2, 6, 0, 0x5d) != 0) {
			btnC = 1;
		}
	}
	else if ((t->category == 0x10) && !(t->category == 4)) {
		if (gm_QueryEntities(*(int*) (obj + 0x5d), 2, 6, 0, 0x5e) != 0) {
			btnC = 1;
		}
	}
	else {
		btnC = 1;
	}
	if (btnA) {
		d2_SetElementEnabled(out[0], 1);
	}
	else {
		d2_SetElementEnabled(out[0], 0);
	}
	if (btnB) {
		d2_SetElementEnabled(out[3], 1);
	}
	else {
		d2_SetElementEnabled(out[3], 0);
	}
	if (btnC) {
		d2_SetElementEnabled(out[6], 1);
	}
	else {
		d2_SetElementEnabled(out[6], 0);
	}
	for (;;) {
		d2_SetForm(dlg, 1);
		i = gm_GameTicks - start;
		alpha = (double) (unsigned int) i * 0.0013333333333333333;
		if (!(alpha < 0.4)) {
			alpha = 0.4;
		}
		*(float*) (d2_CurrentWindow + WINDOW_FADE_OFFSET) = alpha;

		if (io_RightButtonReleased != 0) {
			if (CountDisplayCounters() == 0) {
				d2_DialogCloseRequested = 1;
			}
			else {
				sv_ClearObjectSelection();
			}
		}
		cnt2 = 0;
		cnt3 = 0;
		p = he_StartHandlungSearch(2, 0, 0x16, 3, *(int*) (obj + 1));
		if (p != 0) {
			while (p != 0) {
				if (p->f_ac.c == 2) {
					cnt2++;
				}
				else if (p->f_ac.c == 3) {
					cnt3++;
				}
				p = he_fn_Handlung();
			}
		}
		cnt6c = 0;
		p = he_StartHandlungSearch(2, 0, _mk_53, 3, *(int*) (obj + 1));
		while (p != 0) {
			cnt6c++;
			p = he_fn_Handlung();
		}
		hwnd = d2_CurrentWindowId;
		d2_CurrentWindowId = out[2];
		io_AppendText((s_6aa194), cnt2, 0x51e, 0x1a47, 0x16b9);
		d2_CurrentWindowId = out[5];
		io_AppendText((s_6aa194), cnt3, 0x51e, 0x1a47, 0x16ba);
		d2_CurrentWindowId = out[8];
		io_AppendText((s_6ac7dc), cnt6c, 0x51e, 0x1a48);
		if (d2_DialogButtonAction != -1 && CountDisplayCounters() != 0) {
			for (i = 0; i < 3; i++) {
				if (out[i * 3] != -1 && d2_CurrentElementId == out[i * 3]) {
					sum = cnt2 + cnt3;
					/* the ternary keeps VC6 from strength-reducing out[i * 3] */
					if (i != 0 ? i != 1 && 1 : 0) {
						for (j = 0; j < 0x300; j++) {
							if (sum >= 3) {
								break;
							}
							if (((Player*) gm_EntitySlotTable)[j].x188 != 0) {
								pkt.type = 0x6c;
								pkt.x8 = *(int*) (gm_EntityIdField + *(unsigned short*) (obj + 0x27) * 0x21c);
								pkt.xc = *(int*) (obj + 1);
								pkt.name = *&gm_GameTime;
								pkt.x36 = 1;
								pkt.x58 = ((Player*) gm_EntitySlotTable)[j].x4;
								if (sv_SelectedBuilding != 0 && *(unsigned short*) sv_SelectedBuilding != 0xfd) {
									pkt.x70 = *(int*) (sv_SelectedBuilding + 2);
								}
								else {
									pkt.x70 = -1;
								}
								he_AssignActionSlot(obj, 0, ((Player*) gm_EntitySlotTable)[j].x0, 0);
								cm_SendCopyEntityData(&pkt);
								sum++;
							}
						}
					}
					else {
						for (j = 0; j < 0x300; j++) {
							if (((Player*) gm_EntitySlotTable)[j].x188 != 0) {
								memset(&pkt, 0, sizeof(pkt));
								if (((Player*) gm_EntitySlotTable)[j].x17c != 0 &&
									*((Player*) gm_EntitySlotTable)[j].x17c == 0x16) {
									sum--;
								}
								if (sum >= 3) {
									sum = 4;
									break;
								}
								pkt.type = 0x16;
								pkt.x8 = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
								pkt.xc = *(int*) (obj + 1);
								pkt.name = *&gm_GameTime;
								pkt.x36 = 1;
								if (sv_SelectedBuilding != 0) {
									pkt.x60 = *(int*) (sv_SelectedBuilding + 2);
								}
								else {
									pkt.x60 = -1;
								}
								pkt.x5c = ((Player*) gm_EntitySlotTable)[j].x4;
								*(char*) &pkt.x58 = (i != 0) + 2;
								he_AssignActionSlot(obj, 0, ((Player*) gm_EntitySlotTable)[j].x0, 0);
								cm_SendCopyEntityData(&pkt);
								sum++;
							}
						}
					}
					if (sum == 0) {
						d2_ShowModalMessageBox((char*) g_14abc44, sum);
					}
					else {
						d3snd_PlayWorkerOrderVoice();
						sv_ClearObjectSelection();
						if (sum > 3) {
							io_FormatTextBuffer(buf, 0x1a4a, 3);
							d2_ShowModalMessageBox(buf, 0);
						}
						break;
					}
				}
			}
		}
		else if (d2_DialogButtonAction != -1 && CountDisplayCounters() == 0) {
			for (i = 0; i < 3; i++) {
				if (out[i * 3] != -1 && d2_CurrentElementId == out[i * 3]) {
					if (i != 2) {
						int target = (i != 0) + 2;
						for (p = he_StartHandlungSearch(2, 0, 0x16, 3, *(int*) (obj + 1)); p != 0;
							 p = he_fn_Handlung()) {
							if (p->f_ac.u8[0] == target) {
								e = gm_LookupEntityRecordById(p->f_b0);
								if (e != 0) {
									e->selected = 1;
								}
							}
						}
					}
					else {
						for (p = he_StartHandlungSearch(2, 0, 0x6c, 3, *(int*) (obj + 1)); p != 0;
							 p = he_fn_Handlung()) {
							e = gm_LookupEntityRecordById(p->f_ac.s32);
							if (e != 0) {
								e->selected = 1;
							}
						}
					}
					break;
				}
			}
		}
		if (main_RunFrameLoop((void*) d2_RunWorkerTrainingDialog, 0x677c7) == 0) {
			d2_RestoreHudAfterDialog();
			d2_DestroyForm(dlg);
			d3_EndCameraAndUiMode();
			sv_ClearObjectSelection();
			return;
		}
	}
}

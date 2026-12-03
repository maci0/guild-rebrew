extern char gm_EntitySlotTable[];
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
extern unsigned char gm_ActiveTownIndex;
extern int d2_CurrentWindowId;
extern int gm_GameTime;
extern int io_RightButtonReleased;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int d2_DialogButtonAction;
extern int d2_CurrentElementId;

/* Entity slot, stride 0x21c. */
struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	char pad8[4];
	unsigned char state;
	char pad_d[0x4f];
	int ref_table[8];
	char pad_7c[0x1a0];
};

int __cdecl gm_CalcPersonWealth(unsigned short);
void* __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
void __cdecl d2_InitWindowBounds(int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int, int, int);
int __cdecl gm_CheckEntityStock(void*, int, char);
int __cdecl cm_RequestTransferCurrencyNoKill(int, int, int, int);
void __cdecl cm_BeginPacketFieldDelta(char*, int);
void __cdecl cm_AppendPacketFieldDelta(int, int, int, void*);
void __cdecl cm_RequestChangeAttribute(void);
unsigned char* __cdecl gm_LookupEntityRecordById(int);
void __cdecl io_FormatTextBuffer(char*, int, ...);
int __cdecl d2_ShowModalMessageBox(char*, int);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, int);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);
void __cdecl d3_EndCameraAndUiMode(void);

#if defined(REBREW_GOLD)
void __cdecl d2_UpdateWindowSpriteBounds(int);
#define TAUFE_FORM ((char*)0x62bef0)
#define TAUFE_BOUNDS d2_UpdateWindowSpriteBounds
#define TAUFE_TABLE ((char*)0x770b80)
#define TAUFE_YEAR (*(int*)0x770ae0)
#else
#define TAUFE_FORM "Locations\\Kirche\\Taufe"
#define TAUFE_BOUNDS d2_InitWindowBounds
#define TAUFE_TABLE gm_EntitySlotTable
#define TAUFE_YEAR gm_GameTime
#endif
#define TAUFE_OWNER (((BUILDING_RECORD*)e)->slot_index.u16)

/* ADDRESS: GOLD 0x005a24f0 */
/* ADDRESS: GOLDTL 0x005ab810 */
/* ADDRESS: GOLDDE 0x00590320 */
void __cdecl d2_RunTaufeDialog(char* e, int unused)
{
	struct house* p;
	struct house* q;
	char* h;
	char* dlg;
	char buf[0x200];
	int t;
	int d;
	int x;
	int s;
	int firstButton;
	int secondButton;
	int i;

	p = &((struct house*) TAUFE_TABLE)[gm_LocalPlayerSlot];
	t = (gm_CalcPersonWealth(gm_LocalPlayerSlot) * 0.01f);
	if (e == 0) {
		return;
	}
	if (TAUFE_OWNER == 0xffff) {
		return;
	}
	if (TAUFE_OWNER == gm_LocalPlayerSlot) {
		d = t * 15;
		dlg = d2_LoadForm(0, 0, TAUFE_FORM);
		d2_SetOverlayAnimation(0, 0);
		d2_CenterDialogWindows((int) dlg);
		d2_SetForm((int) dlg, 0);
		TAUFE_BOUNDS(d2_CurrentWindowId);
		d2_SetForm((int) dlg, 1);
		io_AppendText((char*) (0x1976), p->id, d, (TAUFE_YEAR >= 0x75 ? 0x197c : 0x197a) + 1 - p->state);
		d2_SetForm((int) dlg, 2);
		s = io_AppendText((char*) (0x1977));
		firstButton = d2_GetWindowListItem((int) dlg, 2, s);
		secondButton = d2_GetWindowListItem((int) dlg, 2, s + 1);
		d2_DialogButtonAction = -1;
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
			if (d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == firstButton) {
					if (gm_CheckEntityStock(&((struct house*) TAUFE_TABLE)[gm_LocalPlayerSlot], d, gm_ActiveTownIndex) != 0) {
						x = 1 - p->state;
						cm_RequestTransferCurrencyNoKill(-1, p->handle, 0, d);
						cm_BeginPacketFieldDelta((char*) p, p->handle);
						cm_AppendPacketFieldDelta(1, 1, 0xc, &x);
						cm_RequestChangeAttribute();
						for (i = 3; i <= 7; i++) {
							h = (char*) ((struct house*) TAUFE_TABLE)[gm_LocalPlayerSlot].ref_table[i];
							if (h != (char*) -1) {
								h = (char*) gm_LookupEntityRecordById((int) h);
								if (h != 0) {
									cm_BeginPacketFieldDelta(h, *(int*) (h + 4));
									cm_AppendPacketFieldDelta(1, 1, 0xc, &x);
									cm_RequestChangeAttribute();
								}
							}
						}
						io_FormatTextBuffer(buf, 0x1978, p->id, e, (TAUFE_YEAR >= 0x75 ? 0x197c : 0x197a) + x);
						for (i = (int) (TAUFE_TABLE + 4); i < (int) (TAUFE_TABLE + 0x65404); i += 0x21c) {
							if (*(int*) i != p->handle && (*(char*) (i - 2) == 6 || *(char*) (i - 2) == 7)) {
								he_PostEntityMessage(*(int*) i, -1, buf, 0, 0x5fe, 0);
							}
						}
						io_FormatTextBuffer(buf, 0x1979, (TAUFE_YEAR >= 0x75 ? 0x197c : 0x197a) + x);
						d2_ShowModalMessageBox(buf, 0);
						d2_DialogCloseRequested = 1;
					}
				} else if (d2_CurrentElementId == secondButton) {
					d2_DialogCloseRequested = 1;
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunTaufeDialog, 0x677c7) != 0);
		d2_DestroyForm((int) dlg);
	} else {
		q = &((struct house*) TAUFE_TABLE)[TAUFE_OWNER];
		if (q == 0) {
			return;
		}
		if (q->state == p->state) {
			io_FormatTextBuffer(buf, 0x1970);
			d2_ShowModalMessageBox(buf, 0);
			return;
		}
		dlg = d2_LoadForm(0, 0, TAUFE_FORM);
		d2_SetOverlayAnimation(0, 0);
		d2_CenterDialogWindows((int) dlg);
		d2_SetForm((int) dlg, 0);
		TAUFE_BOUNDS(d2_CurrentWindowId);
		d2_SetForm((int) dlg, 1);
		io_AppendText((char*) (0x1971), p->id, t, (TAUFE_YEAR >= 0x75 ? 0x197c : 0x197a) + q->state);
		d2_SetForm((int) dlg, 2);
		s = io_AppendText((char*) (0x1972));
		firstButton = d2_GetWindowListItem((int) dlg, 2, s);
		secondButton = d2_GetWindowListItem((int) dlg, 2, s + 1);
		d2_DialogButtonAction = -1;
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
			if (d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == firstButton) {
					if (gm_CheckEntityStock(&((struct house*) TAUFE_TABLE)[gm_LocalPlayerSlot], t, gm_ActiveTownIndex) != 0) {
						x = q->state;
						cm_RequestTransferCurrencyNoKill(q->handle, p->handle, 0, t);
						cm_BeginPacketFieldDelta((char*) p, p->handle);
						cm_AppendPacketFieldDelta(1, 1, 0xc, &x);
						cm_RequestChangeAttribute();
						if (q->type == 6 || q->type == 7) {
							io_FormatTextBuffer(buf, 0x1974, p->id, t);
							he_PostEntityMessage(q->handle, -1, buf, 0, 0x5ff, 0);
						}
						io_FormatTextBuffer(buf, 0x1973, (TAUFE_YEAR >= 0x75 ? 0x197c : 0x197a) + q->state);
						d2_ShowModalMessageBox(buf, 0);
						d2_DialogCloseRequested = 1;
					}
				} else if (d2_CurrentElementId == secondButton) {
					d2_DialogCloseRequested = 1;
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunTaufeDialog, 0x677c7) != 0);
		d2_DestroyForm((int) dlg);
	}
	d3_EndCameraAndUiMode();
}

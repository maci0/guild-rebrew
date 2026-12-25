#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned char g_entity_base[];

int main_RunFrameLoop(void* handler, int flags);
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* "Gesetze\Auswahl2" law-selection dialog screen arm.
 * Registers main_RunFrameLoop(d2_RunLawTargetSelectDialog, 0x677c7) and loops
 * until 0. Called (4 args) by d2_DispatchLawTargetDialog after
 * gm_GetBuildingCategorySlot (sibling arm: unrowed 0x5cff10); arg1=dialog ptr
 * (null returns 0; +0x25 ushort vs 0xffff), arg2/arg3 read inside.
 * Native: frame 0x244, 2 returns, 413 insns, 29 calls (d2_LoadForm, widget/text/draw
 * helpers, 1 indirect call ecx, d2_ClearRadioGroup, d2_DestroyForm; no switch/asm). */

/* One lot/party record, stride 0x21c. */
typedef struct D2_LAW_HOUSE_SLOT {
	unsigned short id; /* 0x000 */
	char pad2[0x16a];
	int f16c; /* 0x16c */
	int f170; /* 0x170 */
	char pad174[0x18];
	int f18c; /* 0x18c */
	char pad190[0x8c];
} D2_LAW_HOUSE_SLOT; /* SIZE 0x21c */

/* Entity type record, stride 0x24d. */
typedef struct D2_LAW_ENT_INFO {
	unsigned char type; /* 0x000 */
	char pad1[0x24c];
} D2_LAW_ENT_INFO; /* SIZE 0x24d */

/* One selectable law row. */
typedef struct D2_LAW_SLOT_ITEM {
	int btn;        /* 0x00 */
	int label;      /* 0x04 */
	int name;       /* 0x08 */
	int slider;     /* 0x0c */
	int pad10;      /* 0x10 */
	int id;         /* 0x14 */
	int pad18[2];   /* 0x18 */
} D2_LAW_SLOT_ITEM; /* SIZE 0x20 */

#include "Develop/DieGildeAddOn/game/game_player.h"
extern char* d2_CurrentWindow;
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"

void* d2_LoadForm(short, short, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_AddWindowScrollButtons(int, int, int, int, int);
void d2_ClearWindowChildren(int, int);
int d2_AddElementToWindow(D2_COORD, D2_COORD, int, int);
int d2_CreateRadioGroup(int, ...);
void d2_AddToRadioGroup(int, int);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);
void d2_SetElementFont(int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
void d2_SetElementValue(int, ...);
void d2_SetElementEnabled(int, int);
void d2_PositionControl(D2_COORD, D2_COORD, int);
void d2_ClearRadioGroup(int);
void d2_DestroyForm(int);
void io_FormatTextBuffer(char*, int, ...);
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
/* ADDRESS: GOLDTL 0x005cff20 */
/* ADDRESS: GOLD 0x005c3d00 */
/* ADDRESS: GOLDDE 0x005c3bb0 */
/* ADDRESS: GOLDDETL 0x005b1930 */
int d2_RunLawTargetSelectDialog(unsigned char* rec, unsigned char* a2, int a3, void (*cb)(int, int))
{
	char _pad_5[12];
	int _dummy_3;
	int n;
	int flag;
	int holder;
	int result;
	int v;
	int progress;
	int width;
	int dlg;
	unsigned int btn;
	int name;
	register int slider;
	int dy;
	int y;
	char text[0x20];
	D2_LAW_SLOT_ITEM slots[16];
	register unsigned short u1;
	unsigned char type;
	BUILDING_PROTOTYPE* ent;
	D2_LAW_HOUSE_SLOT* h;
	D2_LAW_SLOT_ITEM* s;
	int i;
	int sel;
	int shown;

	result = 0;
	holder = -1;
	n = 0;
	flag = 1;
	if (rec == 0) {
		return 0;
	}
	u1 = *(unsigned short*) (rec + 0x25);
	if (u1 != 0xffff) {
		int _alias_u1;
		_alias_u1 = u1;
		slots[0].id = _alias_u1;
		n = 1;
	}
	if ((*(unsigned short*) (rec + 0x27) != 0xffff)) {
		if ((u1 != *(unsigned short*) (rec + 0x27))) {
			slots[n].id = *(unsigned short*) (rec + 0x27);
			n++;
		}
	}
	ent = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*rec];
	type = (*ent).category;
	if ((*ent).category == 1 || ent->category == 2) {
		s = (D2_LAW_SLOT_ITEM*) &slots[n].id;
		h = (D2_LAW_HOUSE_SLOT*) gm_EntitySlotTable;
		do {
			if (n >= 16) {
				break;
			}
			if (h->f170 == (int) rec && h->id != u1) {
				if ((*h).id != *(unsigned short*) (rec + 0x27)) {
					*(int*) s = h->id;
					n++;
					s = (D2_LAW_SLOT_ITEM*) ((int*) s + 8);
				}
			}
			h++;
		} while ((int) h < (int) g_entity_base);
	}
	if ((type > 3 && type < 10) || (type > 10 && type < 15) || type == 16 || (type > 17 && type < 23)) {
		s = (D2_LAW_SLOT_ITEM*) &slots[n].id;
		h = (D2_LAW_HOUSE_SLOT*) gm_EntitySlotTable;
		do {
			if (!(n >= 16)) {
				if (h->f16c == (int) rec && h->id != u1 && h->id != *(unsigned short*) (rec + 0x27)) {
					*(volatile int*) s = h->id;
					n++;
					s = (D2_LAW_SLOT_ITEM*) ((int*) s + 8);
				}
				h++;
			}
			else {
				break;
			}
		} while ((int) h < (int) g_entity_base);
	}
	dlg = (int) d2_LoadForm(0, 0, "Gesetze\\Auswahl2");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	if (a3 != 0) {
		d2_SetForm(dlg, 1);
		io_AppendText((char*) (a3));
	}
	if (n > 2) {
		d2_SetForm(dlg, 2);
		v = d2_CurrentWindowId;
		d2_SetForm(dlg, 0);
		d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, v, 0x767);
	}
	d2_DialogButtonAction = -1;
	do {
		if (flag) {
			d2_SetForm(dlg, 2);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			width = *(short*) (d2_FileObjTable + 0x1ec2c);
			dy = *(short*) (d2_FileObjTable + 0x1ec2e);
			if (n != 0) {
				y = 0x1e;
				for (i = 0; i < n; i++) {
					flag = 1;
					shown = 1;
					if (a2 != 0 && *(int*) (a2 + 4) != 0) {
						flag = gm_MatchesTargetFilter(gm_LocalPlayerSlot, (unsigned short) slots[i].id, a2, (int) rec);
						shown = flag | *(int*) a2;
					}
					if (shown != 0) {
						btn = d2_AddElementToWindow(0x96, y, 0x5db, d2_CurrentWindowId);
						slots[i].btn = btn;
						if (flag) {
							if (holder == -1) {
								holder = d2_CreateRadioGroup(1, btn);
							}
							else {
								d2_AddToRadioGroup(holder, btn);
							}
						}
						{
							register int _reg_51;
							progress = gm_CalcEntityFavor(gm_LocalPlayerSlot, slots[i].id, 1);
							slots[i].label = (d2_AddElementToWindow) (0x98,
																	  y + 1,
																	  *(int*) ((char*) gm_EntitySlotTable +
																			   slots[i].id * 0x21c + 0x18c),
																	  d2_CurrentWindowId);
						}
						((int (*)(int, char, int)) io_FormatTextBuffer)((int) text, (int) "%1N3", slots[i].id);
						name = ((int (*)(int, int, char*, int))
									d2_ShowTxt)(0x96 - (0xa0 - width) / 2, y + dy - 0x46, text, d2_CurrentWindowId);
						slots[i].name = name;
						((D2_GUI_CONTROL*) (d2_Controls))[name].value_06c = 1;
						(((D2_GUI_CONTROL*) (d2_Controls))[name]).width = 0xa0;
						d2_SetElementFont(name, 0x56);
						((D2_GUI_CONTROL*) (d2_Controls))[btn].value_05c = flag;
						{
							register int _reg_2;
							((D2_GUI_CONTROL*) (d2_Controls))[btn].value_060 = (!flag);
							slider = d2_AddWindowValueGauge(
								0x8c,
								dy + y + 4,
								0x40,
								0,
								0x64,
								0x75,
								0x442,
								d2_CurrentWindowId
							);
						}
						slots[i].slider = slider;
						d2_SetElementValue(slider, 0, 0x64, progress);
						d2_SetElementEnabled(slider, 0);
						{
							register int _reg_65;
							d2_PositionControl(
								((D2_GUI_WINDOW*) d2_CurrentWindow)->x -
									((((D2_GUI_CONTROL*) (d2_Controls))[slider]).width - width) / 2 + 0x96,
								((D2_GUI_WINDOW*) d2_CurrentWindow)->y + y + 4 + dy,
								slider
							);
							v = 0x5a;
						}
					}
					else {
						v = 0;
					}
					y += v;
				}
			}
			flag = 0 & flag;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			sel = -1;
			for (i = 0; i < n; i++) {
				if (d2_CurrentElementId == slots[i].btn) {
					sel = i;
					break;
				}
			}
			if (sel > -1) {
				result = (int) ((char*) gm_EntitySlotTable + 0x21c * slots[sel].id);
				if (cb != 0) {
					cb(result, (int) rec);
					flag = 1;
					if (holder != -1) {
						d2_ClearRadioGroup(holder);
					}
					holder = -1;
				}
				else {
					d2_DialogCloseRequested = 1;
				}
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunLawTargetSelectDialog, 0x677c7) != 0);
	if (holder != -1) {
		d2_ClearRadioGroup(holder);
	}
	d2_DestroyForm(dlg);
	return result;
	return 0;
	return 0;
}

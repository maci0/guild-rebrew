#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned char g_entity_base[];
extern char str_1N3[5];

int main_RunFrameLoop(void* handler, int screen_id);
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* Screen arm body for the "Gesetze\Auswahl2" dialog (laws selection).
 *
 * Registry model: main_RunFrameLoop(handler, screen_id) stores the handler in
 * g_7e46ac, validates the screen id against an 8-byte-entry table at
 * 0x7e35c0 and the current slot record at 0x7f4ca0, and returns nonzero to
 * pump the screen again. This body registers itself as
 * main_RunFrameLoop(d2_RunLawTargetSelectDialog, 0x677c7) and loops on that result until it is 0.
 *
 * Called with four arguments by the small wrapper d2_DispatchLawTargetDialog after its
 * gm_GetBuildingCategorySlot dispatch check; the sibling arm for the other dispatch result
 * is the unrowed function at 0x5cff10, which the wrapper tail-jumps to.
 * arg1 is the dialog record pointer (null returns 0 early); its ushort at
 * +0x25 is compared with 0xffff. arg2 and arg3 are read inside.
 *
 * Body shape: frame 0x244, two returns, 413 instructions, 29 calls. It builds
 * the dialog with d2_LoadForm(0, 0, "Gesetze\Auswahl2"), then 0x473a90 /
 * 0x471b60 / 0x4727a0 widget tree calls, 0x519190 and 0x51af00 text, 0x5cf720,
 * 0x46f740 / 0x4693b0 / 0x469470 / 0x50f980 drawing helpers, 0x46e830,
 * 0x46f2c0, 0x46fac0, 0x472900, 0x4677e0, 0x472380, 0x472640, 0x469c40,
 * one indirect callback (call ecx from a frame slot), holder release through
 * d2_ClearRadioGroup and final teardown d2_DestroyForm. No jump tables, no asm. */

/* One lot/party record, stride 0x21c. */
typedef struct D2_LAW_HOUSE_SLOT {
	unsigned short id;              /* 0x000 */
	char pad2[0x16a];
	int f16c;                       /* 0x16c */
	int f170;                       /* 0x170 */
	char pad174[0x18];
	int f18c;                       /* 0x18c */
	char pad190[0x8c];
} D2_LAW_HOUSE_SLOT;                     /* SIZE 0x21c */

/* Entity type record, stride 0x24d. */
typedef struct D2_LAW_ENT_INFO {
	unsigned char type;             /* 0x000 */
	char pad1[0x24c];
} D2_LAW_ENT_INFO;                   /* SIZE 0x24d */

/* One selectable law row. */
typedef struct D2_LAW_SLOT_ITEM {
	int btn;                        /* 0x00 */
	int label;                      /* 0x04 */
	int name;                       /* 0x08 */
	int slider;                     /* 0x0c */
	int pad10;                      /* 0x10 */
	int id;                         /* 0x14 */
	int pad18[2];                   /* 0x18 */
} D2_LAW_SLOT_ITEM;                       /* SIZE 0x20 */

/* Screen geometry source (offsets 4/8 are the placement origin). */
typedef struct D2_LAW_SCREEN_INFO {
	int pad0;
	int x;                          /* 0x04 */
	int y;                          /* 0x08 */
} D2_LAW_SCREEN_INFO;

#include "Develop/DieGildeAddOn/game/game_player.h"
extern char* d2_CurrentWindow;
#include "Develop/Units/d2.v1/client_dialog_state.h"

void* d2_LoadForm(short, short, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_AddWindowScrollButtons(int, int, int, int, int);
void d2_ClearWindowChildren(int, int);
int d2_AddElementToWindow(int, int, int, int);
int d2_CreateRadioGroup(int, ...);
void d2_AddToRadioGroup(int, int);
float gm_CalcEntityFavor(unsigned int a0, unsigned int a1, unsigned int a2);
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);
int d2_ShowTxt(int, int, char*, int);
void d2_SetElementFont(int, int);
int d2_AddWindowValueGauge(int, int, int, int, int, int, int, int);
void d2_SetElementValue(int, ...);
void d2_SetElementEnabled(int, int);
void d2_PositionControl(int, int, int);
void d2_ClearRadioGroup(int);
void d2_DestroyForm(int);
void io_FormatTextBuffer(char*, int, ...);
#include "Develop/Units/d2.v1/d2_gui.h"
/* ADDRESS: GOLDTL 0x005cff20 */
/* ADDRESS: GOLDDE 0x005b1930 */
int d2_RunLawTargetSelectDialog(unsigned char* rec, unsigned char* a2, int a3, void (*cb)(int, int))
{
	char _pad_5[12];
	int _dummy_3;
	int n;
	int flag;
	int holder;
	int result;
	int v;
	int width;
	int dlg;
	unsigned int btn;
	int name;
	register int slider;
	int progress;
	int dy;
	int y;
	register int chosen;
	char text[0x20];
	D2_LAW_SLOT_ITEM slots[16];
	register unsigned short u1;
	unsigned char type;
	BUILDING_PROTOTYPE* ent;
	D2_LAW_HOUSE_SLOT* h;
	D2_LAW_SLOT_ITEM* s;
	int i;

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
					s = &slots[i];
					flag = 1;
					if (a2 == 0 || *(int*) (a2 + 4) == 0 ||
						((v = (flag = ((int (*)(int, int, char, int)
							   ) gm_MatchesTargetFilter)(gm_LocalPlayerSlot, s->id, a2, (int) rec)) |
							  (*(int*) a2)) != 0)) {
						btn = d2_AddElementToWindow(0x96, y, 0x5db, d2_CurrentWindowId);
						s->btn = btn;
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
							progress = gm_CalcEntityFavor(gm_LocalPlayerSlot, s->id, 1);
							s->label =
								(d2_AddElementToWindow) (0x98,
														 y + 1,
														 *(int*) ((char*) gm_EntitySlotTable + s->id * 0x21c + 0x18c),
														 d2_CurrentWindowId);
						}
						((int (*)(int, char, int)) io_FormatTextBuffer)(text, (int) str_1N3, s->id);
						name = d2_ShowTxt(0x9e - (0xa0 - width) / 2, y + dy - 0x46, text, d2_CurrentWindowId);
						s->name = name;
						((D2_CONTROL_TL*) (d2_Controls))[name].value_06c = 1;
						(((D2_CONTROL_TL*) (d2_Controls))[name]).width = 0xa0;
						d2_SetElementFont(name, 0x56);
						((D2_CONTROL_TL*) (d2_Controls))[btn].value_060 = (!flag);
						{
							register int _reg_2;
							((D2_CONTROL_TL*) (d2_Controls))[btn].value_05c = flag;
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
						s->slider = slider;
						d2_SetElementValue(slider, 0, 0x64, progress);
						d2_SetElementEnabled(slider, 0);
						{
							register int _reg_65;
							d2_PositionControl(
								((D2_LAW_SCREEN_INFO*) d2_CurrentWindow)->x -
									((((D2_CONTROL_TL*) (d2_Controls))[slider]).width - width) / 2 + 0x96,
								((D2_LAW_SCREEN_INFO*) d2_CurrentWindow)->y + y + 4 + dy,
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
		if (!(d2_DialogButtonAction != -1)) {
			for (i = 0; i < n; i++) {
				if (d2_CurrentElementId == slots[i].btn) {
					if (i > -1) {
						result = (int) ((char*) gm_EntitySlotTable + 0x21c * slots[i].id);
						if (cb != 0) {
							cb(chosen, (int) rec);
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
					break;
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

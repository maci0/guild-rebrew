#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/vfs/txt_text_ids.h"
extern unsigned int d2_SelectionDialogActiveTab;
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"

/* Private layout views inferred from native accesses; they allocate no
 * storage and are visible only to this translation unit. */

/* SIZE 0x38 */
typedef struct {
	void* ent;
	int key1;
	int key2;
	char pad0c[0x2c];
} SelRow_5ccca0;

/* SIZE 0x14 */
typedef struct {
	int bild;
	unsigned int count;
	int element;
	/* Both functions read their arguments through views of their own. */
	int (*create)();
	int (*present)();
} TabRec_5ccca0;

extern TabRec_5ccca0 d2_SelectionDialogTabs[8];
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/d2_win.h"
int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, int text, int windowId);
int d2_LoadForm(int, int, char*);
void d2_SetFormVisibility(int, int);
void d2_CenterDialogWindows(int);
void d2_DestroyForm(int);
void d2_SetElementEnabled(int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void*, int);
void d2_ClearAndScrollSubform(int, int, int);
void d2_UpdateMatchAttitudeBars(int, int, void*);
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
#define D2_TAB_WIN_IDLE(w) (*(int*) ((char*) &((GuiWin*) d2_Windows)[(w)] + 0x250) == 0)
#else
#define D2_TAB_WIN_IDLE(w) (*(int*) &((D2_WIN*) d2_Windows)[(w)].pad3c[0x224] == 0)
#endif

/* ADDRESS: GOLDTL 0x005ccca0 */
/* ADDRESS: GOLDDETL 0x005ae730 */
/* ADDRESS: GOLDDE 0x005c0970 */
int d2_ShowTabbedSelectionDialog(void* ent, char* name, int tab, int callback)
{
	SelRow_5ccca0 rows[16];
	void* cur;
	int h;
	int i;
	int n;
	int old;

	int y;
	int step;
	int rem;
	int state;
	int result;
	unsigned int time0;
	int sel;
	int win;

	sel = 0;
	time0 = gm_GameTicks;
	d2_ClearTabGroups();
	if (tab > -1 && tab < 8) {
		d2_SelectionDialogActiveTab = tab;
	}
	if (d2_SelectionDialogActiveTab >= 8) {
		d2_SelectionDialogActiveTab = 0;
	}
	for (i = 0; i < 8; i++) {
		d2_SelectionDialogTabs[i].count =
			d2_SelectionDialogTabs[i]
				.create((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 0, rows, ent);
	}
	if (d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count == 0) {
		d2_SelectionDialogActiveTab = 8;
		for (i = 0; i < 8; i++) {
			if (d2_SelectionDialogTabs[i].count != 0) {
				d2_SelectionDialogActiveTab = i;
				break;
			}
		}
	}
	h = d2_LoadForm(0, 0, "special\\amt3");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 2);
	win = d2_CurrentWindowId;
	d2_SetForm(h, 1);
	io_AppendText((name));
	d2_SetForm(h, 4);
#if defined(REBREW_GOLD)
	rem = ((GuiWin*) d2_Windows)[d2_CurrentWindowId].height - 0x107;
#else
	rem = ((D2_WIN*) d2_Windows)[d2_CurrentWindowId].height - 0x107;
#endif
	step = rem / 7;
	rem = rem % 7;
	y = 0;
	for (i = 0; i < 8;) {
#if defined(REBREW_GOLD)
		d2_SelectionDialogTabs[i].element = d2_AddWindowTextButton(
			(((GuiWin*) d2_Windows)[d2_CurrentWindowId].width - 0xb9) / 2,
			y,
			0xbf,
			*(int*) ((int) &txt_TextEntries[5768] + d2_SelectionDialogTabs[i].bild * 4),
			d2_CurrentWindowId
		);
#else
		d2_SelectionDialogTabs[i].element = d2_AddWindowTextButton(
			(((D2_WIN*) d2_Windows)[d2_CurrentWindowId].width - 0xb9) / 2,
			y,
			0xbf,
			*(int*) ((int) &txt_TextEntries[5768] + d2_SelectionDialogTabs[i].bild * 4),
			d2_CurrentWindowId
		);
#endif
		d2_SetElementWidth(d2_SelectionDialogTabs[i].element, 0xb9);
		i++;
		y += 0x21 + step + (--rem >= 0);
	}
	if (d2_SelectionDialogActiveTab < 8) {
		d2_SetForm(h, 2);
		d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count =
			d2_SelectionDialogTabs[d2_SelectionDialogActiveTab]
				.create((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 0x10, rows, ent);
		d2_SelectionDialogTabs[d2_SelectionDialogActiveTab]
			.present(h, 2, 3, d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count, rows);
	}
	d2_DialogButtonAction = -1;
	state = 3;
	cur = (char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot];
	do {
		if (state == 3) {
			old = -1;
			if (d2_SelectionDialogActiveTab >= 8) {
				d2_SelectionDialogActiveTab = 0;
			}
			else {
				old = d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count;
			}
			for (i = 0; i < 8; i++) {
				d2_SelectionDialogTabs[i].count =
					d2_SelectionDialogTabs[i]
						.create((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 0, rows, ent);
			}
			if (d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count == 0) {
				d2_SelectionDialogActiveTab = 8;
				for (i = 0; i < 8; i++) {
					if (d2_SelectionDialogTabs[i].count != 0) {
						d2_SelectionDialogActiveTab = i;
						break;
					}
				}
			}
			for (i = 0; i < 8; i++) {
				d2_SetElementEnabled(d2_SelectionDialogTabs[i].element, d2_SelectionDialogTabs[i].count > 0);
#if defined(REBREW_GOLD)
				d2_Controls[d2_SelectionDialogTabs[i].element].f28 = i == d2_SelectionDialogActiveTab;
#else
				*(int*) ((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_SelectionDialogTabs[i].element] + 0x38) =
					i == d2_SelectionDialogActiveTab;
#endif
			}
			if (d2_SelectionDialogActiveTab < 8) {
				n = d2_SelectionDialogTabs[d2_SelectionDialogActiveTab]
						.create((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 0x10, rows, ent);
				d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count = n;
				if (n != old) {
					d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].present(h, 2, 3, n, rows);
				}
				else {
					d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].present(h, 2, -1, n, rows);
				}
				d2_UpdateMatchAttitudeBars((int) cur, d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count, rows);
			}
			else {
				d2_ClearAndScrollSubform(h, 2, 3);
				cur = (char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot];
			}
		}
		else if (state == 1) {
			i = d2_SelectionDialogTabs[sel]
					.create((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 0, 0, ent);
			d2_SelectionDialogTabs[sel].count = i;
			if (i != 0) {
#if defined(REBREW_GOLD)
				d2_Controls[d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].element].f28 = 0;
				d2_SelectionDialogActiveTab = sel;
				d2_Controls[d2_SelectionDialogTabs[sel].element].f28 = 1;
#else
				*(int*) ((char*) &(
							 (D2_CONTROL_TL*) d2_Controls
						 )[d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].element] +
						 0x38) = 0;
				d2_SelectionDialogActiveTab = sel;
				*(int*) ((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_SelectionDialogTabs[sel].element] + 0x38) = 1;
#endif
				n = d2_SelectionDialogTabs[d2_SelectionDialogActiveTab]
						.create((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 0x10, rows, ent);
				d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count = n;
				d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].present(h, 2, 3, n, rows);
			}
			else {
				d2_SetElementEnabled(d2_SelectionDialogTabs[sel].element, 0);
			}
		}
		else if (state == 4) {
			d2_UpdateMatchAttitudeBars((int) cur, d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count, rows);
		}
		else if (state == 2) {
			time0 = 0;
		}
		result = 0;
		state = 0;
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (io_MiddleButtonHeld != 0) {
			if (cur == (void*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot])) {
				result = 0;
				cur = 0;
				for (i = 0; i < d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count; i++) {
					if (rows[i].key2 == d2_CurrentElementId) {
						if (i > -1 && i < d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count) {
							if (rows[i].ent != 0 && *(unsigned short*) rows[i].ent != 0xffff) {
								state = 4;
								cur = rows[i].ent;
							}
						}
						break;
					}
				}
				goto after;
			}
			goto hit;
		}
		else {
			if (cur != (void*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot])) {
				state = 4;
				cur = (char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot];
			}
			else {
				goto hit;
			}
		}
		goto after;
	hit:
		if (d2_DialogButtonAction != -1) {
			for (i = 0; i < 8; i++) {
				if (d2_SelectionDialogTabs[i].element == d2_CurrentElementId) {
					state = 1;
					sel = i;
					goto after;
				}
			}
			for (i = 0; i < d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count; i++) {
				if (rows[i].key1 == d2_CurrentElementId) {
					state = 2;
					sel = i;
					if (callback == 0) {
						result = (int) rows[i].ent;
						d2_DialogCloseRequested = 1;
					}
					else {
						d2_SetFormVisibility(h, 0);
						if (((int (*)(void*, int)) callback)(rows[i].ent, 0) != 0) {
							result = (int) rows[i].ent;
						}
						else {
							result = 0;
						}
						d2_SetFormVisibility(h, 1);
					}
				}
			}
		}
		else if (time0 <= (unsigned int) gm_GameTicks && D2_TAB_WIN_IDLE(win)) {
			state = 3;
			time0 = gm_GameTicks + 0xd8;
		}
	after:
		if (main_RunFrameLoop((void*) d2_ShowTabbedSelectionDialog, 0x657c7) == 0) {
			break;
		}
	} while (1);
	d2_DestroyForm(h);
	return result;
}

int d2_CollectDynastyCandidates(void*, unsigned int, void*, int);
int d2_LayoutDynastyCandidateList(int, int, int, unsigned int, void*);
int d2_CollectHighFavorEntities(char*, int, char*, int);
int d2_LayoutFavorCandidateList(int, int, int, unsigned int, void*);
unsigned int d2_CollectHostilePersonList(char*, int, char*, unsigned char*);
int d2_CollectAction6fCandidates(unsigned short*, unsigned int, void*, int);
int d2_LayoutGeliebteCandidateList(int, int, int, unsigned int, void*);
int d2_CollectAction2cCandidates(unsigned short*, unsigned int, void*, int);
int d2_CollectDuelOrPruegelCandidates(int*, unsigned, int*, int);
unsigned int d2_CollectOfficePeers(char*, unsigned int, void*, void*);
int d2_CollectPromotionPeers(char*, unsigned int, char*, int);
int d2_LayoutOfficeCandidateList(int, int, int, unsigned int, void*);
#if !defined(REBREW_GOLD)
int d2_LayoutDialogItemGrid(int, int, int, unsigned int, void*);
int d2_LayoutTrialCandidateList(int, int, int, unsigned int, void*);
int d2_LayoutDuelOrPruegelCandidates(int, int, int, unsigned int, void*);
int d2_LayoutOfficePeerList(int, int, int, unsigned int, void*);
#endif
#if defined(REBREW_GOLD)
int d2_LayoutAlternatePersonCandidates(int, int, int, unsigned int, void*);
int d2_PopulateSubformListA(int, int, int, unsigned int, int*);
int d2_PopulateSubformListB(int, int, int, unsigned int, int);
int d2_LayoutScrolledItemDialog(int, int, int, unsigned int, void*);
#endif

/* ADDRESS: GOLDTL 0x006ac8a8 */
/* ADDRESS: GOLDDETL 0x00656400 */
/* ADDRESS: GOLD 0x0062d148 */
/* ADDRESS: GOLDDE 0x0062d148 */
TabRec_5ccca0 d2_SelectionDialogTabs[8] = {
	{0, 0, -1, d2_CollectDynastyCandidates, d2_LayoutDynastyCandidateList},
	{1, 0, -1, d2_CollectHighFavorEntities, d2_LayoutFavorCandidateList},
#if defined(REBREW_GOLD)
	{2, 0, -1, (int (*)()) d2_CollectHostilePersonList, d2_LayoutGeliebteCandidateList},
	{3, 0, -1, d2_CollectAction6fCandidates, d2_LayoutAlternatePersonCandidates},
	{4, 0, -1, d2_CollectAction2cCandidates, d2_PopulateSubformListA},
	{5, 0, -1, d2_CollectDuelOrPruegelCandidates, d2_PopulateSubformListB},
	{6, 0, -1, (int (*)()) d2_CollectOfficePeers, d2_LayoutScrolledItemDialog},
#else
	{2, 0, -1, (int (*)()) d2_CollectHostilePersonList, d2_LayoutDialogItemGrid},
	{3, 0, -1, d2_CollectAction6fCandidates, d2_LayoutGeliebteCandidateList},
	{4, 0, -1, d2_CollectAction2cCandidates, d2_LayoutTrialCandidateList},
	{5, 0, -1, d2_CollectDuelOrPruegelCandidates, d2_LayoutDuelOrPruegelCandidates},
	{6, 0, -1, (int (*)()) d2_CollectOfficePeers, d2_LayoutOfficePeerList},
#endif
	{7, 0, -1, d2_CollectPromotionPeers, d2_LayoutOfficeCandidateList},
};

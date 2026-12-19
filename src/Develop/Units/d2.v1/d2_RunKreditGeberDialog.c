#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern int d2_KreditButtonText;
int d2_SetOverlayAnimation(int, int);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_DrawPanelFrame(int, int, int);
int d2_GetFormWindow(int, int);
void d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
int io_AppendText(char*, ...);
int d2_CreateButtonRow(int, int, int*, int, int);
int main_RunFrameLoop(void*, int);
void d2_CloseWindow(int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int d2_GetWindowListItem(int, int, int);
void d2_DestroyForm(int);

#if defined(REBREW_GOLD)
void d2_DrawWindowFrame(int, int, int);
int d2_GetWindowChildByIndex(int, int);
int d2_AddSpinControl(int, int, int, int, int, int*, int*, int*);
#define KREDIT_FRAME d2_DrawWindowFrame
#define KREDIT_WINDOW d2_GetWindowChildByIndex
#define KREDIT_SCROLL d2_AddSpinControl
#define KREDIT_FORM ((char*) 0x62baec)
#define KREDIT_MARGIN(offset) (*(int*) (0xf8f4b8 + v + (offset)))
#define KREDIT_BUTTON (*(int*) 0x1440534)
#define KREDIT_ENTITIES ((char*) 0x770b80)
#define KREDIT_REGIONS ((char*) 0x7e3f94)
#define KREDIT_ACCEPT 0
#else
#define KREDIT_FRAME d2_DrawPanelFrame
#define KREDIT_WINDOW d2_GetFormWindow
#define KREDIT_SCROLL d2_CreateWindowScrollbar
#define KREDIT_FORM "locations\\geldleihe\\geldleihe_KreditGeber"
#define KREDIT_MARGIN(offset) (*(int*) &((D2_WIN*) d2_Windows)[d2_CurrentWindowId].pad3a8[offset])
#define KREDIT_BUTTON d2_KreditButtonText
#define KREDIT_ENTITIES gm_EntitySlotTable
#define KREDIT_REGIONS gm_TownRegionTable
#define KREDIT_ACCEPT 2
#endif
#include "Develop/Units/d3/d3_object.h"
int d2_SetOverlayAnimation(int, int);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_DrawPanelFrame(int, int, int);
int d2_GetFormWindow(int, int);
void d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
int io_AppendText(char*, ...);
int d2_CreateButtonRow(int, int, int*, int, int);
int main_RunFrameLoop(void*, int);
void d2_CloseWindow(int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int d2_GetWindowListItem(int, int, int);
void d2_DestroyForm(int);

#if defined(REBREW_GOLD)
void d2_DrawWindowFrame(int, int, int);
int d2_GetWindowChildByIndex(int, int);
int d2_AddSpinControl(int, int, int, int, int, int*, int*, int*);
#define KREDIT_FRAME d2_DrawWindowFrame
#define KREDIT_WINDOW d2_GetWindowChildByIndex
#define KREDIT_SCROLL d2_AddSpinControl
#define KREDIT_FORM ((char*) 0x62baec)
#define KREDIT_MARGIN(offset) (*(int*) (0xf8f4b8 + v + (offset)))
#define KREDIT_BUTTON (*(int*) 0x1440534)
#define KREDIT_ENTITIES ((char*) 0x770b80)
#define KREDIT_REGIONS ((char*) 0x7e3f94)
#define KREDIT_ACCEPT 0
#else
#define KREDIT_FRAME d2_DrawPanelFrame
#define KREDIT_WINDOW d2_GetFormWindow
#define KREDIT_SCROLL d2_CreateWindowScrollbar
#define KREDIT_FORM "locations\\geldleihe\\geldleihe_KreditGeber"
#define KREDIT_MARGIN(offset) (*(int*) &((D2_WIN*) d2_Windows)[d2_CurrentWindowId].pad3a8[offset])
#define KREDIT_BUTTON d2_KreditButtonText
#define KREDIT_ENTITIES gm_EntitySlotTable
#define KREDIT_REGIONS gm_TownRegionTable
#define KREDIT_ACCEPT 2
#endif

/* ADDRESS: GOLD 0x0059bc20 */
/* ADDRESS: GOLDTL 0x005a4e00 */
/* ADDRESS: GOLDDETL 0x00589b10 */
void d2_RunKreditGeberDialog(char* building)
{
	int items[16][3];
	int ids[16];
	char* out[16];
	int tmp[8];
	int v1;
	int v2;
	int v3;
	int close_btn;
	int n;
	int h;
	int i;
	int j;
	int count;
	int sum;
	int v;
	int first;
	ENTITY_SLOT* p;

	count = 0;
	first = 1;
	for (i = 0; i < 16; i++) {
		items[i][0] = -1;
		items[i][1] = -1;
		items[i][2] = 0;
	}
	d2_SetOverlayAnimation(0, 0);
	h = d2_LoadForm(0, 0, KREDIT_FORM);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	KREDIT_FRAME(d2_CurrentWindowId, 0x73b, 0x73f);
	KREDIT_SCROLL(0x206, 0x167, d2_CurrentWindowId, KREDIT_WINDOW(h, 2), 0x78, &v3, &v2, &v1);
#if defined(REBREW_GOLD)
	v = d2_CurrentWindowId * 964;
#endif
	KREDIT_MARGIN(0x0) = 0xe;
	KREDIT_MARGIN(0x4) = 0x18;
	KREDIT_MARGIN(0x8) = 0xe;
	KREDIT_MARGIN(0xc) = 0xe;
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x18d9));
	d2_SetForm(h, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, tmp, 1, KREDIT_BUTTON);
	close_btn = tmp[0];
	while (main_RunFrameLoop((void*) d2_RunKreditGeberDialog, 0x677c7) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (first) {
			d2_SetForm(h, 2);
			for (i = 0; i < 16; i++) {
				if (items[i][0] != -1) {
					d2_CloseWindow(items[i][0]);
					d2_DestroyElement(items[i][1]);
					items[i][0] = -1;
					items[i][1] = -1;
					items[i][2] = 0;
				}
			}
			io_AppendText((char*) ((int) str_dollar_C));
			n = he_GetActiveKrediteByLender(*(unsigned short*) (building + 0x27), building, 0xffff, out);
			for (i = 0; i < 16; i++) {
				ids[i] = -1;
			}
			count = 0;
			for (j = 0; j < n; j++) {
				for (i = 0; i < count + 1; i++) {
					if (((ENTITY_RECORD*) KREDIT_ENTITIES)[ids[i]].entity_id == *(int*) (out[j] + 0xb0)) {
						break;
					}
					if (ids[i] == -1) {
						p = gm_LookupEntityRecordById(*(int*) (out[j] + 0xb0));
						if (p != 0) {
							ids[i] = p->entity_index.u16;
							count++;
						}
						break;
					}
				}
			}
			d2_SetForm(h, 2);
			io_AppendText(
				(char*) (0x18de),
				*(unsigned short*) (KREDIT_REGIONS + gm_ActiveTownIndex * 0x2f4) * 2 + 0x9a8
			);
			if (count == 0) {
				io_AppendText((char*) (0x48d));
			}
			gm_SortEntitiesByName(count, ids, 0);
			for (i = 0; i < count; i++) {
				v = he_GetActiveKrediteByLender(*(unsigned short*) (building + 0x27), building, ids[i], out);
				sum = 0;
				for (j = 0; j < v; j++) {
					sum += *(int*) (out[j] + 0xb4);
				}
				items[i][1] = d2_GetWindowListItem(h, 2, io_AppendText((char*) (0x18df), ids[i], v, sum));
			}
			first = 0;
		}
		if (d2_DialogButtonAction == KREDIT_ACCEPT) {
			if (d2_CurrentElementId == close_btn) {
				d2_RunKreditFreigabeDialog(building);
			}
			else {
				for (i = 0; i < count; i++) {
					if (d2_CurrentElementId == items[i][1]) {
						d2_RunBorrowerKrediteDialog(building, ids[i]);
						first = 1;
					}
				}
			}
		}
	}
	d2_DestroyForm(h);
	d3_EndCameraAndUiMode();
}

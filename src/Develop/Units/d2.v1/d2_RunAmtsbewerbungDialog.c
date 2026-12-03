

// SIZE 0x21c
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"






// SIZE 0x38
typedef struct {
	ENTITY_RECORD* house;
	char pad4[0xc];
	int x;
	int y;
	char pad18[0x18];
	int f30;
	int pad34;
} Item5a96;

#define HOUSES 768


extern char* d2_FileObjTable;
extern char* d2_CurrentWindow;
extern int d2_CurrentWindowId;
extern int g_14abb40;
extern int g_14abb44;
extern int g_14abb48;
extern int d2_DialogButtonAction;
extern int io_RightButtonReleased;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int d2_CurrentElementId;
extern char g_6aae98[];
extern unsigned char g_slot_table[414720];

int __cdecl amt_FindOfficeSlotByType(int, void*);
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
void __cdecl d2_CreateButtonRow(int, int, int*, int, ...);
void __cdecl d2_ClearWindowChildren(int, int);
int __cdecl d2_BuildPersonStatusDesc(Item5a96* s);
void __cdecl d2_DrawPersonCard(int, int, int, int, Item5a96*, int);
void __cdecl d2_SetElementEnabled(int i, int flag);
int __cdecl amt_ApplyForOffice(char*, int);
int __cdecl cm_GetCommandStatus(int);
void __cdecl cm_StepCommandQueue(void);
void __cdecl d2_DispatchTutorialInput(int, int, int, int);
int __cdecl amt_GetOfficeGroup(int a);
void __cdecl d2_RunOfficeListDialog(int, int, int, int, void*);
void __cdecl d2_NoopTargetPickerCallback(void);
void __cdecl d2_ShowAmtInfo(int, int);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
void __cdecl d2_SetElementEnabledVisibility(int, int);
int __cdecl amt_SubmitOfficeApplication(char*, int);
#define d2_SetElementEnabled d2_SetElementEnabledVisibility
#define amt_ApplyForOffice amt_SubmitOfficeApplication
#define AMT_ENTITIES ((ENTITY_RECORD*) g_slot_table)
#define AMT_FORM ((char*)0x62bd58)
#define AMT_BUTTON1 (*(int*)0x14409e0)
#define AMT_BUTTON2 (*(int*)0x14409e4)
#define AMT_BUTTON3 (*(int*)0x14409e8)
#define AMT_WINDOW_WIDTH (((GOLD_GUI_WINDOW*)d2_CurrentWindow)->width)
#else
#define AMT_ENTITIES ((ENTITY_RECORD*)gm_EntitySlotTable)
#define AMT_FORM g_6aae98
#define AMT_BUTTON1 g_14abb40
#define AMT_BUTTON2 g_14abb44
#define AMT_BUTTON3 g_14abb48
#define AMT_WINDOW_WIDTH (((int*)d2_CurrentWindow)[3])
#endif
/* ADDRESS: GOLD 0x005a0370 */
/* ADDRESS: GOLDDE 0x0058e1b0 */
int __cdecl d2_RunAmtsbewerbungDialog(ENTITY_RECORD* who, int id)
{
	int d;
	int ha;
	int res;
	int hc;
	int hb;
	int prev;
	int w;
	int ids[3];
	ENTITY_RECORD* houses[4];
	char info[0x18];
	Item5a96 items[4];
	int n;
	int j;
	int i;
	int off;
	int r;

	res = 0;
	d = -1;
	ha = -1;
	hb = -1;
	hc = -1;
	prev = -1;
	d2_DialogButtonAction = -1;
	do {
		if (amt_FindOfficeSlotByType(id, info) == 0) {
			d2_DialogCloseRequested = 1;
		}
		else {
			n = 0;
			for (j = 0; j < HOUSES; j++) {
				if (n >= 4) {
					break;
				}
				if (AMT_ENTITIES[j].entity_index != 0xffff && AMT_ENTITIES[j].unk_165[3] == id) {
					houses[n] = &AMT_ENTITIES[j];
					n++;
				}
			}
			if (prev != n) {
				prev = n;
				if (d == -1) {
					d = d2_LoadForm(0, 0, AMT_FORM);
					d2_CenterDialogWindows(d);
					d2_SetOverlayAnimation(0, 0);
					d2_SetForm(d, 1);
					io_AppendText((char*) (0x1a07), id + 0x253);
					d2_SetForm(d, 3);
					d2_CreateButtonRow(d2_CurrentWindowId, 0, ids, 3, AMT_BUTTON1, AMT_BUTTON2, AMT_BUTTON3);
					ha = ids[0];
					hb = ids[1];
					hc = ids[2];
				}
				d2_SetForm(d, 2);
				d2_ClearWindowChildren(d2_CurrentWindowId, 1);
				io_AppendText((char*) (0x1a0b));
				if (n <= 0) {
					io_AppendText((char*) (0x1a0c));
				}
				else {
					w = (AMT_WINDOW_WIDTH - *(short*) (d2_FileObjTable + 0x1ebd8) * 2) / 3;
					off = (AMT_WINDOW_WIDTH - *(short*) (d2_FileObjTable + 0x1ebd8) * 2) % 3 / 2;
					for (i = 0; i < n; i++) {
						items[i].x = off + (*(short*) (d2_FileObjTable + 0x1ebd8) + 10) * (i % 2) + (i % 2 + 1) * w - 10;
						items[i].f30 = 0;
						items[i].y = i / 2 * 0x41 * 2 + 0x28;
						items[i].house = houses[i];
						d2_BuildPersonStatusDesc(&items[i]);
						d2_DrawPersonCard(items[i].x, items[i].y, d2_CurrentWindowId, 0x56, &items[i], 1);
					}
				}
				if (n < 4 && ((ENTITY_SLOT*)who)->f_168 == 0) {
					d2_SetElementEnabled(ha, 1);
				}
				else {
					d2_SetElementEnabled(ha, 0);
				}
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ha) {
				r = amt_ApplyForOffice((char*)who, id);
				if (r != -1) {
					do {
						if (cm_GetCommandStatus(r) != 0) {
							break;
						}
						cm_StepCommandQueue();
					} while (1);
				}
				if (cm_GetCommandStatus(r) == 1) {
					res = 1;
				}
				d2_DispatchTutorialInput(0x2f, 0, 0, id);
			}
			else if (d2_CurrentElementId == hb) {
				r = amt_GetOfficeGroup(id);
				d2_RunOfficeListDialog(r, 0, 0, 0, d2_NoopTargetPickerCallback);
			}
			else if (d2_CurrentElementId == hc) {
				d2_ShowAmtInfo(id, 0);
			}
		}
	} while (main_RunFrameLoop(d2_RunAmtsbewerbungDialog, 0x677c7) != 0);
	if (d != -1) {
		d2_DestroyForm(d);
	}
	if (res != 0) {
		d2_DialogCloseRequested = 1;
		d2_DispatchTutorialInput(0x2f, 0, 1, id);
	}
	return res;
}

extern char str_dollar_C[];
extern char g_14aac34[];
extern char g_14aac38[];
extern char g_14aac3c[];
extern char g_67d370[];
extern int g_14aad38;
extern int io_RightButtonReleased;
extern int d2_DialogCloseRequested;
extern unsigned char g_slot_table[414720];
#if defined(REBREW_GOLD)
int __cdecl d2_AddElementToWindow(short, short, int, int);
#else
int __cdecl d2_AddElementToWindow(int, int, int, int);
#endif
int __cdecl d2_LoadForm(int, int, char*);
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_DestroyForm(int);
void __cdecl d2_SetForm(int, int);
void __cdecl d2_SetOverlayAnimation(int, int);
int __cdecl gm_CheckZunftPreismanipulation(char*);
unsigned int __cdecl gm_ExecZunftPreismanipulation(char*, int*);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_CheckActionBlocker(void*, int);
int __cdecl d2_ShowModalMessageBox(void*, int);
void __cdecl d3_EndCameraAndUiMode(void);
int __cdecl d2_CreateButtonRow(int, int, int*, int, ...);
void __cdecl d2_InitWindowBounds(int);
int __cdecl main_RunFrameLoop(void*, int);
extern int d2_DialogButtonAction; extern char * d2_Controls; extern int d2_CurrentWindowId; extern unsigned short gm_LocalPlayerSlot; extern char gm_EntitySlotTable[];
#if defined(REBREW_GOLD)
void __cdecl d2_UpdateWindowSpriteBounds(int);
extern int d2_CurrentElementId;
#define ZUNFT_ENTITIES ((ENTITY_RECORD*) g_slot_table)
#define ZUNFT_FORM ((char*)0x62be34)
#define ZUNFT_ERROR (*(int*)0x143fbd8)
#define ZUNFT_BUTTON1 (*(char**)0x143fad4)
#define ZUNFT_BUTTON2 (*(char**)0x143fad8)
#define ZUNFT_BUTTON3 (*(char**)0x143fadc)
#define ZUNFT_BOUNDS d2_UpdateWindowSpriteBounds
#define ZUNFT_CURRENT d2_CurrentElementId
#define ZUNFT_FLAG(id) ((*(D2_CONTROL_GOLD**)0xf8f080)[id].value_04c)
#define ZUNFT_SELECTED(id) ((*(D2_CONTROL_GOLD**)0xf8f080)[id].value_02c)
#define ZUNFT_GENDER(n) (((ENTITY_SLOT*)0x770b80)[n].gender.u8)
#define ZUNFT_GRADE(n) (((ENTITY_SLOT*)0x770b80)[n].grade.u8)
#else
#define ZUNFT_ENTITIES ((ENTITY_RECORD*)gm_EntitySlotTable)
#define ZUNFT_FORM "LOCATIONS\\ZUNFTHAUS\\LEVEL1"
#define ZUNFT_ERROR g_14aad38
#define ZUNFT_BUTTON1 (*(char**)&g_14aac34)
#define ZUNFT_BUTTON2 (*(char**)&g_14aac38)
#define ZUNFT_BUTTON3 (*(char**)&g_14aac3c)
#define ZUNFT_BOUNDS d2_InitWindowBounds
#define ZUNFT_CURRENT (*(int*)&g_67d370)
#define ZUNFT_FLAG(id) (((D2_CONTROL_TL*)*(void**)&d2_Controls)[id].value_05c)
#define ZUNFT_SELECTED(id) (((D2_CONTROL_TL*)*(void**)&d2_Controls)[id].value_03c)
#define ZUNFT_GENDER(n) (((ENTITY_RECORD*)gm_EntitySlotTable)[n].gender)
#define ZUNFT_GRADE(n) (((ENTITY_RECORD*)gm_EntitySlotTable)[n].unk_165[4])
#endif
/* ADDRESS: GOLD 0x005a1150 */
/* ADDRESS: GOLDTL 0x005aa480 */
/* ADDRESS: GOLDDE 0x0058ef90 */
void __cdecl d2_RunZunftPreismanipulationDialog(int menu)
{
	int sel[3];
	int pos[7][2] = {
		{0x40, 0x50},
		{0xc0, 0x50},
		{0x140, 0x50},
		{0x1c0, 0x50},
		{0x80, 0xb8},
		{0x100, 0xb8},
		{0x180, 0xb8}
	};
	int pa[5];
	int pb[5];
	int ids[7];
	int cur;
	int i;
	int j;
	int n;
	int h;
	n = gm_CheckZunftPreismanipulation((char*) ((unsigned long)&ZUNFT_ENTITIES[(unsigned int) *&gm_LocalPlayerSlot]));
	if (n != 1) {
		if (n == -1) {
			d2_ShowModalMessageBox((void*) ZUNFT_ERROR, 0);
			return;
		}
		d2_CheckActionBlocker((void*) ((unsigned long)&ZUNFT_ENTITIES[(unsigned int) *&gm_LocalPlayerSlot]), 3);
		return;
	}
	h = d2_LoadForm(0, 0, ZUNFT_FORM);
	d2_CenterDialogWindows(h);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 0);
	ZUNFT_BOUNDS(*&d2_CurrentWindowId);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1643));
	d2_SetForm(h, 2);
	i = 0;
	do {
		n = d2_AddElementToWindow(pos[i][0] - 0x28, pos[i][1] - 0x46, i + 0x5a2, *&d2_CurrentWindowId);
		ids[i] = n;
		i++;
		ZUNFT_FLAG(n) = 1;
	} while (i < 7);
	cur = 0;
	ZUNFT_SELECTED(ids[0]) = 1;
	d2_SetForm(h, 3);
	n = (unsigned int) *&gm_LocalPlayerSlot;
	if (ZUNFT_GENDER(n) == 0) {
		n = ZUNFT_GRADE(n) + 0x253;
	} else {
		n = ZUNFT_GRADE(n) + 0x27b;
	}
	io_AppendText((char*) (0x1644), n, 3, 0x1649);
	d2_SetForm(h, 4);
	d2_CreateButtonRow(*&d2_CurrentWindowId, 0, sel, 3,
	    ZUNFT_BUTTON1, ZUNFT_BUTTON2, ZUNFT_BUTTON3);
	*&d2_DialogButtonAction = -1;
	do {
		if (*&io_RightButtonReleased != 0) {
			*&d2_DialogCloseRequested = 1;
		}
		if (*&d2_DialogButtonAction != -1) {
			n = ZUNFT_CURRENT;
			if (n == sel[2]) {
				*&d2_DialogCloseRequested = 1;
			} else if (n == sel[0]) {
				n = *&gm_LocalPlayerSlot;
				pb[0] = 3;
				pb[1] = cur + 1;
				pb[2] = 1;
				gm_ExecZunftPreismanipulation((char*) &ZUNFT_ENTITIES[(unsigned int) n], pb);
				*&d2_DialogCloseRequested = 1;
			} else if (n == sel[1]) {
				pa[0] = 3;
				pa[1] = cur + 1;
				pa[2] = -1;
				gm_ExecZunftPreismanipulation((char*) &ZUNFT_ENTITIES[(unsigned int) *&gm_LocalPlayerSlot], pa);
				*&d2_DialogCloseRequested = 1;
			} else {
				j = 0;
				do {
					if (n == ids[j] && cur != j) {
						ZUNFT_SELECTED(ids[cur]) = 0;
						cur = j;
						ZUNFT_SELECTED(ids[j]) = 1;
						d2_SetForm(h, 3);
						io_AppendText((char*) ((int) &str_dollar_C));
						n = (unsigned int) *&gm_LocalPlayerSlot;
						if (ZUNFT_GENDER(n) == 0) {
							n = ZUNFT_GRADE(n) + 0x253;
						} else {
							n = ZUNFT_GRADE(n) + 0x27b;
						}
						io_AppendText((char*) (0x1644), n, 3, j + 0x1649);
						break;
					}
					j++;
				} while (j < 7);
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunZunftPreismanipulationDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
	d3_EndCameraAndUiMode();
}

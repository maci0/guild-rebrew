#if defined(REBREW_GOLD)
#include <string.h>
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_player.h"

typedef struct {
	char pad0[4];
	unsigned char type;
	char pad5[3];
	int key;
	int owner;
	char pad10[0x26];
	unsigned char flags;
	char pad37[0x21];
	int other;
	int extra;
	char pad60[0x98];
} Msg5c23b0;

extern unsigned short g_7e3f94;
extern double g_5eb8e8;
extern int g_14400d8;

int d2_LoadForm(short, short, char*);
void d2_CenterTopLevelWindows(int);
int gm_CalculateGebaeudeValue(unsigned char*, int);
int gm_AmountToUnits(int, unsigned char);
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
void d2_SetElementValue(int, ...);
void d2_SetOverlayAnimation(int, int);
int main_RunFrameLoop(int, unsigned int);
void* gm_SearchTable67(int);
int d2_GetControlValue(int);
int gm_ConvertUnitsToAmount(int, unsigned char);
void cm_SendCopyEntityData(char*);
void d2_ShowModalMessageBox(int, int);
void d2_FreeWindowSlot(int);

void d2_ShowSellGebaeudeDialog(BUILDING_RECORD* e);
/* ADDRESS: GOLD 0x005b6aa0 */
void d2_ShowSellGebaeudeDialog(BUILDING_RECORD* e)
{
	Msg5c23b0 m;
	int id;
	int win;
	int p;
	int v;
	int h;
	void* ret;

	id = e->entity_id.s32;
	win = d2_LoadForm(0, 0, "Panel\\Gebaeude_Verkaufen_pergament");
	d2_CenterTopLevelWindows(win);
	p = gm_CalculateGebaeudeValue((unsigned char*) e, e->condition_percent.c);
	v = gm_AmountToUnits(p, gm_ActiveTownIndex);
	d2_SetForm(win, 2);
	h = d2_GetWindowListItem(
		win,
		2,
		io_AppendText((char*) 0x17c5, e,
			*(unsigned short*) ((char*) &g_7e3f94 + gm_ActiveTownIndex * 0x2f4) * 2 + 0x9a8));
	d2_SetElementValue(
		h,
		(int) (v * dbl_0_5),
		(int) (v * g_5eb8e8),
		v);
	d2_SetOverlayAnimation(0, 0);
	main_RunFrameLoop(0, 0x677c7);
	do {
		ret = gm_SearchTable67(id);
		if ((e->state_flags.u16 & 0x400) || ret == 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 0) {
			memset(&m, 0, sizeof(m));
			m.type = 0x1b;
			m.owner = -1;
			m.flags = 2;
			m.key = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
			m.other = e->entity_id.s32;
			m.extra = gm_ConvertUnitsToAmount(d2_GetControlValue(h), gm_ActiveTownIndex);
			cm_SendCopyEntityData((char*) &m);
			d2_ShowModalMessageBox(g_14400d8, 0);
			d2_DialogCloseRequested = 1;
		} else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) (void*) d2_ShowSellGebaeudeDialog, 0x677c7) != 0);
	d2_FreeWindowSlot(win);
}
#else
#include <string.h>

/* SIZE 0xf8 */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
typedef struct {
	char pad0[4];
	unsigned char type;
	char pad5[3];
	int key;
	int owner;
	char pad10[0x26];
	unsigned char flags;
	char pad37[0x21];
	int other;

	int extra;
	char pad60[0x98];
} Msg5c23b0;

#include "Develop/DieGildeAddOn/game/game_player.h"

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
int gm_CalculateGebaeudeValue(void*, int);
int gm_AmountToUnits(int, unsigned char);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
void d2_SetOverlayAnimation(int, int);
int main_RunFrameLoop(void*, int);
int gm_SearchTable67(int);
int d2_GetControlValue(int);
int gm_ConvertUnitsToAmount(int, unsigned char);
void cm_SendCopyEntityData(Msg5c23b0*);
int d2_ShowModalMessageBox(int, int);
void d2_DestroyForm(int);

extern char* txt_SellBuildingConfirmMsg;

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x5a47f0: addresses read from its body (D18) */
#define ADDR_8680B4 0x810154
#else
#define ADDR_8680B4 0x8680b4
#endif
/* ADDRESS: GOLDTL 0x005c23b0 */
/* ADDRESS: GOLDDETL 0x005a47f0 */
void d2_ShowSellGebaeudeDialog(BUILDING_RECORD* e)
{
	Msg5c23b0 m;
	int id;

	int win;
	int p;
	int v;
	int h;
	int ret;

	id = e->entity_id.s32;
	win = d2_LoadForm(0, 0, "Panel\\Gebaeude_Verkaufen_pergament");
	d2_CenterDialogWindows(win);
	p = gm_CalculateGebaeudeValue(e, e->condition_percent.c);
	v = gm_AmountToUnits(p, gm_ActiveTownIndex);
	d2_SetForm(win, 2);
	h = d2_GetWindowListItem(
		win,
		2,
		io_AppendText((char*) (0x17c5), e, *(unsigned short*) (gm_ActiveTownIndex * 0x2f4 + ADDR_8680B4) * 2 + 0x9a8)
	);
	d2_SetElementValue(h, (int) (v * 0.5), (int) (v * 1.5), v);
	d2_SetOverlayAnimation(0, 0);
	main_RunFrameLoop(0, 0x677c7);
	do {
		ret = gm_SearchTable67(id);
		if ((e->state_flags.u16 & 0x400) || ret == 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 2) {
			memset(&m, 0, sizeof(m));
			m.type = 0x1b;
			m.owner = -1;
			m.flags = 2;
			m.key = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
			m.other = e->entity_id.s32;
			m.extra = gm_ConvertUnitsToAmount(d2_GetControlValue(h), gm_ActiveTownIndex);
			cm_SendCopyEntityData(&m);
			d2_ShowModalMessageBox((int) txt_SellBuildingConfirmMsg, 0);
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowSellGebaeudeDialog, 0x677c7) != 0);
	d2_DestroyForm(win);
}
#endif

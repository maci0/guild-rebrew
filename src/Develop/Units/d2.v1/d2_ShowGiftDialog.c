#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/d2_gui.h"
int gm_CalcPersonWealth(int);
int gm_AccumulateTyped2(char*);
int io_AppendText(char*, ...);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int d2_GetWindowListItem(int, int, int);
void d2_SetElementValue(int, ...);
int gm_AmountToUnits(int, unsigned char);
int gm_ConvertUnitsToAmount(int, int);
int gm_CheckEntityStock(void*, int, int);
void cm_RequestMoveCredits(int, int, char, int);
void cm_BeginPacketFieldDelta(void*, int);
int cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, char*);
void cm_RequestChangeAttribute(void);
int cm_SendLogAction(char*);
void cm_SendTraceEnd(char*);
int d2_GetControlValue(int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
extern int io_RightButtonReleased;
#define SHP_REC (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define SHP_ID (*(unsigned short*) SHP_REC)
#include "Develop/DieGildeAddOn/game/game_data.h"
/* ADDRESS: GOLDTL 0x005d2470 */
/* ADDRESS: GOLDDETL 0x005b3cd0 */
/* ADDRESS: GOLDDE 0x005c6050 */
/* ADDRESS: GOLD 0x005c61a0 */
int d2_ShowGiftDialog(void* arg2Arg, void* target)
{
	ENTITY_SLOT* arg2 = (ENTITY_SLOT*) arg2Arg;
	unsigned char _mk_26 = -1;
	int v14 = _mk_26;
	int ebp;
	int gm_CalcPersonWealth(unsigned short);
	int gm_ConvertUnitsToAmount(int, unsigned char);
	int gm_CheckEntityStock(void*, int, signed char);
	int flag;
	int dlg;
	int confirm = -1;
	int vc = -1;
	int hv;
	int uv;
	int slider;
#include "Develop/DieGildeAddOn/game/entity_record.h"
	slider = -1;
	v14 = MAX(0x640, (int) (gm_CalcPersonWealth(SHP_ID) * 0.005f));
	ebp = MAX(0xc80, (int) MIN((float) (gm_CalcPersonWealth(SHP_ID) * 0.05f), gm_AccumulateTyped2(SHP_REC)));
	if (ebp <= 0) {
		return 0;
	}
	flag = (arg2->f_1c8.u32 >> 5) & 1;
	dlg = d2_LoadForm(0, 0, "misc\\geschenck");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1f4c));
	if (flag != 0) {
		io_AppendText((char*) (0x1f4f));
	}
	else {
		slider = d2_GetWindowListItem(
			dlg,
			1,
			io_AppendText((char*) (0x1f4d), *(unsigned short*) target, *&gm_ActiveTownIndex)
		);
		hv = io_AppendText((char*) (0x1f4e));
		confirm = d2_GetWindowListItem(dlg, 1, hv);
		vc = d2_GetWindowListItem(dlg, 1, hv + 1);
		d2_SetElementValue(
			slider,
			gm_AmountToUnits(v14, *&gm_ActiveTownIndex),
			gm_AmountToUnits(ebp, *&gm_ActiveTownIndex),
			gm_AmountToUnits(v14, *&gm_ActiveTownIndex)
		);
	}
	ebp = 0;
	*&d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (*&d2_DialogButtonAction == -1 || flag != 0) {
			continue;
		}
		if (d2_CurrentElementId == confirm) {
			uv = gm_ConvertUnitsToAmount(d2_GetControlValue(slider), *&gm_ActiveTownIndex);
			if (gm_CheckEntityStock((void*) SHP_REC, uv, *&gm_ActiveTownIndex) != 0) {
				int flags;
				flags = arg2->f_1c8.u32;
				flags |= 0x20;
				cm_SendLogAction("gift");
				cm_RequestMoveCredits(
					((ENTITY_SLOT*) target)->entity_id.s32,
					arg2->entity_id.s32,
					*&gm_ActiveTownIndex,
					uv
				);
				cm_BeginPacketFieldDelta(arg2, arg2->entity_id.s32);
				cm_AppendPacketFieldDelta(4, 1, 0x1c8, (char*) &flags);
				cm_RequestChangeAttribute();
				cm_SendTraceEnd("gift");
			}
			d2_DialogCloseRequested = 1;
			ebp = 1;
		}
		else if (d2_CurrentElementId == vc) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowGiftDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return ebp;
}

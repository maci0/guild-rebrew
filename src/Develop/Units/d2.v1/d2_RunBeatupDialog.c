/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
/* clang-format on */
extern char str_misc_perga_rolle[];
int gm_CalcPersonWealth(unsigned short id);
int gm_CheckPrivilege(int, int, void*);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
void io_FormatTextBuffer(char*, int, ...);
void d2_ShowModalMessageBox(char*, int);
int gm_CheckEntityStock(int, int, char);
int he_HasNoActiveEvent04b(unsigned short*, int);
int he_HasNoActiveAction0x2e(unsigned short*, int);
int he_HasNoActiveAction0x88(unsigned short*, int);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_SetOverlayAnimation(int, int);
int d2_GetWindowListItem(int, int, int);
int io_AppendText(char*, ...);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
int main_RunFrameLoop(int, int);
void d2_DestroyForm(int);
int gm_SelectRandomEntityCandidate(unsigned short*);
void cm_SendLogAction(char*);
void cm_SendTraceEnd(char*);
void cm_SendCopyEntityData(void*);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x005bf9e0 */
/* ADDRESS: GOLDDETL 0x005a1e20 */
/* ADDRESS: GOLDDE 0x005b3f30 */
int d2_RunBeatupDialog(unsigned short* entity)
{
	unsigned int data[136];
	unsigned char evt[0x100];
	char text[1024];
	int t[6];
	int idx;
	int res;
	int i;
	int timeout;
	int hwnd;
	HE_ACTION_RECORD* query;
	int r;

	for (i = 0; i < 136; i++) {
		data[i] = 0;
	}
	timeout = *&gm_LocalPlayerSlot;
	idx = -1;
	res = 0;
	data[0] = 1;
	r = gm_CalcPersonWealth(*(unsigned short*) (timeout * 0x21c + (unsigned long) &gm_EntitySlotTable));
	timeout = ((float) r * 0.0085f);
	if (gm_CheckPrivilege(0x1b, *&gm_LocalPlayerSlot * 0x21c + (int) &gm_EntitySlotTable, data) & 2) {
		timeout /= 2;
	}
	query = he_StartHandlungSearch(2, 2, *&gm_LocalPlayerSlot, 0, 0x1a);
	while (query) {
		if (query->f_b4.s32 == *(int*) (entity + 2)) {
			io_FormatTextBuffer(text, 0x170a, *entity);
			d2_ShowModalMessageBox(text, 4);
			return 0;
		}
		query = he_fn_Handlung();
	}
	if (!gm_CheckEntityStock(
			*&gm_LocalPlayerSlot * 0x21c + (int) &gm_EntitySlotTable,
			timeout,
			*(char*) &gm_ActiveTownIndex
		)) {
		return 0;
	}
	if (!he_HasNoActiveEvent04b(entity, *&gm_LocalPlayerSlot * 0x21c + (int) &gm_EntitySlotTable)) {
		io_FormatTextBuffer((char*) evt, 0x170b, *entity);
		d2_ShowModalMessageBox((char*) evt, 0);
		return 0;
	}
	if (!he_HasNoActiveAction0x2e(entity, *&gm_LocalPlayerSlot * 0x21c + (int) &gm_EntitySlotTable)) {
		io_FormatTextBuffer((char*) evt, 0x170c, *entity);
		d2_ShowModalMessageBox((char*) evt, 0);
		return 0;
	}
	if (!he_HasNoActiveAction0x88(entity, *&gm_LocalPlayerSlot * 0x21c + (int) &gm_EntitySlotTable)) {
		io_FormatTextBuffer((char*) evt, 0x409f);
		d2_ShowModalMessageBox((char*) evt, 0);
		return 0;
	}
	hwnd = d2_LoadForm(0, 0, (char*) &str_misc_perga_rolle);
	d2_CenterDialogWindows(hwnd);
	d2_SetForm(hwnd, 1);
	d2_SetOverlayAnimation(0, 0);
	if (entity) {
		d2_SetForm(hwnd, 1);
		idx = d2_GetWindowListItem(hwnd, 1, io_AppendText((char*) (0x1708), 0x1711, timeout, *entity));
	}
	for (i = 0; i < 6; i++) {
		t[i] = -1;
	}
	t[0] = hwnd;
	t[1] = 2;
	t[2] = 3;
	t[3] = 4;
	t[4] = 3;
	t[5] = 0x15;
	d2_DrawLawCandidateStatus(t);
	while (main_RunFrameLoop((int) d2_RunBeatupDialog, 0x677c7)) {
		if (io_RightButtonReleased || *&d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
#if defined(REBREW_GOLD)
#define BEATUP_BTN_VAL 0
#else
#define BEATUP_BTN_VAL 2
#endif
		if (*&d2_DialogButtonAction == BEATUP_BTN_VAL && idx != -1 && d2_CurrentElementId == idx) {
			evt[4] = 0x1a;
			((HE_MESSAGE_HEADER*) evt)->f_8.u32 =
				*(unsigned int*) (*&gm_LocalPlayerSlot * 0x21c + (unsigned long) &gm_EntityIdField);
			((HE_MESSAGE_HEADER*) evt)->f_c.u32 = *(unsigned int*) (d2_VisitedBuilding + 1);
			evt[0x36] = 1;
			*(unsigned int*) (evt + 0x84) = timeout;
			*(unsigned int*) (evt + 0x60) = *(unsigned int*) (entity + 2);
			*(unsigned int*) (evt + 0x58) = gm_SelectRandomEntityCandidate(entity);
			cm_SendLogAction((char*) ((int) &str_misc_perga_rolle + 0x2c));
			cm_SendCopyEntityData(evt);
			cm_SendTraceEnd((char*) ((int) &str_misc_perga_rolle + 0x2c));
			io_FormatTextBuffer(text, 0x1709, *entity);
			d2_ShowModalMessageBox(text, 0);
			d2_DialogCloseRequested = 1;
			res = 1;
		}
	}
	d2_DestroyForm(hwnd);
	return res;
}

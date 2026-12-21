int d2_ClearWindowChildren();
int d2_AddElementToWindow();
int d2_SetFormVisibility();
int d2_CenterDialogWindows();
int d2_DestroyForm();
int d2_GetWindowListItem();
int d2_SetForm();
int d2_SetOverlayAnimation();
int gm_ResolveWirtshausOffer();
int gm_IsDiceStageValid();
int gm_ExecuteDiceStage();
int ai_EvalBlackjackAction();
int gm_UpdateDiceGameState();
int cm_RequestTransferCurrencyNoKill();
int gm_LookupEntityRecordById();
int gm_AmountToUnits();
int io_AppendText(char*, ...);
int io_FormatTextBuffer();
void d3_EndCameraAndUiMode(void);
int d2_InitWindowBounds();
int main_RunFrameLoop();
int d2_ShowWirtshausRules();
void d2_ShowWirtshausDiceStep(
	unsigned char* a0,
	unsigned char* a1,
	int mode,
	int windowId,
	int formId,
	int duration,
	int a6
);
int d2_ShowWirtshausRoundResult();
int d2_BuildPersonStatusDesc();
int d2_DrawPersonCard();
int d2_ShowWirtshausRoundResultTail();
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
/* ADDRESS: GOLD 0x00597f50 */
/* ADDRESS: GOLDTL 0x005a1130 */
/* ADDRESS: GOLDDETL 0x00585fb0 */
/* ADDRESS: GOLDDE 0x00597e70 */
int d2_ShowWirtshausRoundResult(char* a0, int window)
{
	char* self;
	int i;
	int x;
	int y;

	d2_SetForm(window, 2);
	d2_ClearWindowChildren(*&d2_CurrentWindowId, 1);
	d2_SetForm(window, 3);
	d2_ClearWindowChildren(*&d2_CurrentWindowId, 1);
	self = a0;

	if (*(unsigned char*) (*(char**) (self + 0xc) + 2) == 6) {
		d2_SetForm(window, 3);
		io_AppendText((char*) ((int) &str_CZ_s), *(char**) (self + 0xc) + 0x30);
		i = 0;
		x = 0x1c;
		y = 0x1d;
		while (i < *(unsigned char*) (self + 0x10)) {
			d2_AddElementToWindow(x, y, *(unsigned char*) (self + 0x18 + i) + 0x75a, *&d2_CurrentWindowId);
			i++;
			if (i % 8 == 0) {
				x = 0;
			}
			else {
				x += 0x3a;
			}
			y = 0x1d + (i > 7 ? 0x29 : 0);
		}
	}
	else {
		d2_SetForm(window, 2);
		io_AppendText((char*) ((int) &str_CZ_s), *(char**) (self + 0xc) + 0x30);
		i = 0;
		x = 0x1c;
		y = 0x1d;
		while (i < *(unsigned char*) (self + 0x10)) {
			if (*(int*) (self + 0x28) == 4) {
				d2_AddElementToWindow(x, y, 0x761, *&d2_CurrentWindowId);
			}
			else {
				d2_AddElementToWindow(x, y, *(unsigned char*) (self + 0x18 + i) + 0x75a, *&d2_CurrentWindowId);
			}
			i++;
			if (i % 8 == 0) {
				x = 0;
			}
			else {
				x += 0x3a;
			}
			y = 0x1d + (i > 7 ? 0x29 : 0);
		}
	}

	if (*(unsigned char*) (*(char**) (self + 0x30) + 2) == 6) {
		d2_SetForm(window, 3);
		io_AppendText((char*) ((int) &str_CZ_s), *(char**) (self + 0x30) + 0x30);
		i = 0;
		x = 0x1c;
		y = 0x1d;
		while (i < *(unsigned char*) (self + 0x34)) {
			d2_AddElementToWindow(x, y, *(unsigned char*) (self + 0x3c + i) + 0x75a, *&d2_CurrentWindowId);
			i++;
			if (i % 8 == 0) {
				x = 0;
			}
			else {
				x += 0x3a;
			}
			y = 0x1d + (i > 7 ? 0x29 : 0);
		}
	}
	else {
		d2_SetForm(window, 2);
		io_AppendText((char*) ((int) &str_CZ_s), *(char**) (self + 0x30) + 0x30);
		i = 0;
		x = 0x1c;
		y = 0x1d;
		while (i < *(unsigned char*) (self + 0x34)) {
			if (*(int*) (self + 0x28) == 4) {
				d2_AddElementToWindow(x, y, 0x761, *&d2_CurrentWindowId);
			}
			else {
				d2_AddElementToWindow(x, y, *(unsigned char*) (self + 0x3c + i) + 0x75a, *&d2_CurrentWindowId);
			}
			i++;
			if (i % 8 == 0) {
				x = 0;
			}
			else {
				x += 0x3a;
			}
			y = 0x1d + (i > 7 ? 0x29 : 0);
		}
	}

	d2_SetForm(window, 4);
	d2_ClearWindowChildren(*&d2_CurrentWindowId, 1);
	if ((*(int*) (self + 8) == 5 && *(unsigned char*) (*(char**) (self + 0xc) + 2) == 6) ||
		(*(int*) (self + 8) == 6 && *(unsigned char*) (*(char**) (self + 0x30) + 2) == 6)) {
		return io_AppendText((char*) (0x1887), *(int*) (self + 0x54));
	}
	return io_AppendText((char*) (0x1888), *(int*) (self + 0x54) / 2);
}

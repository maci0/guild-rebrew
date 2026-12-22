/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern char io_LastKeyScancode;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

typedef struct {
	char pad[0x21c];
} Player;
/* SIZE 0x21c */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
extern int d2_SoeldnerMessageText;
extern char s_68d704[];
extern char str_misc_Messagebox[];
extern char* txt_TextEntries[];

int gm_CheckEntityStock(Player*, int, char);
int d2_LoadForm(int, int, char*);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int gm_AccumulateTyped2(Player*);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
void d2_CenterDialogWindows(int);
int main_RunFrameLoop(void*, int);
int d2_ShowModalMessageBox(int, int);
int d2_GetControlValue(int);
void d2_DestroyForm(int);

#if defined(REBREW_GOLD)
#define SOELDNER_FORM str_misc_Messagebox
#define SOELDNER_PLAYER ((Player*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot])
#define SOELDNER_LOOP main_LoopFlags
#define SOELDNER_MESSAGE ((int) txt_TextEntries[6709])
#define SOELDNER_KEY io_LastKeyScancode
#define SOELDNER_ACCEPT 0
#else
#define SOELDNER_FORM s_68d704
#define SOELDNER_PLAYER ((Player*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot])
#define SOELDNER_LOOP main_LoopFlags
#define SOELDNER_MESSAGE d2_SoeldnerMessageText
#define SOELDNER_KEY io_LastKeyScancode
#define SOELDNER_ACCEPT 2
#endif

/* ADDRESS: GOLDDETL 0x00597f50 */
/* ADDRESS: GOLD 0x005aa0d0 */
/* ADDRESS: GOLDDE 0x005a9f80 */
int d2_PromptSoeldnerAmountDialog(void)
{
	int timer;
	int r;
	int dlg;
	int ctl;
	int v;

	r = 0;
	timer = SOELDNER_LOOP;
	if (gm_CheckEntityStock(SOELDNER_PLAYER, 0x140, (*(char*) &gm_ActiveTownIndex)) == 0) {
		return 0;
	}
	dlg = d2_LoadForm(0, 0, SOELDNER_FORM);
	ctl = d2_GetWindowListItem(dlg, 0, io_AppendText((char*) (0x1a34), (unsigned char) (*(char*) &gm_ActiveTownIndex)));
	v = gm_AccumulateTyped2(SOELDNER_PLAYER);
	if (v >= 0x12c0) {
		v = 0x12c0;
	}
	d2_SetElementValue(ctl, 0xa, v / 32, 0xa);
	d2_CenterDialogWindows(dlg);
	if (main_RunFrameLoop((void*) d2_PromptSoeldnerAmountDialog, timer) != 0) {
		do {
			if (d2_DialogButtonAction != SOELDNER_ACCEPT) {
				if (d2_DialogButtonAction == 1 || SOELDNER_KEY == 1) {
					d2_DialogCloseRequested = 1;
					r = 0;
				}
			}
			else {
				d2_ShowModalMessageBox(SOELDNER_MESSAGE, 4);
				d2_DialogCloseRequested = 1;
				r = d2_GetControlValue(ctl);
			}
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((void*) d2_PromptSoeldnerAmountDialog, timer) != 0);
	}
	d2_DestroyForm(dlg);
	return r;
}

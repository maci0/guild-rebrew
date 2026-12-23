#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char str_Berufe_Messagebox_Meisterpruefung[];
#include "Develop/client_types.h"

extern pos14_7f4c00 gm_GameTime;

/* Button code of the refusal in this message box. */
#ifdef REBREW_GOLD
#define BUTTON_REFUSE 0
#else
#define BUTTON_REFUSE 2
#endif

void he_FreeAction(char* a);
int d2_CreateActionPopupSlot(char* a, int b, int c, char* d, int e);
void d2_CenterDialogWindows(int id);
void d2_SetForm(int a, int b);
void d3snd_QueueSound(int a, int b, char* c, int d, int e);
int io_AppendText(char*, ...);
int gm_CompareGameTime(void* first_time, void* second_time);

/* ADDRESS: GOLDTL 0x0057b1f0 */
/* ADDRESS: GOLDDETL 0x00561050 */
/* ADDRESS: GOLD 0x00572ce0 */
/* ADDRESS: GOLDDE 0x00572a50 */
void he_RunMeisterpruefung(char* a)
{
	int state;

	state = ((HE_ACTION_RECORD*) a)->action_state;
	if (state == -2) {
		if (*(int*) (a + 0x74) != 0) {
			d2_CloseActionPopup(a);
		}
		he_FreeAction(a);
		return;
	}
	switch (state) {
	case 1:
		if (gm_CompareGameTime((void*) &gm_GameTime, a + 0x52) > 0) {
			goto activate;
		}
		if (*(int*) (a + 0x74) == 0) {
			((HE_ACTION_RECORD*) a)->action_state = 0;
			return;
		}
		if (*&he_ActivePromptActorId != *(int*) (*(int*) (a + 0x74) + 8)) {
			return;
		}
		if (*&d2_DialogButtonAction == -1) {
			return;
		}
		if (*&d2_DialogButtonAction == BUTTON_REFUSE) {
			he_ApplyAction0x92Favor(a);
			d2_CloseActionPopup(a);
			he_FreeAction(a);
			return;
		}
		if (*&d2_DialogButtonAction != 1) {
			return;
		}
	activate:
		he_RemoveAction0x92Favor(a);
		d2_CloseActionPopup(a);
		he_FreeAction(a);
		return;
	case 0:
		if (*(int*) (a + 0x74) == 0) {
			d2_CreateActionPopupSlot(a, 0, 0, (char*) &str_Berufe_Messagebox_Meisterpruefung, 0x5ec);
		}
		if (*(int*) (a + 0x74) == 0) {
			he_FreeAction(a);
			return;
		}
		d2_CenterDialogWindows(*(int*) (*(int*) (a + 0x74) + 8));
		d2_SetForm(*(int*) (*(int*) (a + 0x74) + 8), 0);
		io_AppendText((char*) ((int) &str_dollar_C));
		io_AppendText((char*) (0x411c), ((HE_ACTION_RECORD*) a)->f_b8);
		d3snd_QueueSound(-7, 0, "_NACHRICHTEN_FRIEDHOF_07", -1, 0);
		((HE_ACTION_RECORD*) a)->action_state = 1;
	}
}

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int d2_NetLobbyForm;
extern int d2_NetLobbyEditCharBtnId;
extern int g_14b5d48;
extern int g_14b5d4c;
extern int g_14b5d50;
extern int g_9baadc;
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern char d2_NetLobbyReadyButtonId[];
extern char d2_NetLobbyLeaveBtnId[];

void d2_SetForm(int, int);
void d2_CreateButtonRow(int, int, char*, int, ...);

/* ADDRESS: GOLDDETL 0x00578dc0 */
void d2_InitNetLobbyButtons(void)
{
	d2_SetForm(d2_NetLobbyForm, 4);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, d2_NetLobbyReadyButtonId, 2, g_14b5d48, g_14b5d4c);
	d2_SetForm(d2_NetLobbyForm, 8);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, d2_NetLobbyLeaveBtnId, 1, g_14b5d50);
	if (g_9baadc == 0x7f) {
#if defined(REBREW_GOLD)
		((D2_CONTROL_GOLD*) d2_Controls)[d2_NetLobbyEditCharBtnId].hidden = 1;
#else
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_NetLobbyEditCharBtnId].disabled)) = 1;
#endif
	}
}

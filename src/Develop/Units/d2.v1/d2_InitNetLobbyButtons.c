/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int d2_NetLobbyEditCharBtnId;
#include "Develop/DieGildeAddOn/command/lobbycommands.h"
#include "Develop/Units/vfs/txt_text_ids.h"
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
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0,
		d2_NetLobbyReadyButtonId,
		2,
		(int) txt_TextEntries[17034],
		(int) txt_TextEntries[17035]
	);
	d2_SetForm(d2_NetLobbyForm, 8);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, d2_NetLobbyLeaveBtnId, 1, (int) txt_TextEntries[17036]);
	if (d2_BrowserSelectedHost.slot_state == 0x7f) {
#if defined(REBREW_GOLD)
		((D2_CONTROL_GOLD*) d2_Controls)[d2_NetLobbyEditCharBtnId].hidden = 1;
#else
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_NetLobbyEditCharBtnId].disabled)) = 1;
#endif
	}
}

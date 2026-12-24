#include "Develop/DieGildeAddOn/game/game_data.h"
int d2_NetLobbyForm = 0xffffffff;
extern int d2_NetLobbyForm;

void d2_SetForm(int, int);
#include "Develop/Units/d2.v1/d2_window_scrollbar.h"

/* ADDRESS: GOLDDETL 0x00578e50 */
/* ADDRESS: GOLDDE 0x0058a9d0 */
void d2_InitNetLobbyScrollbar(void)
{
	int count_label_id;
	int up_button_id;
	int down_button_id;
	int scroll_window;

	if (d2_NetLobbyForm != -1) {
		d2_SetForm(d2_NetLobbyForm, 5);
		scroll_window = d2_CurrentWindowId;
		d2_SetForm(d2_NetLobbyForm, 6);
		D2_WINDOW_SCROLLBAR(
			0,
			0,
			d2_CurrentWindowId,
			scroll_window,
			0x35,
			&down_button_id,
			&up_button_id,
			&count_label_id
		);
	}
}

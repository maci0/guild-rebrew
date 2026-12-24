typedef struct {
	int x0;
	char pad4[0x14];
	int x18;
	int* x1c;
	int x20;
	unsigned char x24;
} Req;
/* SIZE 0x28 */

#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

void d2_CreateButtonRow(int, int, int*, int, ...);
void d2_SetElementEnabled(int, int);
void d2_SetFormVisibility(int, int);
int d2_RunRentGraveDialog(char*, int, unsigned char);
int main_RunFrameLoop(void*, int);

/* ADDRESS: GOLDDETL 0x00572950 */
/* ADDRESS: GOLDDE 0x00584410 */
void d2_RunRentAGraveMenu(char* input, Req* s)
{
	int ids[2];
	int ok;
	int cancel;

	d2_CreateButtonRow(s->x18, 0, ids, 2, (int) txt_TextEntries[16664], (int) txt_TextEntries[16665]);
	ok = ids[0];
	cancel = ids[1];
	if (*s->x1c == 3) {
		d2_SetElementEnabled(cancel, 0);
	}
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				d2_SetFormVisibility(s->x0, 0);
				if (d2_ShowGraveyardConfirm((int) input, s->x20, s->x24) == 1) {
					d2_DialogCloseRequested = 1;
				}
				d2_SetFormVisibility(s->x0, 1);
			}
			else if (d2_CurrentElementId == cancel) {
				d2_SetFormVisibility(s->x0, 0);
				if (d2_RunRentGraveDialog(input, s->x20, s->x24) == 1) {
					d2_DialogCloseRequested = 1;
				}
				d2_SetFormVisibility(s->x0, 1);
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunRentAGraveMenu, 0x677c7) != 0);
}

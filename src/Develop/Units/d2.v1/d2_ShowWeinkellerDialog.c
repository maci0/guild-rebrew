#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char* txt_TextEntries[];
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/d2_gui.h"

int d2_LoadForm(int a, int b, char* name);
void d2_CenterDialogWindows(int k);
int d2_SetForm(int k, int i);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void* handler_fn, int flags);
int gm_CountChildren(char* e, int* out_count);
int d2_ShowModalMessageBox(char* text, int flags);
int d2_DestroyForm(int k);

#if defined(REBREW_GOLD)
#define WEINKELLER_OK_ACTION 0
#else
#define WEINKELLER_OK_ACTION 2
#endif

/* ADDRESS: GOLDTL 0x005a06a0 */
/* ADDRESS: GOLDDETL 0x00585520 */
/* ADDRESS: GOLDDE 0x005973f0 */
void d2_ShowWeinkellerDialog(void)
{
	char* slot;
	int h;
	int n;
	int mode;

	slot = (char*) &gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 0x21c;
	h = d2_LoadForm(0, 0, "locations\\wohnsitz\\weinkeller");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x42cf));
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x42d1));
	while (main_RunFrameLoop((void*) d2_ShowWeinkellerDialog, 0x677c7) != 0) {
		if (*&io_RightButtonReleased != 0) {
			*&d2_DialogCloseRequested = 1;
		}
		else if (*(char*) ((int) &io_RightButtonReleased + 0xe21) != 0) {
			*&d2_DialogCloseRequested = 1;
		}
		else if ((mode = *&d2_DialogButtonAction) == WEINKELLER_OK_ACTION) {
			n = 0;
			if (gm_CountChildren(slot, &n) != 0) {
				gm_ApplyEntityHealthDelta(((ENTITY_SLOT*) slot)->entity_index.u16, -2000);
			}
			else {
				d2_ShowModalMessageBox((char*) *(int*) ((int) &txt_TextEntries + (n != 0 ? 0x42d3 : 0x42d2) * 4), 0);
				*&d2_DialogCloseRequested = 1;
			}
		}
		else if (mode == 1) {
			*&d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(h);
}

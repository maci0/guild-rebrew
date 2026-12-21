/* SIZE 0x274 */
#include "Develop/Units/d2.v1/d2_gui.h"
typedef struct {
	char pad0[0x228];
	int items[16];
	int owner2;
	int owner1;
	signed char first;
	signed char count;
} Panel;

extern int d2_PagedPanelParityToggle;
#include "Develop/DieGildeAddOn/game/game_data.h"

void d2_TurnBookPagesBack(Panel*);
void d2_TurnBookPagesForward(Panel*);

/* ADDRESS: GOLDDETL 0x0051d9c0 */
/* ADDRESS: GOLDDE 0x0052f600 */
void d2_UpdatePagedPanel(Panel* panel)
{
	int i;

	if (panel == 0) {
		return;
	}
	for (i = 0; i < panel->count; i++) {
		if (i < panel->first || i > panel->first + 1) {
			d2_SetGroupVisibility(panel->items[i], 0);
		}
	}
	if (panel->owner1 != -1 && d2_CurrentElementId == panel->owner1 && io_LeftButtonClicked != 0) {
		d2_TurnBookPagesBack(panel);
	}
	if (panel->owner2 != -1 && d2_CurrentElementId == panel->owner2 && io_LeftButtonClicked != 0) {
		d2_TurnBookPagesForward(panel);
	}
	for (i = panel->first + (unsigned char) d2_PagedPanelParityToggle; i < panel->count; i++) {
		if (i > panel->first + (unsigned char) d2_PagedPanelParityToggle) {
			break;
		}
		d2_RenderFormToTextures(panel->items[i]);
	}
	*(unsigned char*) &d2_PagedPanelParityToggle ^= 1;
}

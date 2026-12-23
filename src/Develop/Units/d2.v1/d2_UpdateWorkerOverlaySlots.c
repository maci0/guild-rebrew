#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_worker_overlay.h"

int d2_AddElementToWindow(D2_COORD x, D2_COORD y, int image, int window);
void d2_SetLabelText(int element, char* text);
void d2_SetControlText(int element, char* text);
void d2_SetElementFont(int element, int font_id);
char* gm_StartFilteredEntitySearch(int arg_count, ...);
char* gm_EntityAccumulate(void* entity);
void io_FormatTextBuffer(char* buf, int fmt, ...);
void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);
extern char str_empty[];
extern char* txt_TextEntries[];

/* ADDRESS: GOLDTL 0x005b6130 */
/* ADDRESS: GOLDDETL 0x00598930 */
/* ADDRESS: GOLD 0x005aaaf0 */
/* ADDRESS: GOLDDE 0x005aa9a0 */
void d2_UpdateWorkerOverlaySlots(int book_window, int current_building)
{
	char label_text[512];
	int i;
	char* display_entity;
	int element_id;

	for (i = 0; i < d2_WorkerOverlay.count; i++) {
		if (*(int*) (d2_WorkerOverlay.carts[i] + 0x24) != 0) {
			display_entity =
				gm_StartFilteredEntitySearch(1, 1, *(int*) (*(int*) (d2_WorkerOverlay.carts[i] + 0x24) + 0xb4));
			if (display_entity != 0) {
				io_FormatTextBuffer(label_text, 0x1a3e, display_entity);
			}
		}
		else {
			display_entity = gm_EntityAccumulate(d2_WorkerOverlay.carts[i]);
			if (*display_entity == 'D') {
				display_entity = gm_MarketEntity;
			}
			io_FormatTextBuffer(label_text, 0x1a3f, display_entity);
		}
		if (d2_WorkerOverlay.labels[i] != -1) {
			d2_SetLabelText(d2_WorkerOverlay.labels[i], label_text);
			if ((char*) current_building != display_entity && d2_WorkerOverlay.buttons[i] == -1) {
				element_id = d2_AddElementToWindow(0, i * 0x78 + 0x5a, 5, d2_CurrentWindowId);
				d2_WorkerOverlay.buttons[i] = element_id;
				((D2_GUI_CONTROL*) d2_Controls)[element_id].value_05c = 1;
				((D2_GUI_CONTROL*) d2_Controls)[d2_WorkerOverlay.buttons[i]].associated_object = display_entity;
				d2_SetElementFont(d2_WorkerOverlay.buttons[i], 0x56);
				((D2_GUI_CONTROL*) d2_Controls)[d2_WorkerOverlay.buttons[i]].flags_1d0 = 3;
			}
			if (d2_WorkerOverlay.buttons[i] != -1) {
				d2_SetControlText(d2_WorkerOverlay.buttons[i], txt_TextEntries[0x1a3d]);
			}
		}
	}
	if (((char*) book_window)[0x270] == 2 && d2_DialogButtonAction == 5) {
		for (i = 0; i < 3; i++) {
			if (d2_WorkerOverlay.buttons[i] != -1 && d2_CurrentElementId == d2_WorkerOverlay.buttons[i]) {
				d2_EnterBuildingObjekt(
					((D2_GUI_CONTROL*) d2_Controls)[d2_WorkerOverlay.buttons[i]].associated_object,
					-1,
					str_empty
				);
			}
		}
	}
}

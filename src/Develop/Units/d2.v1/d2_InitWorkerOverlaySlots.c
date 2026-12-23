#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_worker_overlay.h"

int gm_FindHeadIconIndex(char* name);
int gm_CollectEntityCarts(char* a, void** out);
int d2_SetForm(int k, int i);
int d2_AddElementToWindow(D2_COORD x, D2_COORD y, int image, int window);
int d2_ShowTxt(D2_COORD x, D2_COORD y, char* text, int win);
void d2_SetControlText(int element, char* text);
void d2_SetElementFont(int element, int font_id);
char* gm_StartFilteredEntitySearch(int arg_count, ...);
char* gm_EntityAccumulate(void* entity);
int io_AppendText(char* format_selector, ...);
void io_FormatTextBuffer(char* buf, int fmt, ...);
extern char* txt_TextEntries[];

/* ADDRESS: GOLDTL 0x005b5eb0 */
/* ADDRESS: GOLDDETL 0x005986b0 */
/* ADDRESS: GOLD 0x005aa850 */
/* ADDRESS: GOLDDE 0x005aa700 */
void d2_InitWorkerOverlaySlots(char* window_context, char* building)
{
	int worker_icons[4];
	char label_text[512];
	int i;
	char* display_entity;
	int element_id;
	char* cart;

	d2_WorkerOverlay.count = 0;
	for (i = 0; i < 3; i++) {
		d2_WorkerOverlay.buttons[i] = -1;
		d2_WorkerOverlay.labels[i] = -1;
	}
	d2_SetForm(*(int*) (window_context + 0x234), 1);
	io_AppendText("$C");
	io_AppendText((char*) 0x1a1f);
	d2_SetForm(*(int*) (window_context + 0x234), 3);
	d2_WorkerOverlay.count = gm_CollectEntityCarts(building, (void**) d2_WorkerOverlay.carts);
	if (d2_WorkerOverlay.count > 3) {
		d2_WorkerOverlay.count = 3;
	}
	for (i = 0; i < d2_WorkerOverlay.count; i++) {
		worker_icons[0] = gm_FindHeadIconIndex("arbeiter_MANN");
		worker_icons[1] = gm_FindHeadIconIndex("handwerker_MANN");
		worker_icons[2] = gm_FindHeadIconIndex("handwerker2_MANN");
		worker_icons[3] = gm_FindHeadIconIndex("handwerker3_MANN");
		d2_AddElementToWindow(0xe, i * 0x6e + 8, 0x5db, d2_CurrentWindowId);
		d2_AddElementToWindow(
			0x10,
			i * 0x6e + 10,
			worker_icons[*(int*) (d2_WorkerOverlay.carts[i] + 2) & 3] + 0x639,
			d2_CurrentWindowId
		);
		d2_AddElementToWindow(0x50, i * 0x78, *(unsigned short*) d2_WorkerOverlay.carts[i] + 0x4b1, d2_CurrentWindowId);
		cart = d2_WorkerOverlay.carts[i];
		if (*(int*) (cart + 0x24) != 0) {
			display_entity = gm_StartFilteredEntitySearch(1, 1, *(int*) (*(int*) (cart + 0x24) + 0xb4));
			if (display_entity != 0) {
				io_FormatTextBuffer(label_text, 0x1a3e, display_entity);
			}
		}
		else {
			display_entity = gm_EntityAccumulate(cart);
			if (*display_entity == 'D') {
				display_entity = gm_MarketEntity;
			}
			io_FormatTextBuffer(label_text, 0x1a3e, display_entity);
		}
		element_id = d2_ShowTxt(0, i * 0x78 + 0x48, label_text, d2_CurrentWindowId);
		d2_WorkerOverlay.labels[i] = element_id;
		d2_SetElementFont(element_id, 0x56);
		if (building != display_entity) {
			element_id = d2_AddElementToWindow(0, i * 0x78 + 0x5a, 5, d2_CurrentWindowId);
			d2_WorkerOverlay.buttons[i] = element_id;
			((D2_GUI_CONTROL*) d2_Controls)[element_id].value_05c = 1;
			((D2_GUI_CONTROL*) d2_Controls)[d2_WorkerOverlay.buttons[i]].associated_object = display_entity;
			d2_SetElementFont(d2_WorkerOverlay.buttons[i], 0x56);
			d2_SetControlText(d2_WorkerOverlay.buttons[i], txt_TextEntries[0x1a3d]);
			((D2_GUI_CONTROL*) d2_Controls)[d2_WorkerOverlay.buttons[i]].flags_1d0 = 3;
		}
	}
}

D2_WORKER_OVERLAY d2_WorkerOverlay;

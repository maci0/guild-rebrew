#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_14abc14; /* 0x14abc14 */

typedef struct {
	int count;
	int workers[3];
	int overlays[3];
	int labels[3];
} WorkerOverlaySlotsState;
#define D2_WORKER_OVERLAY_STATE (*(WorkerOverlaySlotsState*) &d2_WorkerOverlayCartCount)

int d2_AddElementToWindow(short x, short y, int id, int win);
void d2_SetLabelText(int element, char* text);
void d2_SetControlText(int element, int text);
void d2_SetElementFont(int element, int font_id);
char* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);
char* gm_EntityAccumulate(int entity);
void io_FormatTextBuffer(char* buf, char* fmt, ...);
void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x4c]; /* Gold: 0x10 less than GoldTL, record size 0x2ec */
	int value_05c;
	char pad50[0x1c0 - 0x50];
	int flags_1d0;
	char pad1c4[0x2e8 - 0x1c4];
	void* associated_object;
} D2_CONTROL_TL;
#endif
extern char str_empty[];
/* ADDRESS: GOLD 0x005aaaf0 */
/* ADDRESS: GOLDDE 0x005aa9a0 */
void d2_UpdateWorkerOverlaySlots(int book_window, int current_building)
{
	char label[512];
	int assigned_entity;
	char* display_name;
	int worker_record_or_control_id;
	unsigned int worker_index_or_overlay_id;
	unsigned int display_name_format_id;
	int* overlay_id_cursor;

	worker_index_or_overlay_id = 0;
	if ((int) worker_index_or_overlay_id < d2_WorkerOverlayCartCount) {
		do {
			worker_record_or_control_id = D2_WORKER_OVERLAY_STATE.workers[worker_index_or_overlay_id];
			assigned_entity = *(int*) (worker_record_or_control_id + 0x24);
			if (assigned_entity) {
				display_name = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (assigned_entity + 0xb4));
				if (display_name) {
					display_name_format_id = 0x1a3e;
					io_FormatTextBuffer(label, (char*) display_name_format_id, display_name);
				}
			}
			else {
				display_name = gm_EntityAccumulate(worker_record_or_control_id);
				if (*display_name == 'D') {
					display_name = gm_MarketEntity;
				}
				display_name_format_id = 0x1a3f;
				io_FormatTextBuffer(label, (char*) display_name_format_id, display_name);
			}
			worker_record_or_control_id = D2_WORKER_OVERLAY_STATE.labels[worker_index_or_overlay_id];
			if (worker_record_or_control_id != -1) {
				d2_SetLabelText(worker_record_or_control_id, label);
				if ((char*) current_building != display_name &&
					D2_WORKER_OVERLAY_STATE.overlays[worker_index_or_overlay_id] == -1) {
					worker_record_or_control_id = d2_AddElementToWindow(0, worker_index_or_overlay_id * 0x78 + 0x5a, 5, d2_CurrentWindowId);
					D2_WORKER_OVERLAY_STATE.overlays[worker_index_or_overlay_id] = worker_record_or_control_id;
					((D2_CONTROL_TL*) d2_Controls)[worker_record_or_control_id].value_05c = 1;
					((D2_CONTROL_TL*) d2_Controls)[D2_WORKER_OVERLAY_STATE.overlays[worker_index_or_overlay_id]]
						.associated_object = display_name;
					d2_SetElementFont(D2_WORKER_OVERLAY_STATE.overlays[worker_index_or_overlay_id], 0x56);
					((D2_CONTROL_TL*) d2_Controls)[D2_WORKER_OVERLAY_STATE.overlays[worker_index_or_overlay_id]]
						.flags_1d0 = 3;
				}
				worker_record_or_control_id = D2_WORKER_OVERLAY_STATE.overlays[worker_index_or_overlay_id];
				if (worker_record_or_control_id != -1) {
					d2_SetControlText(worker_record_or_control_id, g_14abc14);
				}
			}
			worker_index_or_overlay_id += 1;
		} while ((int) worker_index_or_overlay_id < d2_WorkerOverlayCartCount);
	}

	if (*(char*) (book_window + 0x270) == 2 && d2_DialogButtonAction == 5) {
		overlay_id_cursor = D2_WORKER_OVERLAY_STATE.overlays;
		do {
			worker_index_or_overlay_id = *overlay_id_cursor;
			if (worker_index_or_overlay_id != -1 && d2_CurrentElementId == worker_index_or_overlay_id) {
				d2_EnterBuildingObjekt(
					((D2_CONTROL_TL*) d2_Controls)[worker_index_or_overlay_id].associated_object,
					-1,
					(int) str_empty
				);
			}
			overlay_id_cursor += 1;
		} while ((int) overlay_id_cursor < (int) (D2_WORKER_OVERLAY_STATE.labels));
	}
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_14abc14; /* 0x14abc14 */

typedef struct {
	int count;
	int workers[3];
	int overlays[3];
	int labels[3];
} WorkerOverlaySlotsState;
#define D2_WORKER_OVERLAY_STATE (*(WorkerOverlaySlotsState*) &d2_WorkerOverlayCartCount)

int d2_AddElementToWindow(int x, int y, int id, int win);
void d2_SetLabelText(int element, char* text);
void d2_SetControlText(int element, int text);
void d2_SetElementFont(int element, int font_id);
char* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);
char* gm_EntityAccumulate(int entity);
void io_FormatTextBuffer(char* buf, char* fmt, ...);
void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);
#include "Develop/Units/d2.v1/d2_gui.h"
extern char str_empty[];
/* ADDRESS: GOLDTL 0x005b6130 */
/* ADDRESS: GOLDDETL 0x00598930 */
void d2_UpdateWorkerOverlaySlots(int book_window, int current_building)
{
	char label[512];
	int assigned_entity;
	char* display_name;
	int worker_record_or_control_id;
	unsigned int worker_index_or_overlay_id;
	unsigned int display_name_format_id;
	int* overlay_id_cursor;

	worker_index_or_overlay_id = 0;
	if ((int) worker_index_or_overlay_id < d2_WorkerOverlayCartCount) {
		unsigned int overlay_y;
		overlay_y = 0x5a;
		do {
			worker_record_or_control_id = D2_WORKER_OVERLAY_STATE.workers[worker_index_or_overlay_id];
			assigned_entity = *(int*) (worker_record_or_control_id + 0x24);
			if (assigned_entity) {
				display_name = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (assigned_entity + 0xb4));
				if (display_name) {
					display_name_format_id = 0x1a3e;
					io_FormatTextBuffer(label, (char*) display_name_format_id, display_name);
				}
			}
			else {
				display_name = gm_EntityAccumulate(worker_record_or_control_id);
				if (*display_name == 'D') {
					display_name = gm_MarketEntity;
				}
				display_name_format_id = 0x1a3f;
				io_FormatTextBuffer(label, (char*) display_name_format_id, display_name);
			}
			worker_record_or_control_id = D2_WORKER_OVERLAY_STATE.labels[worker_index_or_overlay_id];
			if (worker_record_or_control_id != -1) {
				d2_SetLabelText(worker_record_or_control_id, label);
				if ((char*) current_building != display_name &&
					D2_WORKER_OVERLAY_STATE.overlays[worker_index_or_overlay_id] == -1) {
					worker_record_or_control_id = d2_AddElementToWindow(0, overlay_y, 5, d2_CurrentWindowId);
					D2_WORKER_OVERLAY_STATE.overlays[worker_index_or_overlay_id] = worker_record_or_control_id;
					((D2_CONTROL_TL*) d2_Controls)[worker_record_or_control_id].value_05c = 1;
					((D2_CONTROL_TL*) d2_Controls)[D2_WORKER_OVERLAY_STATE.overlays[worker_index_or_overlay_id]]
						.associated_object = display_name;
					d2_SetElementFont(D2_WORKER_OVERLAY_STATE.overlays[worker_index_or_overlay_id], 0x56);
					((D2_CONTROL_TL*) d2_Controls)[D2_WORKER_OVERLAY_STATE.overlays[worker_index_or_overlay_id]]
						.flags_1d0 = 3;
				}
				worker_record_or_control_id = D2_WORKER_OVERLAY_STATE.overlays[worker_index_or_overlay_id];
				if (worker_record_or_control_id != -1) {
					d2_SetControlText(worker_record_or_control_id, g_14abc14);
				}
			}
			worker_index_or_overlay_id += 1;
			overlay_y += 0x78;
		} while ((int) worker_index_or_overlay_id < d2_WorkerOverlayCartCount);
	}

	if (*(char*) (book_window + 0x270) == 2 && d2_DialogButtonAction == 5) {
		overlay_id_cursor = D2_WORKER_OVERLAY_STATE.overlays;
		do {
			worker_index_or_overlay_id = *overlay_id_cursor;
			if (worker_index_or_overlay_id != -1 && d2_CurrentElementId == worker_index_or_overlay_id) {
				d2_EnterBuildingObjekt(
					((D2_CONTROL_TL*) d2_Controls)[worker_index_or_overlay_id].associated_object,
					-1,
					(int) str_empty
				);
			}
			overlay_id_cursor += 1;
		} while ((int) overlay_id_cursor < (int) (D2_WORKER_OVERLAY_STATE.labels));
	}
}
#endif

#if defined(REBREW_GOLD)
typedef short D2_TEXT_COORD;

typedef struct D2_CONTROL_GOLD {
	char pad_000[0x4c];
	int field_004c;
	char pad_0050[0x1c0 - 0x50];
	int field_01c0;
	char pad_01c4[0x2e8 - 0x1c4];
	char* field_02e8;
} D2_CONTROL_GOLD;

extern int g_6f40a0;
extern char* g_6f40a4[3];
extern int g_6f40b0[3];
extern int g_6f40bc[3];
extern int d2_CurrentWindowId;
extern char* gm_MarketEntity;
extern D2_CONTROL_GOLD* d2_Controls;
extern char* g_1440ab4;

int d2_SetForm(int k, int i);
int io_AppendText(char* format_selector, ...);
int gm_CollectEntityCarts(char* a, void** out);
int gm_FindHeadIconIndex(char* name);
int d2_AddElementToWindow(short x, short y, int image, int window);
unsigned short* gm_StartFilteredEntitySearch(int arg_count, ...);
int gm_EntityAccumulate(void* entity);
void io_FormatTextBuffer(char* output, int format_selector, ...);
int d2_ShowTxt(D2_TEXT_COORD x, D2_TEXT_COORD y, char* text, int win);
void d2_AssignElementFont(int id, int value);
void d2_SetControlText(int id, char* text);
/* ADDRESS: GOLD 0x005aa850 */
void d2_InitWorkerOverlaySlots(char* window_context, char* building)
{
	int worker_icons[4];
	char label_text[512];
	int* label_cursor;
	int cart_index;
	char* display_entity;
	int element_id;

	g_6f40a0 = 0;
	label_cursor = &g_6f40bc[0];
	do {
		label_cursor[-3] = -1;
		label_cursor[0] = -1;
		label_cursor++;
	} while ((int) label_cursor < 0x6f40c8);
	d2_SetForm(*(int*) (window_context + 0x234), 1);
	io_AppendText("$C");
	io_AppendText((char*) 0x1a1f);
	d2_SetForm(*(int*) (window_context + 0x234), 3);
	g_6f40a0 = gm_CollectEntityCarts(building, (void**) g_6f40a4);
	if (g_6f40a0 > 3) {
		g_6f40a0 = 3;
	}
	for (cart_index = 0; cart_index < g_6f40a0; cart_index++) {
		worker_icons[0] = gm_FindHeadIconIndex("arbeiter_MANN");
		worker_icons[1] = gm_FindHeadIconIndex("handwerker_MANN");
		worker_icons[2] = gm_FindHeadIconIndex("handwerker2_MANN");
		worker_icons[3] = gm_FindHeadIconIndex("handwerker3_MANN");
		d2_AddElementToWindow(0xe, cart_index * 0x6e + 8, 0x5db, d2_CurrentWindowId);
		d2_AddElementToWindow(
			0x10,
			cart_index * 0x6e + 10,
			worker_icons[*(int*) (g_6f40a4[cart_index] + 2) & 3] + 0x639,
			d2_CurrentWindowId
		);
		d2_AddElementToWindow(
			0x50,
			cart_index * 0x78,
			*(unsigned short*) g_6f40a4[cart_index] + 0x4b1,
			d2_CurrentWindowId
		);
		if (*(int*) (g_6f40a4[cart_index] + 0x24) != 0) {
			display_entity =
				(char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (*(int*) (g_6f40a4[cart_index] + 0x24) + 0xb4));
			if (display_entity != 0) {
				io_FormatTextBuffer(label_text, 0x1a3e, display_entity);
			}
		}
		else {
			display_entity = (char*) gm_EntityAccumulate(g_6f40a4[cart_index]);
			if (*display_entity == 'D') {
				display_entity = gm_MarketEntity;
			}
			io_FormatTextBuffer(label_text, 0x1a3e, display_entity);
		}
		element_id = d2_ShowTxt(0, cart_index * 0x78 + 0x48, label_text, d2_CurrentWindowId);
		g_6f40bc[cart_index] = element_id;
		d2_AssignElementFont(element_id, 0x56);
		if (building != display_entity) {
			element_id = d2_AddElementToWindow(0, cart_index * 0x78 + 0x5a, 5, d2_CurrentWindowId);
			g_6f40b0[cart_index] = element_id;
			d2_Controls[element_id].field_004c = 1;
			d2_Controls[g_6f40b0[cart_index]].field_02e8 = display_entity;
			d2_AssignElementFont(g_6f40b0[cart_index], 0x56);
			d2_SetControlText(g_6f40b0[cart_index], g_1440ab4);
			d2_Controls[g_6f40b0[cart_index]].field_01c0 = 3;
		}
	}
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#ifndef REBREW_GOLD
extern char* d2_Controls; /* 0x1015ea0, GUI pool, stride 0x2f4 */
#endif
extern char* gm_MarketEntity; /* 0x773d78 */
extern int g_14abc14;
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x4c];
	int value_05c;
	char pad50[0x1c0 - 0x50];
	int flags_1d0;
	char pad1c4[0x2e8 - 0x1c4];
	void* associated_object;
} D2_CONTROL_TL;
#endif
int gm_FindHeadIconIndex(char* name);
int d2_SetForm(int k, int i);
int d2_AddElementToWindow(int x, int y, int id, int win);
void d2_SetElementFont(int i, int v);
void d2_SetControlText(int element, int text);
char* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);
char* gm_EntityAccumulate(int entity);
int gm_CollectEntityCarts(char* a, void** out);
int io_AppendText(char*, ...);
void io_FormatTextBuffer(char* buf, int fmt, ...);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x5986b0: addresses read from its body (D18) */
#define WORKER_LABEL_IDS 0x72027c
#define WORKER_LABEL_IDS_END 0x720288
#define WORKER_CART_RECORDS 0x720264
#else
#define WORKER_LABEL_IDS 0x777cdc
#define WORKER_LABEL_IDS_END 0x777ce8
#define WORKER_CART_RECORDS 0x777cc4
#endif
#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x5986b0: paired native operands (D18) */
#define WORKER_OVERLAY_IDS 0x720270
#else
#define WORKER_OVERLAY_IDS 0x777cd0
#endif
/* ADDRESS: GOLDTL 0x005b5eb0 */
/* ADDRESS: GOLDDETL 0x005986b0 */
void d2_InitWorkerOverlaySlots(char* window_context, char* building)
{
	int worker_icons[4];
	char label_text[512];
	int* label_cursor;
	int cart_index;
	int cart_count;
	int cart_record;
	int label_id;
	int overlay_id;
	char* display_entity;

	label_cursor = (int*) WORKER_LABEL_IDS;
	d2_WorkerOverlayCartCount = 0;
	do {
		label_cursor[-3] = -1;
		label_cursor[0] = -1;
		label_cursor++;
	} while ((int) label_cursor < WORKER_LABEL_IDS_END);
	d2_SetForm(*(int*) (window_context + 0x234), 1);
	io_AppendText(str_dollar_C);
	io_AppendText((char*) (0x1a1f));
	d2_SetForm(*(int*) (window_context + 0x234), 3);
	cart_count = gm_CollectEntityCarts(building, (void**) WORKER_CART_RECORDS);
	d2_WorkerOverlayCartCount = cart_count;
	if (cart_count > 3) {
		d2_WorkerOverlayCartCount = 3;
	}
	cart_index = 0;
	if (cart_index < d2_WorkerOverlayCartCount) {
		do {
			worker_icons[0] = gm_FindHeadIconIndex("arbeiter_MANN");
			worker_icons[1] = gm_FindHeadIconIndex("handwerker_MANN");
			worker_icons[2] = gm_FindHeadIconIndex("handwerker2_MANN");
			worker_icons[3] = gm_FindHeadIconIndex("handwerker3_MANN");
			d2_AddElementToWindow(0xe, cart_index * 0x6e + 8, 0x5db, d2_CurrentWindowId);
			d2_AddElementToWindow(
				0x10,
				cart_index * 0x6e + 10,
				worker_icons[*(int*) (*(volatile int*) (cart_index * 4 + WORKER_CART_RECORDS) + 2) & 3] + 0x639,
				d2_CurrentWindowId
			);
			d2_AddElementToWindow(
				0x50,
				cart_index * 0x78,
				*(unsigned short*) (*(volatile int*) (cart_index * 4 + WORKER_CART_RECORDS)) + 0x4b1,
				d2_CurrentWindowId
			);
			cart_record = *(volatile int*) (cart_index * 4 + WORKER_CART_RECORDS);
			if (*(int*) (cart_record + 0x24) != 0) {
				display_entity =
					gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (*(int*) (cart_record + 0x24) + 0xb4));
				if (display_entity != 0) {
					io_FormatTextBuffer(label_text, 0x1a3e, display_entity);
				}
			}
			else {
				display_entity = gm_EntityAccumulate(cart_record);
				if (*display_entity == 'D') {
					display_entity = gm_MarketEntity;
				}
				io_FormatTextBuffer(label_text, 0x1a3e, display_entity);
			}
			label_id = d2_ShowTxt(0, cart_index * 0x78 + 0x48, label_text, d2_CurrentWindowId);
			*(int*) (cart_index * 4 + WORKER_LABEL_IDS) = label_id;
			d2_SetElementFont(label_id, 0x56);
			if (building != display_entity) {
				overlay_id = d2_AddElementToWindow(0, cart_index * 0x78 + 0x5a, 5, d2_CurrentWindowId);
				*(int*) (cart_index * 4 + WORKER_OVERLAY_IDS) = overlay_id;
				((volatile D2_CONTROL_TL*) d2_Controls)[overlay_id].value_05c = 1;
				((volatile D2_CONTROL_TL*) d2_Controls)[*(volatile int*) (cart_index * 4 + WORKER_OVERLAY_IDS)]
					.associated_object = display_entity;
				d2_SetElementFont(*(volatile int*) (cart_index * 4 + WORKER_OVERLAY_IDS), 0x56);
				d2_SetControlText(*(volatile int*) (cart_index * 4 + WORKER_OVERLAY_IDS), g_14abc14);
				((D2_CONTROL_TL*) d2_Controls)[*(volatile int*) (cart_index * 4 + WORKER_OVERLAY_IDS)].flags_1d0 = 3;
			}
			cart_index++;
		} while (cart_index < d2_WorkerOverlayCartCount);
	}
}
#endif

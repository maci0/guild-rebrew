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
void d2_InitWorkerOverlaySlots(char* windowContext, char* entityName)
{
	int workerIcons[4];
	char buf[512];
	int* p;
	int i;
	char* name;
	int id;

	g_6f40a0 = 0;
	p = &g_6f40bc[0];
	do {
		p[-3] = -1;
		p[0] = -1;
		p++;
	} while ((int) p < 0x6f40c8);
	d2_SetForm(*(int*) (windowContext + 0x234), 1);
	io_AppendText("$C");
	io_AppendText((char*) 0x1a1f);
	d2_SetForm(*(int*) (windowContext + 0x234), 3);
	g_6f40a0 = gm_CollectEntityCarts(entityName, (void**) g_6f40a4);
	if (g_6f40a0 > 3) {
		g_6f40a0 = 3;
	}
	for (i = 0; i < g_6f40a0; i++) {
		workerIcons[0] = gm_FindHeadIconIndex("arbeiter_MANN");
		workerIcons[1] = gm_FindHeadIconIndex("handwerker_MANN");
		workerIcons[2] = gm_FindHeadIconIndex("handwerker2_MANN");
		workerIcons[3] = gm_FindHeadIconIndex("handwerker3_MANN");
		d2_AddElementToWindow(0xe, i * 0x6e + 8, 0x5db, d2_CurrentWindowId);
		d2_AddElementToWindow(
			0x10,
			i * 0x6e + 10,
			workerIcons[*(int*) (g_6f40a4[i] + 2) & 3] + 0x639,
			d2_CurrentWindowId
		);
		d2_AddElementToWindow(0x50, i * 0x78, *(unsigned short*) g_6f40a4[i] + 0x4b1, d2_CurrentWindowId);
		if (*(int*) (g_6f40a4[i] + 0x24) != 0) {
			name = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (*(int*) (g_6f40a4[i] + 0x24) + 0xb4));
			if (name != 0) {
				io_FormatTextBuffer(buf, 0x1a3e, name);
			}
		}
		else {
			name = (char*) gm_EntityAccumulate(g_6f40a4[i]);
			if (*name == 'D') {
				name = gm_MarketEntity;
			}
			io_FormatTextBuffer(buf, 0x1a3e, name);
		}
		id = d2_ShowTxt(0, i * 0x78 + 0x48, buf, d2_CurrentWindowId);
		g_6f40bc[i] = id;
		d2_AssignElementFont(id, 0x56);
		if (entityName != name) {
			id = d2_AddElementToWindow(0, i * 0x78 + 0x5a, 5, d2_CurrentWindowId);
			g_6f40b0[i] = id;
			d2_Controls[id].field_004c = 1;
			d2_Controls[g_6f40b0[i]].field_02e8 = name;
			d2_AssignElementFont(g_6f40b0[i], 0x56);
			d2_SetControlText(g_6f40b0[i], g_1440ab4);
			d2_Controls[g_6f40b0[i]].field_01c0 = 3;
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

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x5986b0: addresses read from its body (D18) */
#define ADDR_777CDC 0x72027c
#define ADDR_777CE8 0x720288
#define ADDR_777CC4 0x720264
#else
#define ADDR_777CDC 0x777cdc
#define ADDR_777CE8 0x777ce8
#define ADDR_777CC4 0x777cc4
#endif
#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x5986b0: paired native operands (D18) */
#define ADDR_777CD0 0x720270
#else
#define ADDR_777CD0 0x777cd0
#endif
/* ADDRESS: GOLDTL 0x005b5eb0 */
/* ADDRESS: GOLDDE 0x005986b0 */
void d2_InitWorkerOverlaySlots(char* windowContext, char* entityName)
{
	int _dummy_11;
	char _pad_22[8];
	int workerIcons[4];
	char buf[512];
	int* p;
	int i;
	register int y;
	int x;
	int sx;
	int zx;
	int v;
	char* name;

	p = (int*) ADDR_777CDC;
	d2_WorkerOverlayCartCount = 0;
	do {
		p[-3] = -1;
		p[0] = -1;
		p++;
	} while ((int) p < ADDR_777CE8);
	d2_SetForm(*(int*) (windowContext + 0x234), 1);
	io_AppendText(str_dollar_C);
	io_AppendText((char*) (0x1a1f));
	d2_SetForm(*(int*) (windowContext + 0x234), 3);
	v = gm_CollectEntityCarts(entityName, (void**) ADDR_777CC4);
	d2_WorkerOverlayCartCount = v;
	if (v > 3) {
		d2_WorkerOverlayCartCount = 3;
	}
	i ^= i;
	if (i < d2_WorkerOverlayCartCount) {
		x = 0x5a;
		y = 10;
		sx = 0x48;
		zx = 0;
		do {
			workerIcons[0] = gm_FindHeadIconIndex("arbeiter_MANN");
			workerIcons[1] = gm_FindHeadIconIndex("handwerker_MANN");
			workerIcons[2] = gm_FindHeadIconIndex("handwerker2_MANN");
			workerIcons[3] = gm_FindHeadIconIndex("handwerker3_MANN");
			d2_AddElementToWindow(0xe, y - 2, 0x5db, d2_CurrentWindowId);
			d2_AddElementToWindow(
				0x10,
				y,
				workerIcons[*(int*) (*(volatile int*) (i * 4 + ADDR_777CC4) + 2) & 3] + 0x639,
				d2_CurrentWindowId
			);
			d2_AddElementToWindow(
				0x50,
				zx,
				*(unsigned short*) (*(volatile int*) (i * 4 + ADDR_777CC4)) + 0x4b1,
				d2_CurrentWindowId
			);
			v = *(volatile int*) (i * 4 + ADDR_777CC4);
			if (*(int*) (v + 0x24) != 0) {
				name = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (*(int*) (v + 0x24) + 0xb4));
				if (name != 0) {
					io_FormatTextBuffer(buf, 0x1a3e, name);
				}
			}
			else {
				name = gm_EntityAccumulate(v);
				if (*name == 'D') {
					name = gm_MarketEntity;
				}
				io_FormatTextBuffer(buf, 0x1a3e, name);
			}
			v = d2_ShowTxt(0, sx, buf, d2_CurrentWindowId);
			*(int*) (i * 4 + ADDR_777CDC) = v;
			d2_SetElementFont(v, 0x56);
			if (entityName != (name)) {
				v = d2_AddElementToWindow(0, x, 5, d2_CurrentWindowId);
				*(int*) (i * 4 + ADDR_777CD0) = v;
				*(volatile unsigned int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[v].value_05c)) = 1;
				; /*
									 .associated_object) = name;
			*/
				d2_SetElementFont(
					(((D2_CONTROL_TL*) d2_Controls)[*(volatile int*) (i * 4 + ADDR_777CD0)].associated_object = name,
					 *(volatile int*) (i * 4 + ADDR_777CD0)),
					0x56
				);
				d2_SetControlText(*(volatile int*) (i * 4 + ADDR_777CD0), g_14abc14);
				*(unsigned int*) (&((D2_CONTROL_TL*) d2_Controls)[*(volatile int*) (i * 4 + ADDR_777CD0)].flags_1d0) =
					3;
			}
			i++;
			y += 0x6e;
			sx += 0x78;
			zx += 0x78;
			x += 0x78;
		} while (i < d2_WorkerOverlayCartCount);
	}
}
#endif

#include "Develop/Units/d2.v1/d2_win_view_tl.h"
void d2_ClearSurface(int a);

#if defined(REBREW_GOLD)

#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"

extern int d2_CurrentWindowId; /* 0x006ed938 */
extern char s_005feb68[];      /* 0x005feb68 */
extern char s_005feb3c[];      /* 0x005feb3c */

void ReportClientMessage(const char* msg);
int d2_ClearSurfaceClippedRect(int x, int y, int width, int height, char* surface);

#else
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
extern int d2_CurrentWindowId;

#include "Develop/Units/Error/error_message.h"
typedef struct Win {
	int pad0;
	int left;
	int x;
	short h;
	short pad0e;
	int margin;
	unsigned char flags;
	char pad15[0x28 - 0x15];
	int* children;
	int count;
	char pad30[0x38 - 0x30];
	int surface;
	char* text;
	char pad40[0x254 - 0x40];
	int view;
	int base;
	int sel;
	int off;
	int pos;
	int scroll;
	char pad26c[0x290 - 0x26c];
	int used;
	char pad294[0x3a0 - 0x294];
	void* tex;
	float alpha;
	char pad3a8[0x3b8 - 0x3a8];
	int hot[3];
	char pad3c4[0x3cc - 0x3c4];
} Win;

extern char s_67d844[];
extern char s_67d818[];

void d2_ClearSurfaceRect(int a, int b, int c, int d, int e);
typedef struct {
	int i[0x3cc / 4];
} D2_PAINTBOX_WIN;

extern int d2_ResourceOffset;
extern char s_67d890[];
extern char s_67d868[];

int d2_GetResourceData(int id);
void d2_LockSurface(int surf);
void d2_DrawSpriteFromSet(int x, int y, int surf, int src, int mode);
void d2_UnlockSurface(int surf);

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00476700 */
/* ADDRESS: GOLDDE 0x00476710 */
void d2_ClearPaintbox(void)
{
	GOLD_GUI_WINDOW* m;

	m = &d2_Windows[d2_CurrentWindowId];
	if (m->active == 0) {
		ReportClientMessage(s_005feb68);
		return;
	}
	if (m->surface == 0) {
		ReportClientMessage(s_005feb3c);
		return;
	}
	d2_ClearSurface(m->surface);
}

/* ADDRESS: GOLD 0x00476750 */
/* ADDRESS: GOLDDE 0x00476760 */
void d2_ClearPaintboxRect(int x, int y, int width, int height)
{
	char* window;
	int paintbox;

	window = (char*) d2_Windows + d2_CurrentWindowId * 0x3c4;
	if (!*(int*) (window + 0x280)) {
		ReportClientMessage("d2_ClearPaintbox:Invalidate window!");
		return;
	}
	paintbox = *(int*) (window + 0x28);
	if (!paintbox) {
		ReportClientMessage("d2_ClearPaintbox:Window has no paintbox!");
		return;
	}
	d2_ClearSurfaceClippedRect(x, y, width, height, (char*) paintbox);
}

#else
/* ADDRESS: GOLDTL 0x00472e50 */
/* ADDRESS: GOLDDETL 0x00466010 */
void d2_ClearPaintbox(void)
{
	char* m;

	m = ((char*) d2_Windows) + d2_CurrentWindowId * 0x3cc;
	if (((D2_WIN_VIEW_TL*) m)->active == 0) {
		ReportClientMessage("d2_ClearPaintbox:Invalidate window!");
		return;
	}
	if (((D2_WIN_VIEW_TL*) m)->surf.s32 == 0) {
		ReportClientMessage("d2_ClearPaintbox:Window has no paintbox!");
		return;
	}
	d2_ClearSurface(((D2_WIN_VIEW_TL*) m)->surf.s32);
}

/* ADDRESS: GOLDTL 0x00472ea0 */
/* ADDRESS: GOLDDETL 0x00466060 */
void d2_ClearPaintboxRect(int x, int y, int width, int height)
{
	Win* w;

	w = &((Win*) d2_Windows)[d2_CurrentWindowId];
	if (!w->used) {
		ReportClientMessage(s_67d844);
		return;
	}
	if (!w->surface) {
		ReportClientMessage(s_67d818);
		return;
	}
	d2_ClearSurfaceRect(x, y, width, height, w->surface);
}

/* ADDRESS: GOLDTL 0x00472f10 */
void d2_DrawShape(int x, int y, int id)
{
	D2_PAINTBOX_WIN* w;
	int src;

	w = &((D2_PAINTBOX_WIN*) d2_Windows)[d2_CurrentWindowId];
	if (w->i[0x290 / 4] == 0) {
		ReportClientMessage(s_67d890);
		return;
	}
	if (w->i[0x38 / 4] == 0) {
		ReportClientMessage(s_67d868);
		return;
	}
	src = d2_GetResourceData(id);
	if (src != 0) {
		d2_LockSurface(w->i[0x38 / 4]);
		d2_DrawSpriteFromSet(x, y, w->i[0x38 / 4], src, d2_ResourceOffset);
		d2_UnlockSurface(w->i[0x38 / 4]);
	}
}

#endif

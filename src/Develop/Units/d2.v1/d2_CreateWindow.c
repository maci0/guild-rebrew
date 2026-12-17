#include <string.h>

/* Window record: 0x3cc bytes, 96 slots after the 0x1015f40 base. */
#include "Develop/Units/d2.v1/control_kinds.h"
typedef struct WinRec {
	char pad0[4];
	int left;           /* 0x004 */
	int top;            /* 0x008 */
	int width;          /* 0x00c */
	int height;         /* 0x010 */
	unsigned int flags; /* 0x014 */
	int x18;            /* 0x018 */
	int x1c;            /* 0x01c */
	int x20;            /* 0x020 */
	int x24;            /* 0x024 */
	int childStorage;   /* 0x028 */
	char pad2c[4];
	int backgroundSurface;        /* 0x030 */
	int overlaySurface;           /* 0x034 */
	int effectSurface;            /* 0x038 */
	int textStorage;              /* 0x03c */
	char pad40[0x214];            /* 0x040..0x253 */
	int scroll_content_extent;    /* 0x254 */
	int scroll_position;          /* 0x258 */
	int previous_scroll_position; /* 0x25c */
	char pad260[0x10];            /* 0x260..0x26f */
	unsigned char x270;           /* 0x270 */
	char pad271[3];
	int scroll_seitenhoehe; /* 0x274 */
	int x278;               /* 0x278 */
	int x27c;               /* 0x27c */
	int x280;               /* 0x280 */
	int x284;               /* 0x284 */
	int borderResourceId;   /* 0x288 */
	int defaultFontId;      /* 0x28c */
	int used;               /* 0x290 */
	char pad294[0x104];     /* 0x294..0x397 */
	int refcountResourceId; /* 0x398 */
	char pad39c[4];
	int sceneResourceId;    /* 0x3a0 */
	float alpha;            /* 0x3a4 */
	int x3a8;               /* 0x3a8 */
	int x3ac;               /* 0x3ac */
	int x3b0;               /* 0x3b0 */
	int x3b4;               /* 0x3b4 */
	int scrollUpButtonId;   /* 0x3b8 */
	int scrollDownButtonId; /* 0x3bc */
	int labelControlId;     /* 0x3c0 */
	int x3c4;               /* 0x3c4 */
	int x3c8;               /* 0x3c8 */
} WinRec;
/* SIZE 0x3cc */

/* Draw entity: 0x2f4 bytes in the g_1015ea0 table. */
typedef struct Ent {
	char pad0[8];
	int x8;      /* 0x008 */
	WinRec* rec; /* 0x00c */
	int x10;     /* 0x010 */
	int x14;     /* 0x014 */
	int x18;     /* 0x018 */
	int x1c;     /* 0x01c */
	int x20;     /* 0x020 */
	int x24;     /* 0x024 */
	int x28;     /* 0x028 */
	int x2c;     /* 0x02c */
	int x30;     /* 0x030 */
	int x34;     /* 0x034 */
	char pad38[8];
	int x40; /* 0x040 */
	char pad44[0x44];
	int x88; /* 0x088 */
	char pad8c[0x268];
} Ent;
/* SIZE 0x2f4 */

#include "Develop/Units/d2.v1/d2_gui.h"
extern char* d2_CurrentWindow;
extern int d2_OpenWindowCount;
extern int d2_WinIconsResourceId;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_WinBorderResourceId;
extern char d2_Windows[];

int d2_CreateSurface(int* p, int kind);
void d2_ClearSurface(int h);
int m_alloc(int size, char* tag);
void d2_AddElementToWindow(int x, int y, int id, int layer);

/* ADDRESS: GOLDTL 0x0046e940 */
/* ADDRESS: GOLDDETL 0x00461f70 */
int d2_CreateWindow(unsigned int x, unsigned int y, unsigned int width, int height, unsigned int flags)
{
	WinRec* rec;
	unsigned int* p;
	int i;
	int ei;
	int h;
	int v9[23];
	volatile int saved;
	int* q;

	d2_OpenWindowCount++;
	if (d2_OpenWindowCount > 0x60) {
		d2_OpenWindowCount = 1;
	}
	for (i = 0, p = (unsigned int*) d2_WindowActiveView; (int) p < (int) &((WinRec*) d2_WindowActiveView)[96];
		 p += 0xf3, i++) {
		if (*p == 0) {
			goto found;
		}
	}
	return -1;
found:
	saved = i;
	if (i == -1) {
		return 0;
	}
	rec = (WinRec*) &d2_Windows[i * sizeof(WinRec)];
	rec->top = y;
	rec->height = height;
	rec->left = x;
	rec->width = width;
	rec->flags = flags;
	rec->x18 = 4;
	rec->x1c = 4;
	rec->x20 = 4;
	rec->x24 = 4;
	rec->sceneResourceId = 0;
	rec->x270 = 4;
	rec->scroll_seitenhoehe = 0;
	if (flags & 4) {
		h = d2_WinBorderResourceId;
		rec->borderResourceId = h;
	}
	if (flags & 0x200) {
		rec->scroll_content_extent = height;
		rec->scroll_position = -height;
		rec->previous_scroll_position = -height;
	}
	if (flags & 1) {
		rec->alpha = 0.65f;
	}
	if (flags & 0x1000) {
		q = v9;
		memset(q, 0, sizeof(v9));
		q[2] = height;
		q[1] = width;
		h = d2_CreateSurface(q, 0xb);
		rec->backgroundSurface = h;
		if (h == 0) {
			return 0;
		}
	}
	if ((rec->flags & 1) && (rec->flags & 0x1000)) {
		q = v9;
		memset(q, 0, sizeof(v9));
		q[1] = rec->width;
		q[2] = rec->height;
		h = d2_CreateSurface(q, 0xb);
		rec->overlaySurface = h;
		if (h == 0) {
			return 0;
		}
	}
	if (rec->flags & 0x10000) {
		q = v9;
		memset(q, 0, sizeof(v9));
		q[1] = rec->width;
		q[2] = rec->height;
		q[10] = 0x15;
		h = d2_CreateSurface(q, 10);
		rec->effectSurface = h;
		d2_ClearSurface(h);
		if (rec->effectSurface == 0) {
			return 0;
		}
	}
	ei = d2_AllocateElement();
	((D2_CONTROL_TL*) d2_Controls)[ei].kind = d2_CONTROL_WINDOW;
	((D2_CONTROL_TL*) d2_Controls)[ei].x = rec->left;
	((D2_CONTROL_TL*) d2_Controls)[ei].y = rec->top;
	((D2_CONTROL_TL*) d2_Controls)[ei].width = rec->width;
	((D2_CONTROL_TL*) d2_Controls)[ei].height = rec->height;
	((D2_CONTROL_TL*) d2_Controls)[ei].value_008 = saved + 0x400;
	((D2_CONTROL_TL*) d2_Controls)[ei].value_088 = saved;
	((D2_CONTROL_TL*) d2_Controls)[ei].clip_top = rec->top;
	((D2_CONTROL_TL*) d2_Controls)[ei].clip_right = rec->width + rec->left;
	((D2_CONTROL_TL*) d2_Controls)[ei].clip_left = rec->left;
	((D2_CONTROL_TL*) d2_Controls)[ei].clip_bottom = rec->height + rec->top;
	((D2_CONTROL_TL*) d2_Controls)[ei].mode = 2;
	((D2_CONTROL_TL*) d2_Controls)[ei].data = rec;
	((D2_CONTROL_TL*) d2_Controls)[ei].parent = 0;
	rec->x278 = 2;
	rec->x27c = ei;
	rec->x280 = 1;
	rec->refcountResourceId = -1;
	rec->defaultFontId = d2_DefaultFont;
	rec->x284 = -1;
	rec->used = 1;
	rec->scrollDownButtonId = -1;
	rec->scrollUpButtonId = -1;
	rec->labelControlId = -1;
	h = m_alloc(0x600, "d2:win_obj");
	rec->childStorage = h;
	rec->x3a8 = 0;
	rec->x3ac = 0;
	rec->x3b0 = 0;
	rec->x3b4 = 0;
	ei = saved;
	if (flags & 8) {
		d2_AddElementToWindow(3, 3, d2_WinIconsResourceId, ei);
	}
	if (flags & 0x20) {
		d2_AddElementToWindow((short) (rec->width - 0xc), 3, d2_WinIconsResourceId + 1, ei);
		d2_AddElementToWindow((short) (rec->width - 0xc), (short) (rec->height - 10), d2_WinIconsResourceId + 2, ei);
	}
	if (flags & 0x10) {
		rec->textStorage = m_alloc(0x17d0, "d2_t:w->txt");
	}
	d2_CurrentWindowId = ei;
	d2_CurrentWindow = (char*) rec;
	return ei;
}

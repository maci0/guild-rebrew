#ifdef REBREW_GOLD
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
int d2_CreateSurface(int*, int);
void d2_ClearSurface(int);
int d2_AddElementToWindow(short, short, int, int);
#define I32(p) (*(int*) (p))
#define U16(p) (*(unsigned short*) (p))
#define U8(p) (*(unsigned char*) (p))

extern int d2_OpenWindowCount;
extern char d2_CurrentWindow[];
extern char d2_WinBorderResourceId[];
extern char d2_WinIconsResourceId[];
/* ADDRESS: GOLD 0x00472380 */
/* ADDRESS: GOLDDE 0x00472390 */
int d2_CreateWindow(short x, short y, short width, int height, unsigned int flags)
{
	int index;
	char* window;
	int element;
	int descriptor[16];

	d2_OpenWindowCount++;
	if (d2_OpenWindowCount > 0x60) {
		d2_OpenWindowCount = 1;
	}
	for (element = 0; element < 0x60; element++) {
		if (d2_Windows[element].active == 0) {
			index = element;
			goto found;
		}
	}
	element = -1;
found:
	if (element == -1) {
		return element;
	}
	window = (char*) d2_Windows + index * sizeof(d2_Windows[0]);
	U16(window + 4) = x;
	U16(window + 6) = y;
	U16(window + 8) = width;
	U16(window + 0xa) = height;
	I32(window + 0xc) = flags;
	U16(window + 0x10) = 4;
	U16(window + 0x12) = 4;
	U16(window + 0x14) = 4;
	U16(window + 0x16) = 4;
	((GOLD_GUI_WINDOW*) window)->background_texture = 0;
	U8(window + 0x260) = 4;
	I32(window + 0x264) = 0;
	if (flags & 4) {
		I32(window + 0x278) = I32(d2_WinBorderResourceId);
	}
	if (flags & 0x200) {
		element = (short) height;
		I32(window + 0x248) = -element;
		I32(window + 0x244) = element;
		I32(window + 0x24c) = -element;
	}
	if (flags & 1) {
		I32(window + 0x394) = 0x3f266666;
	}
	if (flags & 0x1000) {
		memset(descriptor, 0, sizeof(descriptor));
		descriptor[1] = width;
		descriptor[2] = (short) height;
		I32(window + 0x20) = d2_CreateSurface(descriptor, 0xb);
		if (I32(window + 0x20) == 0) {
			return 0;
		}
	}
	if ((I32(window + 0xc) & 1) && (I32(window + 0xc) & 0x1000)) {
		memset(descriptor, 0, sizeof(descriptor));
		descriptor[1] = *(short*) (window + 8);
		descriptor[2] = *(short*) (window + 0xa);
		I32(window + 0x24) = d2_CreateSurface(descriptor, 0xb);
		if (I32(window + 0x24) == 0) {
			return 0;
		}
	}
	if (I32(window + 0xc) & 0x10000) {
		memset(descriptor, 0, sizeof(descriptor));
		descriptor[1] = *(short*) (window + 8);
		descriptor[2] = *(short*) (window + 0xa);
		I32(window + 0x28) = d2_CreateSurface(descriptor, 0xb);
		d2_ClearSurface(I32(window + 0x28));
		if (I32(window + 0x28) == 0) {
			return 0;
		}
	}
	element = d2_AllocGuiElement();
	d2_Controls[element].kind = 0x40;
	d2_Controls[element].x = *(short*) (window + 4);
	d2_Controls[element].y = *(short*) (window + 6);
	d2_Controls[element].w = *(short*) (window + 8);
	d2_Controls[element].f16 = *(short*) (window + 0xa);
	d2_Controls[element].f08 = index + 0x400;
	d2_Controls[element].bild_offset = index;
	d2_Controls[element].f22 = *(short*) (window + 6);
	d2_Controls[element].f20 = *(short*) (window + 8) + *(short*) (window + 4);
	d2_Controls[element].f1e = *(short*) (window + 4);
	d2_Controls[element].f24 = *(short*) (window + 0xa) + *(short*) (window + 6);
	d2_Controls[element].f1c = 2;
	d2_Controls[element].data = window;
	d2_Controls[element].parent = 0;
	I32(window + 0x26c) = element;
	I32(window + 0x270) = 1;
	U16(window + 0x268) = 2;
	I32(window + 0x388) = -1;
	{
		U16(window + 0x27c) = d2_DefaultFontId;
		I32(window + 0x3b8) = -1;
	}
	I32(window + 0x3bc) = -1;
	I32(window + 0x3c0) = -1;
	I32(window + 0x274) = -1;
	I32(window + 0x280) = 1;
	I32(window + 0x3ac) = -1;
	I32(window + 0x3a8) = -1;
	I32(window + 0x3b0) = -1;
	I32(window + 0x18) = (int) m_alloc(0x600, "d2:win_obj");
	I32(window + 0x398) = 0;
	I32(window + 0x39c) = 0;
	I32(window + 0x3a0) = 0;
	I32(window + 0x3a4) = 0;
	if (flags & 8) {
		d2_AddElementToWindow(3, 3, I32(d2_WinIconsResourceId), index);
	}
	if (flags & 0x20) {
		d2_AddElementToWindow(*(short*) (window + 8) - 0xc, 3, I32(d2_WinIconsResourceId) + 1, index);
		d2_AddElementToWindow(
			*(short*) (window + 8) - 0xc,
			*(short*) (window + 0xa) - 10,
			I32(d2_WinIconsResourceId) + 2,
			index
		);
	}
	if (flags & 0x10) {
		((GOLD_GUI_WINDOW*) window)->text_buffer = m_alloc(0x17d0, "d2_t:w->txt");
	}
	I32(d2_CurrentWindow) = (int) window;
	d2_CurrentWindowId = index;
	return index;
}
#else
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
	int i;
	int ei;
	int h;
	int v9[24];
	int* q;

	d2_OpenWindowCount++;
	if (d2_OpenWindowCount > 0x60) {
		d2_OpenWindowCount = 1;
	}
	for (i = 0; i < 0x60; i++) {
		if (((WinRec*) d2_Windows)[i].used == 0) {
			v9[0] = i;
			goto found;
		}
	}
	i = -1;
found:
	if (i == -1) {
		return -1;
	}
	rec = &((WinRec*) d2_Windows)[i];
	rec->left = x;
	rec->top = y;
	rec->width = width;
	rec->height = height;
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
		q = &v9[1];
		memset(q, 0, 0x5c);
		q[2] = height;
		q[1] = width;
		h = d2_CreateSurface(q, 0xb);
		rec->backgroundSurface = h;
		if (h == 0) {
			return 0;
		}
	}
	if ((rec->flags & 1) && (rec->flags & 0x1000)) {
		q = &v9[1];
		memset(q, 0, 0x5c);
		q[1] = rec->width;
		q[2] = rec->height;
		h = d2_CreateSurface(q, 0xb);
		rec->overlaySurface = h;
		if (h == 0) {
			return 0;
		}
	}
	if (rec->flags & 0x10000) {
		q = &v9[1];
		memset(q, 0, 0x5c);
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
	((D2_CONTROL_TL*) d2_Controls)[ei].value_008 = v9[0] + 0x400;
	((D2_CONTROL_TL*) d2_Controls)[ei].value_088 = v9[0];
	((D2_CONTROL_TL*) d2_Controls)[ei].clip_top = rec->top;
	((D2_CONTROL_TL*) d2_Controls)[ei].clip_right = rec->width + rec->left;
	((D2_CONTROL_TL*) d2_Controls)[ei].clip_left = rec->left;
	((D2_CONTROL_TL*) d2_Controls)[ei].clip_bottom = rec->height + rec->top;
	((D2_CONTROL_TL*) d2_Controls)[ei].mode = 2;
	((D2_CONTROL_TL*) d2_Controls)[ei].data = &((WinRec*) d2_Windows)[i];
	((D2_CONTROL_TL*) d2_Controls)[ei].parent = 0;
	rec->x278 = 2;
	rec->x27c = ei;
	rec->x280 = 1;
	rec->refcountResourceId = -1;
	rec->defaultFontId = d2_DefaultFontId;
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
	ei = v9[0];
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
	d2_CurrentWindow = (char*) &((WinRec*) d2_Windows)[i];
	return ei;
}
#endif

#include "Develop/Units/m_alloc/m_alloc.h"
#if defined(REBREW_GOLD)
#include <string.h>
#else
void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)
#endif

typedef struct {
	int x0;
	int w;
	int h;
#if defined(REBREW_GOLD)
	char pc[0x34];
#else
	char pc[0x50];
#endif
} D2_SURFACE_DESC;

typedef struct {
	int x0;
	int w;
	int h;
} D2_SURF_VIEW;

#if defined(REBREW_GOLD)
typedef struct {
	char pad0[4];
	short x;
	short y;
	short w;
	short h;
	char padc[0x18 - 0xc];
	int* children;
	short count;
	char pad1e[2];
	void* buf30;
	void* buf34;
	D2_SURF_VIEW* surf;
	char pad2c[0x26c - 0x2c];
	int ent;
	char pad270[0x280 - 0x270];
	int used;
	char pad284[0x3c4 - 0x284];
} D2_WIN_VIEW;

#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
typedef D2_CONTROL_GOLD ResizeControl;
int gfx_CreateSurface(int* descriptor, int flags);
void d2_BlitSurfaceToSurface(
	int src_x,
	int src_y,
	int width,
	int height,
	D2_SURF_VIEW* src,
	int dst_x,
	int dst_y,
	D2_SURF_VIEW* dst
);
void d2_DestroySurface(int surface);
void d2_AddDirtyRect(int x, int y, int w, int h);

/* The Gold dirty-rectangle entry takes four arguments. */
#define RESIZE_DIRTY d2_AddDirtyRect
#define RESIZE_BLIT d2_BlitSurfaceToSurface
#define RESIZE_CREATE(d) ((D2_SURF_VIEW*) gfx_CreateSurface((int*) (d), 0xb))
#define RESIZE_RELEASE(surface) d2_DestroySurface((int) (surface))
#define RESIZE_WINDOWS ((D2_WIN_VIEW*) d2_Windows)
#define RESIZE_CONTROLS ((ResizeControl*) d2_Controls)
#define RESIZE_SIZE(v) ((short) (v))
#define RESIZE_SCREEN_HEIGHT d2_ScreenHeight
#define RESIZE_SCREEN_WIDTH d2_ViewportWidth
#else
/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x14];
	int y;
	int w;
	int h;
	char pad20[0x2c - 0x20];
	int right;
	char pad30[4];
	int bottom;
	char pad38[0x2f4 - 0x38];
} D2_WINDOW_ENT;

typedef struct {
	char pad0[0x50];
	short ox;
	short oy;
	char pad54[0x1a0 - 0x54];
	short gx;
	char pad1a2[0x39a - 0x1a2];
	short gy;
} D2_GRID_VIEW;

typedef struct {
	char pad0[0x54];
} D2_FILE_DEF_VIEW;

/* SIZE 0x3cc */
typedef struct {
	int pad0;
	int x;
	int y;
	int w;
	int h;
	unsigned char flags;
	char pad15[0x28 - 0x15];
	int* children;
	int count;
	void* buf30;
	void* buf34;
	D2_SURF_VIEW* surf;
	char pad3c[0x27c - 0x3c];
	int ent;
	char pad280[0x288 - 0x280];
	int def;
	char pad28c[0x290 - 0x28c];
	int used;
	char pad294[0x3cc - 0x294];
} D2_WIN_VIEW;

#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

D2_SURF_VIEW* d2_CreateSurface(D2_SURFACE_DESC* d, int kind);
void d2_BlitSurfaceToSurface(
	int src_x,
	int src_y,
	int width,
	int height,
	D2_SURF_VIEW* src,
	int dst_x,
	int dst_y,
	D2_SURF_VIEW* dst
);
void d2_ReleaseSurface(D2_SURF_VIEW* s);
#include "Develop/Units/d2.v1/d2_gui.h"
typedef D2_CONTROL_TL ResizeControl;

#define RESIZE_BLIT d2_BlitSurfaceToSurface
#define RESIZE_CREATE(d) d2_CreateSurface((d), 0xb)
#define RESIZE_RELEASE d2_ReleaseSurface
#define RESIZE_WINDOWS ((D2_WIN_VIEW*) d2_Windows)
#define RESIZE_CONTROLS ((ResizeControl*) d2_Controls)
#define RESIZE_SIZE(v) (v)
#define RESIZE_SCREEN_HEIGHT d2_ScreenHeight
#define RESIZE_SCREEN_WIDTH d2_ViewportWidth
#endif

/* ADDRESS: GOLDTL 0x0046eda0 */
/* ADDRESS: GOLDDETL 0x004623d0 */
void d2_ResizeWindow(int w, int h, int win)
{
	D2_SURFACE_DESC d;
	D2_WIN_VIEW* p;
	ResizeControl* e;
	D2_SURF_VIEW* s;
	int dw;
	int dh;
	int i;
#if !defined(REBREW_GOLD)
	D2_GRID_VIEW* g;
	int ox;
	int oy;
	int gx;
	int gy;
#endif

	p = &RESIZE_WINDOWS[win];
	if (p->used == 0) {
		return;
	}
	dw = RESIZE_SIZE(w) - p->w;
	dh = RESIZE_SIZE(h) - p->h;
	for (i = 0; i < p->count; i++) {
		e = &RESIZE_CONTROLS[p->children[i]];
		if (p->y + p->h + dh < e->y + e->height) {
			dh = e->y - p->y - p->h + e->height + 8;
		}
	}
	if (p->buf30 != 0) {
		m_FreeTracked(p->buf30);
		p->buf30 = 0;
	}
	if (p->buf34 != 0) {
		m_FreeTracked(p->buf34);
		p->buf34 = 0;
	}
	if (p->surf != 0) {
		memset(&d, 0, sizeof(d));
		d.w = RESIZE_SIZE(w);
		d.h = RESIZE_SIZE(h);
		s = RESIZE_CREATE(&d);
		RESIZE_BLIT(0, 0, p->surf->w, p->surf->h, p->surf, 0, 0, s);
		RESIZE_RELEASE(p->surf);
		p->surf = s;
	}
#if defined(REBREW_GOLD)
	RESIZE_DIRTY(p->x, p->y, p->w, p->h);
#endif
	p->w += dw;
	p->h += dh;
#if !defined(REBREW_GOLD)
	if (p->flags & 4) {
		g = (D2_GRID_VIEW*) &((D2_FILE_DEF_VIEW*) d2_FileObjTable)[p->def];
		ox = g->ox;
		oy = g->oy;
		gx = g->gx;
		gy = g->gy;
		p->w = (p->w - ox * 2) / gx * gx + ox * 2;
		p->h = (p->h - oy * 2) / gy * gy + oy * 2;
	}
#endif
	e = &RESIZE_CONTROLS[p->ent];
	e->clip_bottom = p->y + p->h;
	e->clip_right = p->w + p->x;
	if (p->y + p->h > RESIZE_SCREEN_HEIGHT) {
		p->h = RESIZE_SCREEN_HEIGHT - p->y;
	}
	if (p->x + p->w > RESIZE_SCREEN_WIDTH) {
		p->w = RESIZE_SCREEN_WIDTH - p->x;
	}
#if !defined(REBREW_GOLD)
	if (p->flags & 4) {
		g = (D2_GRID_VIEW*) &((D2_FILE_DEF_VIEW*) d2_FileObjTable)[p->def];
		ox = g->ox;
		oy = g->oy;
		gx = g->gx;
		gy = g->gy;
		p->w = (p->w - ox * 2) / gx * gx + ox * 2;
		p->h = (p->h - oy * 2) / gy * gy + oy * 2;
	}
#endif
	for (i = 0; i < p->count; i++) {
		e = &RESIZE_CONTROLS[p->children[i]];
		e->clip_bottom = p->y + p->h;
		e->clip_right = p->w + p->x;
	}
	e = &RESIZE_CONTROLS[p->ent];
	e->width = p->w;
	e->height = p->h;
}

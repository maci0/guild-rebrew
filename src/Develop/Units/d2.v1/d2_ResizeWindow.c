#include "Develop/Units/m_alloc/m_alloc.h"
#if defined(REBREW_GOLD)
#include <string.h>
#else
void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)
#endif

typedef struct
{
	int x0;
	int w;
	int h;
#if defined(REBREW_GOLD)
	char pc[0x34];
#else
	char pc[0x50];
#endif
} fcn_0046eda0_Desc;

typedef struct
{
	int x0;
	int w;
	int h;
} fcn_0046eda0_Surf;

#if defined(REBREW_GOLD)
typedef struct
{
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
	fcn_0046eda0_Surf* surf;
	char pad2c[0x26c - 0x2c];
	int ent;
	char pad270[0x280 - 0x270];
	int used;
	char pad284[0x3c4 - 0x284];
} fcn_0046eda0_Win;

#include "Develop/Units/d2.v1/d2_gui.h"
typedef D2_CONTROL_GOLD ResizeControl;
int __cdecl gfx_CreateSurface(int* descriptor, int flags);
void __cdecl d2_DestroySurface(int surface);

/* The Gold dirty-rectangle entry takes four arguments. */
#define RESIZE_DIRTY ((void (__cdecl *)(int, int, int, int)) 0x468ea0)
#define RESIZE_BLIT ((void (__cdecl *)(int, int, int, int, fcn_0046eda0_Surf*, int, int, fcn_0046eda0_Surf*)) 0x479470)
#define RESIZE_CREATE(d) ((fcn_0046eda0_Surf*) gfx_CreateSurface((int*) (d), 0xb))
#define RESIZE_RELEASE(surface) d2_DestroySurface((int) (surface))
#define RESIZE_WINDOWS ((fcn_0046eda0_Win*) 0xf8f120)
#define RESIZE_CONTROLS ((ResizeControl*) d2_Controls)
#define RESIZE_SIZE(v) ((short) (v))
#define RESIZE_SCREEN_HEIGHT d2_ScreenHeight
#define RESIZE_SCREEN_WIDTH d2_ViewportWidth
#else
// SIZE 0x2f4
typedef struct
{
	char pad0[0x14];
	int y;
	int w;
	int h;
	char pad20[0x2c - 0x20];
	int right;
	char pad30[4];
	int bottom;
	char pad38[0x2f4 - 0x38];
} fcn_0046eda0_Ent;

typedef struct
{
	char pad0[0x50];
	short ox;
	short oy;
	char pad54[0x1a0 - 0x54];
	short gx;
	char pad1a2[0x39a - 0x1a2];
	short gy;
} fcn_0046eda0_Grid;

typedef struct
{
	char pad0[0x54];
} fcn_0046eda0_Def;

// SIZE 0x3cc
typedef struct
{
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
	fcn_0046eda0_Surf* surf;
	char pad3c[0x27c - 0x3c];
	int ent;
	char pad280[0x288 - 0x280];
	int def;
	char pad28c[0x290 - 0x28c];
	int used;
	char pad294[0x3cc - 0x294];
} fcn_0046eda0_Win;

#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
extern char* d2_Controls;
extern char* d2_FileObjTable;
extern int d2_ScreenHeight;
extern int d2_ViewportWidth;

fcn_0046eda0_Surf* __cdecl d2_CreateSurface(fcn_0046eda0_Desc* d, int kind);
void __cdecl d2_BlitSurfaceToSurface(int a1, int a2, int w, int h, fcn_0046eda0_Surf* src, int a6, int a7, fcn_0046eda0_Surf* dst);
void __cdecl d2_ReleaseSurface(fcn_0046eda0_Surf* s);
#include "Develop/Units/d2.v1/d2_gui.h"
typedef D2_CONTROL_TL ResizeControl;

#define RESIZE_BLIT d2_BlitSurfaceToSurface
#define RESIZE_CREATE(d) d2_CreateSurface((d), 0xb)
#define RESIZE_RELEASE d2_ReleaseSurface
#define RESIZE_WINDOWS ((fcn_0046eda0_Win*) d2_Windows)
#define RESIZE_CONTROLS ((ResizeControl*) d2_Controls)
#define RESIZE_SIZE(v) (v)
#define RESIZE_SCREEN_HEIGHT d2_ScreenHeight
#define RESIZE_SCREEN_WIDTH d2_ViewportWidth
#endif


/* ADDRESS: GOLDTL 0x0046eda0 */
/* ADDRESS: GOLDDE 0x004623d0 */
void __cdecl d2_ResizeWindow(int w, int h, int win)
{
	fcn_0046eda0_Desc d;
	fcn_0046eda0_Win* p;
	ResizeControl* e;
	fcn_0046eda0_Surf* s;
	int dw;
	int dh;
	int i;
#if !defined(REBREW_GOLD)
	fcn_0046eda0_Grid* g;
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
#if defined(REBREW_GOLD)
		d.w = RESIZE_SIZE(h);
		d.h = RESIZE_SIZE(w);
#else
		d.w = w;
		d.h = h;
#endif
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
		g = (fcn_0046eda0_Grid*)&((fcn_0046eda0_Def*)d2_FileObjTable)[p->def];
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
		g = (fcn_0046eda0_Grid*)&((fcn_0046eda0_Def*)d2_FileObjTable)[p->def];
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

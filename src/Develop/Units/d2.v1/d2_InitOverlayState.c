#include <string.h>

typedef struct TexDesc {
	int pad0;
	int w;
	int h;
#if defined(REBREW_GOLD)
	int rest[0xd];
#else
	int rest[0x14];
#endif
} TexDesc;

typedef struct TexSlot {
	int a;
	int b;
	void* tex;
} TexSlot;
// SIZE 0xc

typedef struct Tag {
	int id;
	int val;
	int pad;
} Tag;
// SIZE 0xc

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#if defined(REBREW_GOLD)
int __cdecl gfx_CreateSurface(int* descriptor, int flags);

#define OVERLAY_BANK (*(void**) 0x6ed9cc)
#define OVERLAY_CURSOR_STATE d2_CursorStateId
#define OVERLAY_CURSOR_SURFACE (*(void**) 0xf8aadc)
#define OVERLAY_SLOTS ((TexSlot*) 0xf8aaa0)
#define OVERLAY_LARGE_SLOT (*(TexSlot*) 0xf8aa90)
#define OVERLAY_CREATE(desc, fmt) ((void*) gfx_CreateSurface((int*) (desc), (fmt)))
#else
extern char* d2_CursorShapeBank;
extern short d2_CursorStateId;
extern void* d2_OverlayCursorSurface;
extern TexSlot d2_OverlayTexSlots[3];
extern TexSlot d2_OverlayLargeTexSlot;
void* __cdecl d2_CreateSurface(TexDesc* d, int fmt);

#define OVERLAY_BANK (*(void**) &d2_CursorShapeBank)
#define OVERLAY_CURSOR_STATE d2_CursorStateId
#define OVERLAY_CURSOR_SURFACE d2_OverlayCursorSurface
#define OVERLAY_SLOTS d2_OverlayTexSlots
#define OVERLAY_LARGE_SLOT d2_OverlayLargeTexSlot
#define OVERLAY_CREATE d2_CreateSurface
#endif

/* ADDRESS: GOLDTL 0x00473df0 */
/* ADDRESS: GOLDDE 0x00466af0 */
void __cdecl d2_InitOverlayState(void)
{
	TexDesc d;
	int i;

	OVERLAY_BANK = 0;
	OVERLAY_CURSOR_STATE = 0;
#if defined(REBREW_GOLD)
	*(int*) 0x5febac = (*(int*) 0x5fe758 == *(int*) 0x5fe754) ? -7 : 0;
#endif
	memset(&d, 0, sizeof(d));
	d.w = 0x40;
	d.h = 0x40;
	OVERLAY_CURSOR_SURFACE = OVERLAY_CREATE(&d, 1);
	for (i = 0; i < 3; i++) {
		memset(&d, 0, sizeof(d));
		OVERLAY_SLOTS[i].a = -1;
		OVERLAY_SLOTS[i].b = -1;
		d.w = 0x80;
		d.h = 0x80;
		OVERLAY_SLOTS[i].tex = OVERLAY_CREATE(&d, 3);
	}
	memset(&d, 0, sizeof(d));
	OVERLAY_LARGE_SLOT.a = -1;
	OVERLAY_LARGE_SLOT.b = -1;
	d.w = 0x100;
	d.h = 0x100;
	OVERLAY_LARGE_SLOT.tex = OVERLAY_CREATE(&d, 3);
	for (i = 0; i < 6; i++) {
		((Tag*)d2_DisplayCounters)[i].id = -1;
		((Tag*)d2_DisplayCounters)[i].val = 0;
	}
}

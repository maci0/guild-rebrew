/* clang-format off */
#include <string.h>
#include "Develop/Units/d2.v1/d2_capacity.h"
/* clang-format on */
#pragma intrinsic(memset)
extern void* d2_DirtyRects;

struct D2_DIRTY_OWNER {
	char pad0[0x190];
	int f190;
	int pad194;
	int f198;
	char pad19c[8];
	int surface;            /* 0x1a4 */
	int background_surface; /* 0x1a8 */
};

struct D2_DIRTY_SLOT {
	int f0;
	int f4;
	struct D2_DIRTY_OWNER* owner;
	int fc;
	int f10;
};

#if defined(REBREW_GOLDDETL)
#define DIRTY_SLOT_LIMIT 0x3c00
#else
#define DIRTY_SLOT_LIMIT 0x5000
#endif

#if defined(REBREW_GOLD)
void d2_BlitSurfaceToSurface(int x, int y, int w, int h, int src, int dx, int dy, int dst);

/* Inferred name: copies the background back over each queued rectangle of the owner and clears it. */
/* ADDRESS: GOLD 0x00468c60 */
/* ADDRESS: GOLDDE 0x00468c70 */
void d2_RestoreOwnerDirtyRects(struct D2_DIRTY_OWNER* e)
{
	int i;
	struct D2_DIRTY_SLOT* s;

	if (!e->f190) {
		return;
	}
	if (!e->f198) {
		return;
	}
	for (i = 0; i < 0x3c00; i += 0x14) {
		s = (struct D2_DIRTY_SLOT*) (*(unsigned char**) &d2_DirtyRects + i);
		if (s->owner == e) {
			d2_BlitSurfaceToSurface(s->f0, s->f4, s->fc, s->f10, e->background_surface, s->f0, s->f4, e->surface);
			memset(s, 0, 0x14);
		}
	}
}
#else
/* ADDRESS: GOLDTL 0x00465e60 */
/* ADDRESS: GOLDDETL 0x00459a90 */
void d2_ClearOwnerDirtyRects(struct D2_DIRTY_OWNER* e)
{
	int i;
	struct D2_DIRTY_SLOT* s;

	if (!e->f190) {
		return;
	}
	if (!e->f198) {
		return;
	}
	for (i = 0; i < DIRTY_SLOT_LIMIT; i += 0x14) {
		s = (struct D2_DIRTY_SLOT*) (*(unsigned char**) &d2_DirtyRects + i);
		if (s->owner == e) {
			memset(s, 0, 0x14);
		}
	}
}
#endif

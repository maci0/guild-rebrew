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

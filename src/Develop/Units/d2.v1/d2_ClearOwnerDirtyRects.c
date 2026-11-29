#include <string.h>
#include "Develop/Units/d2.v1/d2_capacity.h"
#pragma intrinsic(memset)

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

#if defined(REBREW_GOLDDE)
#define DIRTY_SLOT_LIMIT 0x3c00
#define DIRTY_SLOT_ARRAY 0x71b8a8
#else
#define DIRTY_SLOT_LIMIT 0x5000
#define DIRTY_SLOT_ARRAY 0x772588
#endif

/* ADDRESS: GOLDTL 0x00465e60 */
/* ADDRESS: GOLDDE 0x00459a90 */
void __cdecl d2_ClearOwnerDirtyRects(struct D2_DIRTY_OWNER* e)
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
		s = (struct D2_DIRTY_SLOT*) (*(unsigned char**) DIRTY_SLOT_ARRAY + i);
		if (s->owner == e) {
			memset(s, 0, 0x14);
		}
	}
}

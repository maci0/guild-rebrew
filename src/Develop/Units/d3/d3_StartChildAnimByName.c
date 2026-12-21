/* clang-format off */
#include <string.h>
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

extern char str_empty;

typedef struct D3_ANIM_LIST_ENTRY {
	char name[0x58];
} D3_ANIM_LIST_ENTRY;

typedef struct D3_ANIM_LIST {
	char pad0[0x74];
#if defined(REBREW_GOLD)
	D3_ANIM_LIST_ENTRY items[4];
	char pad1d4[0x208 - 0x1d4];
#else
	D3_ANIM_LIST_ENTRY items[6];
	char pad284[0x2a0 - 0x284];
#endif
	unsigned char count;
} D3_ANIM_LIST;

typedef struct D3_ANIM_OV {
	char pad0[0xb4];
	char name[0x40];
#if defined(REBREW_GOLD)
	char padf4[0x104 - 0xf4];
#else
	char padf4[0x40c - 0xf4];
#endif
	D3_ANIM_LIST* list;
} D3_ANIM_OV;

typedef struct D3_ANIM_OBJ {
	char pad0[0x1ec];
	D3_ANIM_OV* ov;
#if defined(REBREW_GOLD)
	char pad1f0[0x1f8 - 0x1f0];
#else
	char pad1f0[0x1fc - 0x1f0];
#endif
	struct D3_ANIM_OBJ* parent;
} D3_ANIM_OBJ;

void d3_UpdateObjectAnimPose(D3_ANIM_OBJ* o);

/* ADDRESS: GOLD 0x0043d6c0 */
/* ADDRESS: GOLDTL 0x0043a720 */
/* ADDRESS: GOLDDETL 0x004334e0 */
/* ADDRESS: GOLDDE 0x0043d6c0 */
char d3_StartChildAnimByName(D3_ANIM_OBJ* o, char* name)
{
	D3_ANIM_OBJ* p;
	D3_ANIM_LIST* l;
	int i;

	if (o != 0 && name != 0 && o->parent != 0 && o->ov != 0) {
		o->ov->name[0] = str_empty;
		p = o->parent;
		if (p->ov != 0) {
			l = p->ov->list;
			if (l != 0) {
				for (i = 0; i < l->count; i++) {
					if (strcmp(l->items[i].name, name) == 0) {
						break;
					}
				}
				if (i < l->count) {
					strcpy(o->ov->name, name);
					d3_BindAnimTrackNodes(p);
					d3_UpdateObjectAnimPose(p);
					return 1;
				}
			}
		}
	}
	return 0;
}

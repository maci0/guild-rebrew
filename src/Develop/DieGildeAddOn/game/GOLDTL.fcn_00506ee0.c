#include "Develop/DieGildeAddOn/game/game_data.h"
#include <stdarg.h>

typedef struct {
	char pad0[0x164];
	unsigned char b164;
	char pad165[0x21c - 0x165];
} ENTITY_KIND_SLOT_VIEW;
// SIZE 0x21c


/* ADDRESS: GOLDTL 0x00506ee0 */
int __cdecl gm_EntityKindMatchesAny(unsigned short id, int n, ...)
{
	ENTITY_KIND_SLOT_VIEW rec;
	va_list ap;
	int r;
	int i;

	r = 0;
	rec = ((ENTITY_KIND_SLOT_VIEW*)gm_EntitySlotTable)[id];
	if (n <= -1) {
		return r;
	}
	va_start(ap, n);
	for (i = 0; i < n; i++) {
		if (rec.b164 == va_arg(ap, int)) {
			r = 1;
			break;
		}
	}
	va_end(ap);
	return r;
}

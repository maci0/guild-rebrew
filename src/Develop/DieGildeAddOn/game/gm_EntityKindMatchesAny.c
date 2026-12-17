/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <stdarg.h>
/* clang-format on */

typedef struct {
	char pad0[0x164];
	unsigned char b164;
	char pad165[0x21c - 0x165];
} ENTITY_KIND_SLOT_VIEW;
/* SIZE 0x21c */

/* ADDRESS: GOLDTL 0x00506ee0 */
int gm_EntityKindMatchesAny(unsigned short entity_id, int kind_count, ...)
{
	ENTITY_KIND_SLOT_VIEW record;
	va_list kinds;
	int matches;
	int kind_index;

	matches = 0;
	record = ((ENTITY_KIND_SLOT_VIEW*) gm_EntitySlotTable)[entity_id];
	if (kind_count <= -1) {
		return matches;
	}
	va_start(kinds, kind_count);
	for (kind_index = 0; kind_index < kind_count; kind_index++) {
		if (record.b164 == va_arg(kinds, int)) {
			matches = 1;
			break;
		}
	}
	va_end(kinds);
	return matches;
}

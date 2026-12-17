/* SIZE 0x70 */
typedef struct Item {
	char pad[0x54];
	unsigned char flags;
	char pad2[0x1b];
} Item;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern char* d3_TextureBank;

void d3_ResetMemoryCountFlags(unsigned int flags)
{
	char* p;
	Item* it;
	unsigned int i;

	if ((flags & 4) == 0) {
		for (p = d3_ModelListHead; p != d3_ModelListSentinel; p = *(char**) (p + 0x1f8)) {
			p[0x2a1] &= 0xfe;
		}
	}
	i = 0;
	if ((flags & 0x10) == 0) {
		for (p = d3_AnimListHead; p != d3_AnimListSentinel; p = *(char**) (p + 0x160)) {
			p[0x16a] = 0;
		}
	}
	if ((flags & 0x100) == 0) {
		it = ((Item*) d3_TextureBank);
		for (; i < d3_TextureBankCount; i++) {
			it[i].flags &= 0xbf;
		}
	}
}

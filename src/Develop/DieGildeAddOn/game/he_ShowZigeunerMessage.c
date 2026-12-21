/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
int gm_ApplyRandomDisease(char* entity, unsigned int* selectionOut, float* valueOut);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);

/* ADDRESS: GOLDDETL 0x00561d90 */
/* ADDRESS: GOLDDE 0x00573760 */
void he_ShowZigeunerMessage(char* a, char* b)
{
	int v0;
	int v1;
	char tag[100];
	char buf1[0x400];
	char buf2[0x400];
	int id;

	if (gm_ApplyRandomDisease(b, &v0, &v1) != 0) {
		if (b == a) {
			id = 0x41dd;
			memcpy(tag, "_NACHRICHTEN_ZIGEUNER_02", 25);
		}
		else {
			id = 0x41dc;
			memcpy(tag, "_NACHRICHTEN_ZIGEUNER_01", 25);
		}
		io_FormatTextBuffer(buf1, 0x41de, v0 + 0x1632);
		io_FormatTextBuffer(buf2, id, buf1);
		he_PostEntityMessage(((ENTITY_SLOT*) b)->entity_id.s32, -1, buf2, 1, 0x5fb, tag);
	}
}

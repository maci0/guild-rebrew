/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

/* TL character helper, not a command handler. Clears the sitting flag
 * (bit 0x10 of the byte at +0x8c, the bit CharacterSitting returns) and
 * releases the seat object held at +0x74. The name is inferred; no string
 * names this function. */
/* ADDRESS: GOLDTL 0x00406560 */
/* ADDRESS: GOLDDETL 0x00405700 */
void ch_ClearSitting(unsigned char* ch)
{
	unsigned char* p;
	int* ent;
	char* q;

	if ((ch[0x8c] & 0x10) != 0) {
		p = *(unsigned char**) (ch + 0x74);
		if (p != 0) {
			ent = *(int**) (ch + 0x34);
			if (ent[0x73] == 0) {
				ch_EnsureCharacterMeshes((char*) ch);
				__assume(0);
			}
			q = *(char**) (p + 0x68);
			if (q != 0) {
				d3_RemoveObjectAnimation((char*) ent[0x7b] + 0xf4, q);
			}
			*(void**) (ch + 0x74) = 0;
		}
		ch[0x8c] &= 0xef;
	}
}

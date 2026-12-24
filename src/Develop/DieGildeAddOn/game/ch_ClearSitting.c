/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

/* Character helper, not a command handler. Clears the sitting flag
 * (bit 0x10 of the byte at +0x8c, the bit CharacterSitting returns) and
 * releases the seat object held at +0x74. The name is inferred; no string
 * names this function. */
/* ADDRESS: GOLDTL 0x00406560 */
/* ADDRESS: GOLDDETL 0x00405700 */
/* ADDRESS: GOLD 0x004059c0 */
/* ADDRESS: GOLDDE 0x004059c0 */
void ch_ClearSitting(unsigned char* ch)
{
	char* animation;

	if ((ch[0x8c] & 0x10) != 0) {
		if (*(char**) (ch + 0x74) != 0) {
			if (*(int*) (*(char**) (ch + 0x34) + 0x1cc) == 0) {
				ch_EnsureCharacterMeshes((char*) ch);
#ifndef REBREW_GOLD
				__assume(0);
#endif
			}
			animation = *(char**) (*(char**) (ch + 0x74) + 0x68);
			if (animation != 0) {
				d3_RemoveObjectAnimation(*(char**) (*(char**) (ch + 0x34) + 0x1ec) + 0xf4, animation);
			}
			*(void**) (ch + 0x74) = 0;
		}
		ch[0x8c] &= 0xef;
	}
}

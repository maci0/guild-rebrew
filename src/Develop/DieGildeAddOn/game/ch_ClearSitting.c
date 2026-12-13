#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

/* TL character helper, not a command handler. Clears the sitting flag
 * (bit 0x10 of the byte at +0x8c, the bit CharacterSitting returns) and
 * releases the seat object held at +0x74. The name is inferred; no string
 * names this function. */


/* ADDRESS: GOLDDE 0x00405700 */
void ch_ClearSitting(unsigned char* ch)
{
	int _t325;
	unsigned char _mk_71 = 0x10;
	unsigned char* p;
	int* ent;
	char* q;

	if ((ch[0x8c] & _mk_71) != 0) {
		p = *(unsigned char**) (ch + 0x74);
		if (p != 0) {
			ent = *(int**) (ch + 0x34);
			if (ent[0x73] == 0) {
				p = ((unsigned char*(__cdecl*) (char*) ) ch_EnsureCharacterMeshes)((char*) ch);
			}
			ent = *(int**) (ch + 0x34);
			q = *(char**) (p + 0x68);
			if (q != 0) {
				_t325 = (char*) ent[0x7b] + 0xf4;
				((int (*)(unsigned char, int)) d3_RemoveObjectAnimation)(_t325, q);
			}
			*(void**) (ch + 0x74) = 0;
		}
		ch[0x8c] &= 0xef;
	}
}

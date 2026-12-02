#include "Develop/DieGildeAddOn/game/ch_script.h"

#if defined(REBREW_GOLDDE)
#define CHARACTER_CONTEXT_PTR 0x624f50
#define CHARACTER_TABLE_VA 0x1474f20
#elif defined(REBREW_GOLD)
#define CHARACTER_CONTEXT_PTR 0x5fb5b0
#define CHARACTER_TABLE_VA 0x1468ae0
#else
#define CHARACTER_CONTEXT_PTR 0x67a370
#define CHARACTER_TABLE_VA 0x14d0020
#endif

// CharacterCount: count nodes with [n+0x88]==[0x67a370].

/* ADDRESS: GOLD 0x0040cd70 */
/* ADDRESS: GOLDTL 0x0040dca0 */
/* ADDRESS: GOLDDE 0x0040caa0 */
int __cdecl CharacterCount(void)
{
	int i;
	int n;
	int find;
	find = *(int*) CHARACTER_CONTEXT_PTR;
	n = 0;
	for (i = CHARACTER_TABLE_VA; i < CHARACTER_TABLE_VA + 0xc00; i += 4) {
		int p;
		p = *(int*) i;
		if (p != 0 && *(int*) (p + 0x88) == find) {
			n++;
		}
	}
	return n;
}

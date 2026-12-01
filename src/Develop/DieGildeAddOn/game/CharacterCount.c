#include "Develop/DieGildeAddOn/game/ch_script.h"

#ifdef REBREW_GOLD
#define VA_67A370 0x5fb5b0
#define VA_14D0020 0x1468ae0
#define VA_14D0C20 0x14696e0
#else
#define VA_67A370 0x67a370
#define VA_14D0020 0x14d0020
#define VA_14D0C20 0x14d0c20
#endif


// fcn_0040cd70 — count nodes with [n+0x88]==[VA_67A370].

/* ADDRESS: GOLD 0x0040cd70 */
/* ADDRESS: GOLDTL 0x0040dca0 */
/* ADDRESS: GOLDDE 0x0040caa0 */
int __cdecl CharacterCount(void)
{
	int i;
	int n;
	int find;
	find = *(int*) VA_67A370;
	n = 0;
	for (i = VA_14D0020; i < VA_14D0C20; i += 4) {
		int p;
		p = *(int*) i;
		if (p != 0 && *(int*) (p + 0x88) == find) {
			n++;
		}
	}
	return n;
}

#include "Develop/Units/m_alloc/m_alloc.h"



void __cdecl ch_ValidateCharacterTable(void)
{
	int a;
	int v;

	for (a = 0x14d0020; a < 0x14d0c20; a += 4) {
		v = *(int*) a;
		if (v != 0) {
			ch_ValidateActorPtrs(v);
		}
	}
}

#include "Develop/Units/m_alloc/m_alloc.h"
extern char * tp_ch_ActionQueue;



void __cdecl ch_ValidateQueueTable(void)
{
	int o;
	char* base;

	base = tp_ch_ActionQueue;
	for (o = 0; o < 0xc5440; o += 0x194) {
		if (*(unsigned char*) (base + o + 9) != 0) {
			ch_ValidateActorPtrs(*(int*) (base + o + 0x14));
			base = tp_ch_ActionQueue;
		}
	}
}

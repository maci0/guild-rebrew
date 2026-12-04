


// SIZE 0x15
typedef struct {
	char key;
	char rest[0x14];
} Entry;

extern Entry hp_SpecialProdEntries[];
#include "Develop/client_types.h"
extern Rec15_699058 g_699058[37];

/* ADDRESS: GOLDDE 0x005964a0 */
Entry* __cdecl hp_LookupProdEntry(char* c)
{
	int i;

	if (*c == 0x20 || *c == 0x1e || *c == 0x1f) {
		for (i = 0; i < 3; i++) {
			if (hp_SpecialProdEntries[i].key == *c) {
				return &hp_SpecialProdEntries[i];
			}
		}
	}
	for (i = 0; i < 37; i++) {
		if (((Entry*)g_699058)[i].key == *c) {
			return &((Entry*)g_699058)[i];
		}
	}
	return 0;
}

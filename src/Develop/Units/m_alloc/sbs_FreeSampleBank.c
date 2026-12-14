#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <string.h>


/* ADDRESS: GOLDTL 0x00424040 */
int sbs_FreeSampleBank(char* name)
{
	char* e;
	int ret;
	char* prev;
	volatile int r;
	int t;

	ret = 0;
	prev = 0;

	if (name != 0) {
		t = sbs_RemoveSetSamples(name, 0);
		r = t;
		if (t != 0) {
			return t;
		}
		for (e = *(char**) (sbs_BankManager + 0x3c); e != 0; e = *(char**) (e + 0x3c)) {
			if (strcmp(e, name) == 0) {
				if (prev != 0) {
					*(char**) (prev + 0x3c) = *(char**) (e + 0x3c);
				}
				else {
					*(char**) (sbs_BankManager + 0x3c) = *(char**) (e + 0x3c);
				}
				m_FreeTracked(e);
				sbs_BankCount++;
				return r;
			}
			prev = e;
		}
		return r;
	}
	for (e = *(char**) (sbs_BankManager + 0x3c); e != 0; e = *(char**) (sbs_BankManager + 0x3c), sbs_BankCount++) {
		if (sbs_FreeSampleBank(e) != 0) {
			return -1;
		}
	}
	return ret;
}

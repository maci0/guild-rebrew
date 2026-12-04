

#include "Develop/Units/Msx/sbs_set_record.h"
SBS_SET_RECORD* __cdecl sbs_FindSet(char*);

int __cdecl sbs_CountSetEntries(char* name)
{
	int n;
	SBS_SET_RECORD* p;
	char* q;

	n = 0;
	if (name != 0) {
		p = sbs_FindSet(name);
		if (p != 0) {
			for (q = p->f_38.p; q != 0; q = *(char**) (q + 0x104)) {
				n++;
			}
		}
	} else {
		for (q = *(char**) (*(char**) 0x6b7d68 + 0x3c); q != 0; q = *(char**) (q + 0x3c)) {
			n += sbs_CountSetEntries(q);
		}
	}
	return n;
}

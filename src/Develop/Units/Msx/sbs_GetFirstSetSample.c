#include "Develop/DieGildeAddOn/game/game_data.h"


#include <string.h>

#include "Develop/Units/Msx/sbs_set_record.h"
SBS_SET_RECORD* sbs_FindSet(char*);

char* sbs_GetFirstSetSample(char* name, char* dst, int n)
{
	char* r = 0;
	SBS_SET_RECORD* p;
	char* s;

	if (sbs_BankManager != 0) {
		p = sbs_FindSet(name);
		if (p != 0) {
			s = p->f_38.p;
			if (s != 0) {
				strncpy(dst, s, n);
				r = s;
			}
		}
	}
	return r;
}

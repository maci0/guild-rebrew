#include <string.h>

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"
SBS_SET_RECORD* __cdecl sbs_FindSet(char* name);

/* ADDRESS: GOLDTL 0x00424130 */
int __cdecl sbs_RemoveSetSamples(char* set, char* name)
{
	SBS_SET_RECORD* scope;
	SBS_SAMPLE_ENTRY* e;
	SBS_SAMPLE_ENTRY* prev;
	char* next;
	int r;

	r = 0;
	prev = 0;
	scope = sbs_FindSet(set);
	if (scope != 0) {
		if (name != 0) {
			for (e = (SBS_SAMPLE_ENTRY*) scope->f_38.p; e != 0; e = (SBS_SAMPLE_ENTRY*) e->f_104) {
				if (strcmp((char *) e, name) == 0) {
					if (prev != 0) {
						prev->f_104 = e->f_104;
					} else {
						scope->f_38.p = e->f_104;
					}
					scope->f_34 -= e->f_100;
					*(int*) (sbs_BankManager + 0x34) -= e->f_100;
					m_FreeTracked(e);
					sbs_BankCount++;
					break;
				}
				prev = e;
			}
		} else {
			e = (SBS_SAMPLE_ENTRY*) scope->f_38.p;
			while (e != 0) {
				next = e->f_104;
				scope->f_34 -= e->f_100;
				*(int*) (sbs_BankManager + 0x34) -= e->f_100;
				m_FreeTracked(e);
				sbs_BankCount++;
				e = next;
			}
			scope->f_38.p = 0;
		}
	} else {
		r = -1;
	}
	return r;
}

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
SBS_SET_RECORD* sbs_FindSet(char* name);

/* ADDRESS: GOLDTL 0x00424130 */
int sbs_RemoveSetSamples(char* set, char* name)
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
			for (e = (SBS_SAMPLE_ENTRY*) scope->first_sample.p; e != 0; e = (SBS_SAMPLE_ENTRY*) e->next_sample) {
				if (strcmp((char*) e, name) == 0) {
					if (prev != 0) {
						prev->next_sample = e->next_sample;
					}
					else {
						scope->first_sample.p = e->next_sample;
					}
					scope->total_sample_file_bytes -= e->file_size_bytes;
					*(int*) (sbs_BankManager + 0x34) -= e->file_size_bytes;
					m_FreeTracked(e);
					sbs_BankCount++;
					break;
				}
				prev = e;
			}
		}
		else {
			e = (SBS_SAMPLE_ENTRY*) scope->first_sample.p;
			while (e != 0) {
				next = e->next_sample;
				scope->total_sample_file_bytes -= e->file_size_bytes;
				*(int*) (sbs_BankManager + 0x34) -= e->file_size_bytes;
				m_FreeTracked(e);
				sbs_BankCount++;
				e = next;
			}
			scope->first_sample.p = 0;
		}
	}
	else {
		r = -1;
	}
	return r;
}

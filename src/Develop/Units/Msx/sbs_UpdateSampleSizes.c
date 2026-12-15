#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"

#include <string.h>

char* sbs_GetFirstSet(char* dst, int n);
int sbs_GetFileSize(char* name);

/* Loads every sample of the bank, substituting the language for "%lang". */
/* ADDRESS: GOLDTL 0x00425980 */
int sbs_UpdateSampleSizes(char* lang)
{
	char* v;
	char name[0x100];
	char vname[0x100];
	char* s;
	char* p;

	if (sbs_BankManager != 0) {
		s = sbs_GetFirstRootSample(name, 0x100);
		((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes = 0;
		while (s != 0) {
			p = strstr(name, "%lang");
			if (p != 0) {
				*p = 0;
				strcat(name, lang);
				strcat(name, s + (p - name) + 5);
			}
			((SBS_SAMPLE_ENTRY*) s)->file_size_bytes = sbs_GetFileSize(name);
			if (((SBS_SAMPLE_ENTRY*) s)->file_size_bytes == 0) {
				return -1;
			}
			((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes += ((SBS_SAMPLE_ENTRY*) s)->file_size_bytes;
			s = sbs_GetNextSample(s, name, 0x100);
		}
		for (v = sbs_GetFirstSet(vname, 0x100); v != 0; v = sbs_GetNextSet(v, vname, 0x100)) {
			s = sbs_GetFirstSetSample(vname, name, 0x100);
			((SBS_SET_RECORD*) v)->total_sample_file_bytes = 0;
			while (s != 0) {
				p = strstr(name, "%lang");
				if (p != 0) {
					*p = 0;
					strcat(name, lang);
					strcat(name, s + (p - name) + 5);
				}
				((SBS_SAMPLE_ENTRY*) s)->file_size_bytes = sbs_GetFileSize(name);
				if (((SBS_SAMPLE_ENTRY*) s)->file_size_bytes == 0) {
					return -1;
				}
				((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes +=
					((SBS_SAMPLE_ENTRY*) s)->file_size_bytes;
				((SBS_SET_RECORD*) v)->total_sample_file_bytes += ((SBS_SAMPLE_ENTRY*) s)->file_size_bytes;
				s = sbs_GetNextSample(s, name, 0x100);
			}
		}
		return 0;
	}
	return -1;
}

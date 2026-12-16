#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"

#include <string.h>

char* sbs_GetFirstSet(char* dst, int n);
long sbs_GetFileSize(char* path);

/* Loads every sample of the bank, substituting the language for "%lang". */
/* ADDRESS: GOLDTL 0x00425980 */
int sbs_UpdateSampleSizes(char* lang)
{
	char* sample_set;
	char sample_path[0x100];
	char set_name[0x100];
	char* sample_entry;
	char* language_marker;

	if (sbs_BankManager != 0) {
		sample_entry = (char*) sbs_GetFirstRootSample((int) sample_path, 0x100);
		((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes = 0;
		while (sample_entry != 0) {
			language_marker = strstr(sample_path, "%lang");
			if (language_marker != 0) {
				*language_marker = 0;
				strcat(sample_path, lang);
				strcat(sample_path, sample_entry + (language_marker - sample_path) + 5);
			}
			((SBS_SAMPLE_ENTRY*) sample_entry)->file_size_bytes = sbs_GetFileSize(sample_path);
			if (((SBS_SAMPLE_ENTRY*) sample_entry)->file_size_bytes == 0) {
				return -1;
			}
			((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes +=
				((SBS_SAMPLE_ENTRY*) sample_entry)->file_size_bytes;
			sample_entry = sbs_GetNextSample(sample_entry, sample_path, 0x100);
		}
		for (sample_set = sbs_GetFirstSet(set_name, 0x100); sample_set != 0;
			 sample_set = sbs_GetNextSet(sample_set, set_name, 0x100)) {
			sample_entry = sbs_GetFirstSetSample(set_name, sample_path, 0x100);
			((SBS_SET_RECORD*) sample_set)->total_sample_file_bytes = 0;
			while (sample_entry != 0) {
				language_marker = strstr(sample_path, "%lang");
				if (language_marker != 0) {
					*language_marker = 0;
					strcat(sample_path, lang);
					strcat(sample_path, sample_entry + (language_marker - sample_path) + 5);
				}
				((SBS_SAMPLE_ENTRY*) sample_entry)->file_size_bytes = sbs_GetFileSize(sample_path);
				if (((SBS_SAMPLE_ENTRY*) sample_entry)->file_size_bytes == 0) {
					return -1;
				}
				((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes +=
					((SBS_SAMPLE_ENTRY*) sample_entry)->file_size_bytes;
				((SBS_SET_RECORD*) sample_set)->total_sample_file_bytes +=
					((SBS_SAMPLE_ENTRY*) sample_entry)->file_size_bytes;
				sample_entry = sbs_GetNextSample(sample_entry, sample_path, 0x100);
			}
		}
		return 0;
	}
	return -1;
}

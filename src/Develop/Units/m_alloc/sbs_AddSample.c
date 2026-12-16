#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
extern char str_sbs_AddSample[14];

char* sbs_FindRootSample(char* sample_name);
int* sbs_GetLastRootSample(void);
long sbs_GetFileSize(char* path);

/* ADDRESS: GOLDTL 0x00424420 */
unsigned int sbs_AddSample(char* sample_path)
{
	SBS_SAMPLE_ENTRY* last_sample;
	char* new_sample;
	long file_size;

	if (sbs_BankManager == 0) {
		return 0xffffffff;
	}
	if (sbs_FindRootSample(sample_path) != 0) {
		return 0xffffffff;
	}
	last_sample = (SBS_SAMPLE_ENTRY*) sbs_GetLastRootSample();
	if (last_sample != 0) {
		new_sample = m_alloc(sizeof(SBS_SAMPLE_ENTRY), str_sbs_AddSample);
		last_sample->next_sample = new_sample;
		if (new_sample != 0) {
			int clear_bytes = sizeof(SBS_SAMPLE_ENTRY);
			char* clear_target = new_sample;
			__asm {
				mov edi, clear_target
				mov ebx, clear_bytes
				xor eax, eax
				lea ecx, [edi+edi*2]
				and ecx, 3
				sub ebx, ecx
				jle short Fill0
				rep stosb
				mov ecx, ebx
				and ebx, 3
				shr ecx, 2
				rep stosd
			Fill0:
				add ecx, ebx
				rep stosb
			}
			strncpy(
				((SBS_SAMPLE_ENTRY*) last_sample->next_sample)->sample_name,
				sample_path,
				sizeof(last_sample->sample_name)
			);
			file_size = sbs_GetFileSize(sample_path);
			((SBS_SAMPLE_ENTRY*) last_sample->next_sample)->file_size_bytes = file_size;
			((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes +=
				((SBS_SAMPLE_ENTRY*) last_sample->next_sample)->file_size_bytes;
			sbs_BankCount = sbs_BankCount + 1;
			return 0;
		}
	}
	else {
		new_sample = m_alloc(sizeof(SBS_SAMPLE_ENTRY), str_sbs_AddSample);
		((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p = new_sample;
		new_sample = ((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p;
		if (new_sample != 0) {
			int clear_bytes = sizeof(SBS_SAMPLE_ENTRY);
			char* clear_target = new_sample;
			__asm {
				mov edi, clear_target
				mov ebx, clear_bytes
				xor eax, eax
				lea ecx, [edi+edi*2]
				and ecx, 3
				sub ebx, ecx
				jle short Fill1
				rep stosb
				mov ecx, ebx
				and ebx, 3
				shr ecx, 2
				rep stosd
			Fill1:
				add ecx, ebx
				rep stosb
			}
			strncpy(
				((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p)->sample_name,
				sample_path,
				sizeof(last_sample->sample_name)
			);
			file_size = sbs_GetFileSize(sample_path);
			((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p)->file_size_bytes = file_size;
			((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes +=
				((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p)->file_size_bytes;
			sbs_BankCount = sbs_BankCount + 1;
			return 0;
		}
	}
	return 0xffffffff;
}

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"

#include <string.h>
extern char str_sbs_AddSampleToV[17];

#include "Develop/Units/m_alloc/m_alloc.h"
char* sbs_FindSet(int set_name_address);
long sbs_GetFileSize(char* path);

#pragma optimize("y", off)

/* ADDRESS: GOLDTL 0x00424270 */
unsigned int sbs_AddSampleToSet(unsigned int set_name_address, char* sample_path)
{
	char* new_sample;
	char* last_sample;
	char* sample_set;

	sample_set = sbs_FindSet(set_name_address);
	if (sample_set) {
		if (!sbs_FindSetSample(set_name_address, (const char*) sample_path)) {
			last_sample = sbs_GetLastSetSample(set_name_address);

			if (last_sample) {
				new_sample = m_alloc(sizeof(SBS_SAMPLE_ENTRY), str_sbs_AddSampleToV);
				((SBS_SAMPLE_ENTRY*) last_sample)->next_sample = new_sample;
				if (((SBS_SAMPLE_ENTRY*) last_sample)->next_sample) {
					int clear_bytes = sizeof(SBS_SAMPLE_ENTRY);
					char* clear_target = new_sample;
					/* Native fill core at 0x4242e4-0x424304. */
					__asm {
			mov edi, clear_target
			mov ebx, clear_bytes
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L1
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L1:
			add ecx, ebx
			rep stosb
					}
					strncpy(
						((SBS_SAMPLE_ENTRY*) ((SBS_SAMPLE_ENTRY*) last_sample)->next_sample)->sample_name,
						sample_path,
						0x100
					);
					((SBS_SAMPLE_ENTRY*) ((SBS_SAMPLE_ENTRY*) last_sample)->next_sample)->file_size_bytes =
						sbs_GetFileSize(sample_path);
					((SBS_SET_RECORD*) sample_set)->total_sample_file_bytes +=
						((SBS_SAMPLE_ENTRY*) ((SBS_SAMPLE_ENTRY*) last_sample)->next_sample)->file_size_bytes;
					((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes +=
						((SBS_SAMPLE_ENTRY*) ((SBS_SAMPLE_ENTRY*) last_sample)->next_sample)->file_size_bytes;
					sbs_BankCount++;
					return 0;
				}
			}
			else {
				new_sample = m_alloc(sizeof(SBS_SAMPLE_ENTRY), str_sbs_AddSampleToV);
				((SBS_SET_RECORD*) sample_set)->first_sample.p = new_sample;
				if (((SBS_SET_RECORD*) sample_set)->first_sample.p) {
					int clear_bytes = sizeof(SBS_SAMPLE_ENTRY);
					char* clear_target = new_sample;
					/* Native fill core at 0x424389-0x4243a9. */
					__asm {
			mov edi, clear_target
			mov ebx, clear_bytes
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L2
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L2:
			add ecx, ebx
			rep stosb
					}
					strncpy(
						((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sample_set)->first_sample.p)->sample_name,
						sample_path,
						0x100
					);
					((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sample_set)->first_sample.p)->file_size_bytes =
						sbs_GetFileSize(sample_path);
					((SBS_SET_RECORD*) sample_set)->total_sample_file_bytes +=
						((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sample_set)->first_sample.p)->file_size_bytes;
					((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes +=
						((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sample_set)->first_sample.p)->file_size_bytes;
					sbs_BankCount++;
					return 0;
				}
			}
		}
	}
	return 0xffffffff;
}

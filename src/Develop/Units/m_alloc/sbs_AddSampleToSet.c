#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"

#include <string.h>
extern char str_sbs_AddSampleToV[17];

#include "Develop/Units/m_alloc/m_alloc.h"
char* sbs_FindSet(int set_name);
int sbs_GetFileSize(unsigned int path);

#pragma optimize("y", off)

/* ADDRESS: GOLDTL 0x00424270 */
unsigned int sbs_AddSampleToSet(unsigned int set_name, unsigned int sampleName)
{
	char* new_sample;
	char* last_sample;
	char* sample_set;
	char* fill;

	sample_set = sbs_FindSet(set_name);
	if (sample_set) {
		if (!sbs_FindSetSample(set_name, (const char*) sampleName)) {
			last_sample = sbs_GetLastSetSample(set_name);
			new_sample = m_alloc(0x108, str_sbs_AddSampleToV);
			if (last_sample) {
				*(char**) (last_sample + 0x104) = new_sample;
				if (*(char**) (last_sample + 0x104)) {
					fill = new_sample;
					set_name = 0x108;
					/* Native fill core at 0x4242e4-0x424304. */
					__asm {
			mov edi, fill
			mov ebx, set_name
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
					strncpy(*(char**) (last_sample + 0x104), (char*) sampleName, 0x100);
					*(int*) (*(char**) (last_sample + 0x104) + 0x100) = sbs_GetFileSize(sampleName);
					*(int*) (sample_set + 0x34) += *(int*) (*(char**) (last_sample + 0x104) + 0x100);
					*(int*) (sbs_BankManager + 0x34) += *(int*) (*(char**) (last_sample + 0x104) + 0x100);
					sbs_BankCount++;
					return 0;
				}
			}
			else {
				*(char**) (sample_set + 0x38) = new_sample;
				if (*(char**) (sample_set + 0x38)) {
					fill = new_sample;
					set_name = 0x108;
					/* Native fill core at 0x424389-0x4243a9. */
					__asm {
			mov edi, fill
			mov ebx, set_name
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
					strncpy(*(char**) (sample_set + 0x38), (char*) sampleName, 0x100);
					*(int*) (*(char**) (sample_set + 0x38) + 0x100) = sbs_GetFileSize(sampleName);
					*(int*) (sample_set + 0x34) += *(int*) (*(char**) (sample_set + 0x38) + 0x100);
					*(int*) (sbs_BankManager + 0x34) += *(int*) (*(char**) (sample_set + 0x38) + 0x100);
					sbs_BankCount++;
					return 0;
				}
			}
		}
	}
	return 0xffffffff;
}

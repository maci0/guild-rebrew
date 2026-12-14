#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"

#include <string.h>
extern char str_sbs_AddSampleToV[17];

#include "Develop/Units/m_alloc/m_alloc.h"
char* sbs_FindSet(int id);
int sbs_GetFileSize(unsigned int a0);

#pragma optimize("y", off)

/* ADDRESS: GOLDTL 0x00424270 */
unsigned int sbs_AddSampleToSet(unsigned int a0, unsigned int sampleName)
{
	char* p;
	char* v3;
	char* v2;
	char* fill;

	v2 = sbs_FindSet(a0);
	if (v2) {
		if (!sbs_FindSetSample(a0, sampleName)) {
			v3 = sbs_GetLastSetSample(a0);
			p = m_alloc(0x108, str_sbs_AddSampleToV);
			if (v3) {
				*(char**) (v3 + 0x104) = p;
				if (*(char**) (v3 + 0x104)) {
					fill = p;
					a0 = 0x108;
					/* Native fill core at 0x4242e4-0x424304. */
					__asm {
			mov edi, fill
			mov ebx, a0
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
					strncpy(*(char**) (v3 + 0x104), (char*) sampleName, 0x100);
					*(int*) (*(char**) (v3 + 0x104) + 0x100) = sbs_GetFileSize(sampleName);
					*(int*) (v2 + 0x34) += *(int*) (*(char**) (v3 + 0x104) + 0x100);
					*(int*) (sbs_BankManager + 0x34) += *(int*) (*(char**) (v3 + 0x104) + 0x100);
					sbs_BankCount++;
					return 0;
				}
			}
			else {
				*(char**) (v2 + 0x38) = p;
				if (*(char**) (v2 + 0x38)) {
					fill = p;
					a0 = 0x108;
					/* Native fill core at 0x424389-0x4243a9. */
					__asm {
			mov edi, fill
			mov ebx, a0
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
					strncpy(*(char**) (v2 + 0x38), (char*) sampleName, 0x100);
					*(int*) (*(char**) (v2 + 0x38) + 0x100) = sbs_GetFileSize(sampleName);
					*(int*) (v2 + 0x34) += *(int*) (*(char**) (v2 + 0x38) + 0x100);
					*(int*) (sbs_BankManager + 0x34) += *(int*) (*(char**) (v2 + 0x38) + 0x100);
					sbs_BankCount++;
					return 0;
				}
			}
		}
	}
	return 0xffffffff;
}

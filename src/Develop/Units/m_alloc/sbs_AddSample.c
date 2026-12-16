#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>
extern char str_sbs_AddSample[14];

int sbs_FindRootSample(unsigned int sample_name);
int sbs_GetLastRootSample(void);
char* m_alloc(unsigned int size, char* file);
int sbs_GetFileSize(unsigned int path);
char* strncpy(char* dst, const char* src, unsigned int n);

/* ADDRESS: GOLDTL 0x00424420 */
unsigned int sbs_AddSample(unsigned int bankName)
{
	char* root_sample;
	char* new_sample;
	unsigned int path_or_size;
	int clear_bytes;
	char* clear_target;

	if (sbs_BankManager == 0) {
		return 0xffffffff;
	}
	root_sample = (char*) sbs_FindRootSample(bankName);
	if (root_sample != 0) {
		return 0xffffffff;
	}
	root_sample = (char*) sbs_GetLastRootSample();
	path_or_size = bankName;
	if (root_sample != 0) {
		new_sample = m_alloc(0x108, str_sbs_AddSample);
		*(char**) (root_sample + 0x104) = new_sample;
		if (new_sample != 0) {
			clear_bytes = 0x108;
			clear_target = new_sample;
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
			strncpy(*(char**) (root_sample + 0x104), (char*) bankName, 0x100);
			path_or_size = sbs_GetFileSize(path_or_size);
			*(unsigned int*) (*(char**) (root_sample + 0x104) + 0x100) = path_or_size;
			*(int*) (sbs_BankManager + 0x34) =
				*(int*) (sbs_BankManager + 0x34) + *(int*) (*(char**) (root_sample + 0x104) + 0x100);
			sbs_BankCount = sbs_BankCount + 1;
			return 0;
		}
	}
	else {
		new_sample = m_alloc(0x108, str_sbs_AddSample);
		*(char**) (sbs_BankManager + 0x38) = new_sample;
		new_sample = *(char**) (sbs_BankManager + 0x38);
		if (new_sample != 0) {
			clear_bytes = 0x108;
			clear_target = new_sample;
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
			strncpy(*(char**) (sbs_BankManager + 0x38), (char*) bankName, 0x100);
			path_or_size = sbs_GetFileSize(path_or_size);
			*(unsigned int*) (*(char**) (sbs_BankManager + 0x38) + 0x100) = path_or_size;
			*(int*) (sbs_BankManager + 0x34) =
				*(int*) (sbs_BankManager + 0x34) + *(int*) (*(char**) (sbs_BankManager + 0x38) + 0x100);
			sbs_BankCount = sbs_BankCount + 1;
			return 0;
		}
	}
	return 0xffffffff;
}

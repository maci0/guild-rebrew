

#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_sbs_CreateSB[];
void __cdecl sbs_DestroySB(void);
char* __cdecl m_alloc(int size, char* tag);
char* __cdecl strncpy(char* dst, const char* src, unsigned int n);

int __cdecl sbs_CreateSB(char* s)
{
	int n;

	sbs_DestroySB();
	if (sbs_BankManager == 0 && s != 0) {
		sbs_BankManager = m_alloc(0x40, str_sbs_CreateSB);
		if (sbs_BankManager != 0) {
			n = 0x40;
			__asm {
				mov edi, sbs_BankManager
				mov ebx, n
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
			strncpy(sbs_BankManager, s, 0x32);
			sbs_BankCount++;
			return 0;
		}
	}
	return -1;
}

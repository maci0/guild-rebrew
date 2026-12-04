#include <string.h>
#include "Develop/Units/Msx/sbs_set_record.h"
extern char str_sbs_AddVar[11];

extern char* sbs_BankManager;
extern int g_6b7d6c;

SBS_SET_RECORD* __cdecl sbs_FindSet(char* s);
SBS_SET_RECORD* __cdecl sbs_GetLastSet(void);
char* __cdecl m_alloc(int size, char* tag);
char* __cdecl strncpy(char* dst, const char* src, unsigned int n);

/* ADDRESS: GOLDTL 0x00423e10 */
int __cdecl sbs_CreateSet(char* s)
{
	SBS_SET_RECORD* list;
	char* buf;
	char* fp;
	int fn;

	if (sbs_BankManager == 0 || sbs_FindSet(s) != 0) {
		return -1;
	}
	list = sbs_GetLastSet();
	buf = m_alloc(0x40, str_sbs_AddVar);
	if (list != 0) {
		list->f_3c.p = buf;
		if (buf == 0) {
			return -1;
		}
		{
			int n;
			char* p;

			n = 0x40;
			p = buf;
			__asm {
				mov edi, p
				mov ebx, n
				xor eax, eax
				lea ecx, [edi+edi*2]
				and ecx, 3
				sub ebx, ecx
				jle short L34
				rep stosb
				mov ecx, ebx
				and ebx, 3
				shr ecx, 2
				rep stosd
			L34:
				add ecx, ebx
				rep stosb
			}
		}
		strncpy(buf, s, 0x32);
		g_6b7d6c++;
		return 0;
	}
	fp = buf;
	if (buf == 0) {
		return -1;
	}
	fn = 0x40;
	__asm {
		mov edi, fp
		mov ebx, fn
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L44
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	L44:
		add ecx, ebx
		rep stosb
	}
	strncpy(buf, s, 0x32);
	*(char**) (sbs_BankManager + 0x3c) = buf;
	g_6b7d6c++;
	return 0;
}

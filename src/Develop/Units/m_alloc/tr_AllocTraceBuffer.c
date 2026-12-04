extern char* err_TraceStackBase;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* err_TraceStackEnd;
extern char str_tr_startup[];
extern char* err_TraceGuardHeadStr;
extern char* err_TraceGuardTailStr;
char* __cdecl m_alloc(int size, char* tag);
char* __cdecl strncpy(char* dst, const char* src, unsigned int n);


/* ADDRESS: GOLDTL 0x0042dfb0 */
/* ADDRESS: GOLDDE 0x00427d80 */
int __cdecl tr_AllocTraceBuffer(unsigned short count)
{
	char tmpl[0x84];
	int len;
	char* d;
	char* p;
	char* s;
	int len2;

	if (count == 0) {
		return -1;
	}
	if (err_TraceStackBase != 0) {
		return -2;
	}
	err_TraceStackBase = m_alloc(count * 0x84, str_tr_startup);
	if (err_TraceStackBase == 0) {
		return -3;
	}
	err_TraceStackTop = err_TraceStackBase;
	err_TraceStackEnd = err_TraceStackBase + count * 0x84;
	len = 0x84;
	d = tmpl;
	__asm {
		mov edi, d
		mov ebx, len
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
	strncpy(tmpl, err_TraceGuardHeadStr, 0xd);
	strncpy(tmpl + 0x74, err_TraceGuardTailStr, 0xd);
	for (p = err_TraceStackTop; p < err_TraceStackEnd; p += 0x84) {
		len2 = 0x84;
		s = tmpl;
		__asm {
			mov edi, p
			mov esi, s
			mov ebx, len2
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L2
			rep movsb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep movsd
		L2:
			add ecx, ebx
			rep movsb
		}
	}
	return 0;
}

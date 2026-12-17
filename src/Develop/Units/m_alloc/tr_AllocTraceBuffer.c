#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

extern char* err_TraceStackBase;
extern char* err_TraceStackEnd;
extern char str_tr_startup[];
extern char* err_TraceGuardHeadStr;
extern char* err_TraceGuardTailStr;

char* strncpy(char* dst, const char* src, unsigned int n);

/* ADDRESS: GOLD 0x0042ea90 */
/* ADDRESS: GOLDTL 0x0042dfb0 */
/* ADDRESS: GOLDDETL 0x00427d80 */
int tr_AllocTraceBuffer(unsigned short count)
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

/* ADDRESS: GOLD 0x0042ebc0 */
/* ADDRESS: GOLDTL 0x0042e0e0 */
/* ADDRESS: GOLDDETL 0x00427eb0 */
void tr_FreeStartupBuffer(void)
{
	if (err_TraceStackBase != 0 && err_TraceStackBase >= err_TraceStackTop) {
		m_FreeTracked(err_TraceStackBase);
		err_TraceStackTop = 0;
		err_TraceStackEnd = 0;
		err_TraceStackBase = 0;
		return;
	}
	__asm { int 3 }
}

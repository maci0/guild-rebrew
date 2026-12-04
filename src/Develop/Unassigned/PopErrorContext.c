#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* err_TraceStackBase;

static __inline void fill0_42e180(char* dst, int size)
{
	char* d;
	int n;

	n = size;
	d = dst;
	__asm {
		mov edi, d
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
}

/* ADDRESS: GOLDTL 0x0042e180 */
void __cdecl PopErrorContext(void)
{
	if (err_TraceStackTop != 0 && err_TraceStackTop > err_TraceStackBase) {
		err_TraceStackTop -= 0x84;
		fill0_42e180(err_TraceStackTop + 0xe, 0x30);
		fill0_42e180(err_TraceStackTop + 0x3e, 0x30);
		*(int*) (err_TraceStackTop + 0x70) = 0;
	} else {
		__asm { int 3 }
	}
}

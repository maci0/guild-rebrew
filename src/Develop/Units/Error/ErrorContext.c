#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"

extern char *err_TraceStackEnd;
extern char* err_TraceStackBase;

void LogMessageInternal(char* module, unsigned int line, char* msg, int severity);

/* ADDRESS: GOLDTL 0x0042e120 */
void PushErrorContext(char *msg, char *module, int line)
{
    if (err_TraceStackTop >= err_TraceStackEnd) {
        __asm { int 3 }
        return;
    }
    *(int *)(err_TraceStackTop + 0x70) = line;
    strncpy(err_TraceStackTop + 0xe, msg, 0x2f);
    strncpy(err_TraceStackTop + 0x3e, module, 0x2f);
    err_TraceStackTop = err_TraceStackTop + 0x84;
}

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
void PopErrorContext(void)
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

/* ADDRESS: GOLDTL 0x0042e220 */
void DumpErrorContext(void)
{
	char* p;

	p = err_TraceStackTop;
	while (p > err_TraceStackBase) {
		p -= 0x84;
		LogMessageInternal(p + 0x3e, *(int*) (p + 0x70), p + 0xe, 0x400);
	}
}

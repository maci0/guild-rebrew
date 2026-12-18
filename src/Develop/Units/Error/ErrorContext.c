#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Error/error.h"

#include <string.h>

/* ADDRESS: GOLDTL 0x0042e120 */
void PushErrorContext(char* msg, char* module, int line)
{
	if (err_TraceStackTop >= err_TraceStackEnd) {
#ifdef NOASM
		{
			__declspec(dllimport) void __stdcall DebugBreak(void);

			DebugBreak();
		}
#else
		/* Debugger breakpoint on a failed pointer check; no registers used. Asm
		 * because MSVC 6 has no breakpoint intrinsic. */
		/* clang-format off */
		__asm {
			int 3 ; breakpoint trap
		}
		/* clang-format on */
#endif
		return;
	}
	*(int*) (err_TraceStackTop + 0x70) = line;
	strncpy(err_TraceStackTop + 0xe, msg, 0x2f);
	strncpy(err_TraceStackTop + 0x3e, module, 0x2f);
	err_TraceStackTop = err_TraceStackTop + 0x84;
}

__inline static void fill0_42e180(char* dst, int size)
{
	char* d;
	int n;

	n = size;
	d = dst;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (d);
		int fill_len_ = (int) (n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: zero (or, for the value variant, fill with the low byte of
	 * eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
	 * dwords, then the tail. Inputs: edi destination, ebx byte count. Clobbers
	 * eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees used.
	 * Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, d           ; edi = destination
		mov ebx, n           ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L1         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L1:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
	/* clang-format on */
#endif
}

/* ADDRESS: GOLDTL 0x0042e180 */
void PopErrorContext(void)
{
	if (err_TraceStackTop != 0 && err_TraceStackTop > err_TraceStackBase) {
		err_TraceStackTop -= 0x84;
		fill0_42e180(err_TraceStackTop + 0xe, 0x30);
		fill0_42e180(err_TraceStackTop + 0x3e, 0x30);
		*(int*) (err_TraceStackTop + 0x70) = 0;
	}
	else {
#ifdef NOASM
		{
			__declspec(dllimport) void __stdcall DebugBreak(void);

			DebugBreak();
		}
#else
		/* Debugger breakpoint on a failed pointer check; no registers used. Asm
		 * because MSVC 6 has no breakpoint intrinsic. */
		/* clang-format off */
		__asm {
			int 3 ; breakpoint trap
		}
		/* clang-format on */
#endif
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

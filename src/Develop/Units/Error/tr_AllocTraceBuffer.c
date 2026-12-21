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
/* ADDRESS: GOLDDE 0x0042ea90 */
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
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (d);
		int fill_len_ = (int) (len);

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
		mov ebx, len         ; ebx = byte count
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
	strncpy(tmpl, err_TraceGuardHeadStr, 0xd);
	strncpy(tmpl + 0x74, err_TraceGuardTailStr, 0xd);
	for (p = err_TraceStackTop; p < err_TraceStackEnd; p += 0x84) {
		len2 = 0x84;
		s = tmpl;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (p);
			const char* copy_src_ = (const char*) (s);
			int copy_len_ = (int) (len2);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov esi, s           ; esi = source
			mov ebx, len2        ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
		/* clang-format on */
#endif
	}
	return 0;
}

/* ADDRESS: GOLD 0x0042ebc0 */
/* ADDRESS: GOLDTL 0x0042e0e0 */
/* ADDRESS: GOLDDETL 0x00427eb0 */
/* ADDRESS: GOLDDE 0x0042ebc0 */
void tr_FreeStartupBuffer(void)
{
	if (err_TraceStackBase != 0 && err_TraceStackBase >= err_TraceStackTop) {
		m_FreeTracked(err_TraceStackBase);
		err_TraceStackTop = 0;
		err_TraceStackEnd = 0;
		err_TraceStackBase = 0;
		return;
	}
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

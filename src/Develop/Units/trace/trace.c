/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#include "Develop/Units/Error/error.h"
#endif
#include <string.h>

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#include "Develop/Units/m_alloc/m_alloc_checks.h"
#include "Develop/Units/d3/d3_object.h"
#endif
/* clang-format on */

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct CH_ACTOR_VALIDATE_SUB {
	char pad_000[0x68];
	void* f068;
} CH_ACTOR_VALIDATE_SUB;

/* SIZE 0x6c */
typedef struct VAL_OBJ {
	char pad_000[0x34];
	void* f034;
	char pad_038[0x38];
	void* f070;
	void* f074;
	void* f078;
	void* f07c;
	void* f080;
} CH_ACTOR_VALIDATE_OBJ;

#endif

extern char* err_TraceStackBase;
extern char* err_TraceStackEnd;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d3_VisitSceneObjects(int scene, int node, int flags, int callback, int context);
#endif

char* err_TraceGuardHeadStr = "*bRaIn DeaD%&";
char* err_TraceGuardTailStr = "%aRscH Ab :-)";
char* err_TraceStackTop = 0;
char* err_TraceStackEnd = 0;
char* err_TraceStackBase = 0;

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
	err_TraceStackBase = m_alloc(count * 0x84, "tr_startup");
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
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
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

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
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
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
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

/* SIZE 0x84 */
/* ADDRESS: GOLDTL 0x0042e260 */
void ch_ValidateActorPtrs(struct VAL_OBJ* o)
{
	void* p;

	if (o == 0) {
		return;
	}
	if (!m_is_tracked(o)) {
		DumpErrorContext();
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
	p = o->f034;
	if (p != 0 && !m_is_tracked(p)) {
		DumpErrorContext();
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
	if (o->f070 != 0 && (p = ((CH_ACTOR_VALIDATE_SUB*) o->f070)->f068) != 0 && !m_is_tracked(p)) {
		DumpErrorContext();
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
	if (o->f074 != 0 && (p = ((CH_ACTOR_VALIDATE_SUB*) o->f074)->f068) != 0 && !m_is_tracked(p)) {
		DumpErrorContext();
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
	p = o->f078;
	if (p != 0 && !m_is_tracked(p)) {
		DumpErrorContext();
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
	if (o->f07c != 0 && (p = ((CH_ACTOR_VALIDATE_SUB*) o->f07c)->f068) != 0 && !m_is_tracked(p)) {
		DumpErrorContext();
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
	p = o->f080;
	if (p != 0 && !m_is_tracked(p)) {
		DumpErrorContext();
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

void ch_ValidateQueueTable(void)
{
	int o;
	char* base;

	base = ch_ActionQueuePool;
	for (o = 0; o < 0xc5440; o += 0x194) {
		if (*(unsigned char*) (base + o + 9) != 0) {
			ch_ValidateActorPtrs(*(int*) (base + o + 0x14));
			base = ch_ActionQueuePool;
		}
	}
}

void ch_ValidateCharacterTable(void)
{
	int a;
	int v;

	for (a = (int) ch_CharacterSlots; a < ((int) ch_CharacterSlots + 0xc00); a += 4) {
		v = *(int*) a;
		if (v != 0) {
			ch_ValidateActorPtrs(v);
		}
	}
}

void ch_ValidateObjectTables(void)
{
	ch_ValidateCharacterTable();
	ch_ValidateQueueTable();
}

/* ADDRESS: GOLDTL 0x0042e3c0 */
char d3_MeshVisitNoopCallback(void)
{
	return 1;
}

void d3_VisitSceneMeshesNoop(void)
{
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x40, (int) d3_MeshVisitNoopCallback, 0);
}

/* ADDRESS: GOLDTL 0x0042e3f0 */
void d3_TraverseSceneNoop(void)
{
	d3_VisitSceneMeshesNoop();
}

/* ADDRESS: GOLDTL 0x0042e400 */
int ch_ValidateSceneObjects(void)
{
	ch_ValidateObjectTables();
	return ((int (*)(void)) d3_TraverseSceneNoop)();
}

#endif

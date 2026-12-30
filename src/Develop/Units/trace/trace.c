/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Units/units_storage.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <string.h>
#if !defined(REBREW_GOLD)
#include "Develop/Units/Error/error.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/ch_action_record.h"
/* clang-format on */

typedef struct CH_ACTOR_VALIDATE_SUB {
	char unknown_000[0x68];
	void* f068;
} CH_ACTOR_VALIDATE_SUB;

/* Partial view through offset 0x83. */
typedef struct VAL_OBJ {
	char unknown_000[0x34];
	void* f034;
	char unknown_038[0x38];
	CH_ACTOR_VALIDATE_SUB* f070;
	CH_ACTOR_VALIDATE_SUB* f074;
	void* f078;
	CH_ACTOR_VALIDATE_SUB* f07c;
	void* f080;
} CH_ACTOR_VALIDATE_OBJ;

void d3_EnumObjectsUniverse(int scene, int node, int flags, int callback, int context);
#endif

typedef struct TRACE_CONTEXT_ENTRY {
	char head_guard[0x0e];
	char message[0x30];
	char module[0x30];
	char unknown_06e[2];
	int line;
	char tail_guard[0x10];
} TRACE_CONTEXT_ENTRY;

char* err_TraceGuardHeadStr = "*bRaIn DeaD%&";
char* err_TraceGuardTailStr = "%aRscH Ab :-)";
char* err_TraceStackTop = 0;
char* err_TraceStackEnd = 0;
char* err_TraceStackBase = 0;

/* ADDRESS: GOLD 0x0042ea90 */
/* ADDRESS: GOLDTL 0x0042dfb0 */
/* ADDRESS: GOLDDETL 0x00427d80 */
/* ADDRESS: GOLDDE 0x0042ea90 */
int tr_startup(unsigned short count)
{
	TRACE_CONTEXT_ENTRY template;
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
	err_TraceStackBase = m_alloc(count * sizeof(TRACE_CONTEXT_ENTRY), "tr_startup");
	if (err_TraceStackBase == 0) {
		return -3;
	}
	err_TraceStackTop = err_TraceStackBase;
	err_TraceStackEnd = err_TraceStackBase + count * sizeof(TRACE_CONTEXT_ENTRY);
	len = sizeof(TRACE_CONTEXT_ENTRY);
	d = (char*) &template;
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
	strncpy(template.head_guard, err_TraceGuardHeadStr, 0xd);
	strncpy(template.tail_guard, err_TraceGuardTailStr, 0xd);
	for (p = err_TraceStackTop; p < err_TraceStackEnd; p += sizeof(TRACE_CONTEXT_ENTRY)) {
		len2 = sizeof(TRACE_CONTEXT_ENTRY);
		s = (char*) &template;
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
void tr_shutdown(void)
{
	if (err_TraceStackBase != 0 && err_TraceStackBase >= err_TraceStackTop) {
		m_free_debug(err_TraceStackBase);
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

#if !defined(REBREW_GOLD)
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
	((TRACE_CONTEXT_ENTRY*) err_TraceStackTop)->line = line;
	strncpy(((TRACE_CONTEXT_ENTRY*) err_TraceStackTop)->message, msg, 0x2f);
	strncpy(((TRACE_CONTEXT_ENTRY*) err_TraceStackTop)->module, module, 0x2f);
	err_TraceStackTop = err_TraceStackTop + sizeof(TRACE_CONTEXT_ENTRY);
}

__inline static void trace_zero_fill(char* dst, int size)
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
		err_TraceStackTop -= sizeof(TRACE_CONTEXT_ENTRY);
		trace_zero_fill(((TRACE_CONTEXT_ENTRY*) err_TraceStackTop)->message, 0x30);
		trace_zero_fill(((TRACE_CONTEXT_ENTRY*) err_TraceStackTop)->module, 0x30);
		((TRACE_CONTEXT_ENTRY*) err_TraceStackTop)->line = 0;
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
void tr_log(void)
{
	char* p;

	p = err_TraceStackTop;
	while (p > err_TraceStackBase) {
		p -= sizeof(TRACE_CONTEXT_ENTRY);
		err_DoLog(
			((TRACE_CONTEXT_ENTRY*) p)->module,
			((TRACE_CONTEXT_ENTRY*) p)->line,
			((TRACE_CONTEXT_ENTRY*) p)->message,
			0x400
		);
	}
}

/* SIZE 0x84 */
/* ADDRESS: GOLDTL 0x0042e260 */
void tr_Character(struct VAL_OBJ* character)
{
	void* member;

	if (character == 0) {
		return;
	}
	if (!m_is_valid_ptr(character)) {
		tr_log();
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
	member = character->f034;
	if (member != 0 && !m_is_valid_ptr(member)) {
		tr_log();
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
	if (character->f070 != 0 && (member = character->f070->f068) != 0 && !m_is_valid_ptr(member)) {
		tr_log();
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
	if (character->f074 != 0 && (member = character->f074->f068) != 0 && !m_is_valid_ptr(member)) {
		tr_log();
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
	member = character->f078;
	if (member != 0 && !m_is_valid_ptr(member)) {
		tr_log();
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
	if (character->f07c != 0 && (member = character->f07c->f068) != 0 && !m_is_valid_ptr(member)) {
		tr_log();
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
	member = character->f080;
	if (member != 0 && !m_is_valid_ptr(member)) {
		tr_log();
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
	int queue_offset;
	char* base;

	base = ch_ActionQueue;
	for (queue_offset = 0; queue_offset < 0xc5440; queue_offset += sizeof(CH_ACTION_RECORD)) {
		CH_ACTION_RECORD* action;

		action = (CH_ACTION_RECORD*) (base + queue_offset);
		if (action->art.u8 != 0) {
			tr_Character((struct VAL_OBJ*) action->besitzer);
			base = ch_ActionQueue;
		}
	}
}

void ch_ValidateCharacterTable(void)
{
	int a;
	int v;

	for (a = (int) ch_Storage.ch_CharacterStock; a < ((int) ch_Storage.ch_CharacterStock + 0xc00); a += 4) {
		v = *(int*) a;
		if (v != 0) {
			tr_Character((struct VAL_OBJ*) v);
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
	d3_EnumObjectsUniverse(d3_ActiveScene, 0, 0x40, (int) d3_MeshVisitNoopCallback, 0);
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

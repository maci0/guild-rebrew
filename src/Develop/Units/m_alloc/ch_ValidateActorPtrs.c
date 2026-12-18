#include "Develop/Units/Error/error.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"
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

int m_is_tracked(void* p);

/* ADDRESS: GOLDTL 0x004e7310 */
void ch_AssertValidCharacterSlot(char* p)
{
	char* inner;

	if (p == 0) {
		return;
	}
	if (!m_is_tracked(p)) {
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
	inner = *(char**) (p + 0x34);
	if (inner == 0) {
		return;
	}
	if (!m_is_tracked(inner)) {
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

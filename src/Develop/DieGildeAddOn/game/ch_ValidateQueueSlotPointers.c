#include "Develop/DieGildeAddOn/game/game_data.h"
int m_is_tracked(int);

/* ADDRESS: GOLDTL 0x004e7340 */
void ch_ValidateQueueSlotPointers(void)
{
	int row;
	char* base;
	int* p;

	for (row = 0; row < 0x7d0; row++) {
		base = ch_ActionQueuePool;
		if (base[row * 0x194 + 9] == 0) {
			continue;
		}
		p = *(int**) (base + row * 0x194 + 0x14);
		if (p == 0) {
			continue;
		}
		if (!m_is_tracked((int) p)) {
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
		p = *(int**) ((char*) p + 0x34);
		if (p == 0) {
			continue;
		}
		if (!m_is_tracked((int) p)) {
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
}

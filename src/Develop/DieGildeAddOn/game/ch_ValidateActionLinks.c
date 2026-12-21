#include "Develop/DieGildeAddOn/game/ch_queue.h"

/* ADDRESS: GOLDTL 0x00405180 */
/* ADDRESS: GOLDDETL 0x00404590 */
/* ADDRESS: GOLDDE 0x00404860 */
void ch_ValidateActionLinks(void* owner, void* action)
{
	void* action_cursor;
	void* neighbor_action;

	if (action != *(void**) ((char*) owner + 0x128)) {
		if (*(int*) ((char*) action + 0x24) == 0) {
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
		neighbor_action = *(void**) ((char*) action + 0x28);
		if (neighbor_action != 0 && *(void**) ((char*) neighbor_action + 0x24) != action) {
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
	action_cursor = *(void**) ((char*) owner + 0x128);
	while (action_cursor != 0) {
		neighbor_action = *(void**) ((char*) action_cursor + 0x28);
		if (neighbor_action != 0 && *(void**) ((char*) neighbor_action + 0x14) != owner) {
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
		action_cursor = *(void**) ((char*) action_cursor + 0x28);
	}
}

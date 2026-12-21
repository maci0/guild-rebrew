#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"

extern pos14_7f4c00 gm_GameTime;
extern D2_ACTION_POPUP_SLOT d2_ActionPopupSlots[16];

int gm_CompareGameTime(pos14_7f4c00* first_time, pos14_7f4c00* second_time);
void he_FreeAction(char*);

/* ADDRESS: GOLDTL 0x005455b0 */
/* ADDRESS: GOLDDETL 0x0052bc60 */
/* ADDRESS: GOLDDE 0x0053d630 */
unsigned int d2_EvictOldestActionPopupSlot(void)
{
	pos14_7f4c00 pos;
	D2_ACTION_POPUP_SLOT* r;
	char* p;
	char* found;
	int foundi;
	int i;

	pos = gm_GameTime;
	found = 0;
	foundi = -1;
	for (i = 0, r = d2_ActionPopupSlots; (int) r < (int) (d2_ActionPopupSlots + 16); r++, i++) {
		if (r->p != 0 && r->h != -1) {
			if (gm_CompareGameTime((pos14_7f4c00*) (r->p + 0x44), &pos) < 0) {
				p = r->p;
				foundi = i;
				pos = *(pos14_7f4c00*) (p + 0x44);
				found = p;
			}
		}
	}
	if (found != 0) {
		d2_CloseActionPopup(found);
		he_FreeAction(found);
		return 0xf;
	}
	if (foundi != -1) {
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
	return foundi;
}

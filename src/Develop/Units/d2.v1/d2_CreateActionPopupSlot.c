/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
/* clang-format on */
extern int d2_ActionPopupCount;
extern D2_ACTION_POPUP_SLOT d2_ActionPopupSlots[16];

int d2_AddElementToWindow(D2_COORD, D2_COORD, int, int);
int d2_LoadForm(D2_COORD, D2_COORD, int);
void d2_CenterForm(int, int);
void d2_SetFormVisibility(int, int);
int d2_SetForm(int, int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x00545670 */
/* ADDRESS: GOLD 0x0053d950 */
/* ADDRESS: GOLDDE 0x0053d6f0 */
/* ADDRESS: GOLDDETL 0x0052bd20 */
int d2_CreateActionPopupSlot(char* e, short a2, short a3, int a4, int a5)
{
	int a;
	int i;
	int v;

	if ((e[0x78] & 8) == 0) {
		*(int*) (e + 0x74) = 0;
		return 1;
	}
	for (i = 0, a = ((int) &d2_ActionPopupSlots + 0x4); a < ((int) &d2_ActionPopupSlots + 0xc4); a += 0xc, i++) {
		if (*(int*) a == -1) {
			goto found_slot;
		}
	}
	goto allocate_slot;
found_slot:
	if (i >= 0x10) {
	allocate_slot:
		i = d2_EvictOldestActionPopupSlot();
	}
	if (i == -1) {
		*(int*) (e + 0x74) = 0;
		return 2;
	}
	if (i > d2_ActionPopupCount) {
		d2_ActionPopupCount = i;
	}
	d2_SetForm(d2_ActionPopupFormId, 0);
	*(int*) (e + 0x74) = (int) &d2_ActionPopupSlots[i];
	*(int*) ((char*) *(int*) (e + 0x74)) = (int) e;
	*(int*) ((char*) *(int*) (e + 0x74) + 4) = d2_AddElementToWindow(i << 5, 0, a5, d2_CurrentWindowId);
	v = *(int*) ((char*) *(int*) (e + 0x74) + 4);
	((D2_GUI_CONTROL*) (d2_Controls))[v].value_058 = 1;
	*(int*) ((char*) *(int*) (e + 0x74) + 8) = d2_LoadForm(a2, a3, a4);
	d2_CenterForm(*(int*) ((char*) *(int*) (e + 0x74) + 8), 3);
	d2_SetFormVisibility(*(int*) ((char*) *(int*) (e + 0x74) + 8), 0);
	if (*(int*) ((char*) *(int*) (e + 0x74) + 4) == -1) {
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
	if (*(int*) ((char*) *(int*) (e + 0x74) + 8) == -1) {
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
	return 0;
}

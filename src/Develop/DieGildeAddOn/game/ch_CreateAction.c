/* clang-format off */
#include "Develop/client_types.h"


#include <stdarg.h>

#include "Develop/DieGildeAddOn/game/ch_action.h"
/* clang-format on */

/* SIZE 0x4c. nargs sits at +0x48, the dword the copy loop indexes. */
typedef struct {
	void (*handler)(CH_ACTION* t);
	unsigned char kind;
	char name[0x43];
	int nargs;
} Entry;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_queue.h"
/* clang-format on */

/* Build a task for kind and copy the trailing stack dwords into its
 * params. i is the copy counter, so i = -1 reuses ecx (or ecx,-1) for
 * the kind 0x33 checks. Those checks are two separate ifs: an else
 * would jump over the second test instead of retesting param. */
/* ADDRESS: GOLDDETL 0x0040b020 */
/* ADDRESS: GOLDDE 0x0040b2f0 */
CH_ACTION* ch_CreateAction(char* e, int kind, ...)
{
	CH_ACTION* t;
	va_list ap;
	int i;

	if (e == 0) {
		return 0;
	}
	if (((Entry*) ch_ActionDefinitions)[kind].handler == 0) {
		kind = 0;
	}
	t = ch_NewAction(e);
	if (t == 0) {
		return 0;
	}
	t->ausfuehren = ((Entry*) ch_ActionDefinitions)[kind].handler;
	t->art = kind;
	t->besitzer = e;
	t->zustand = 0;
	va_start(ap, kind);
	for (i = 0; i < ((Entry*) ch_ActionDefinitions)[(unsigned char) t->art].nargs; i++) {
		(&t->parameter)[i] = va_arg(ap, int);
	}
	va_end(ap);
	t->naechste = 0;
	t->merkmale = 0;
	if (kind == 0x33) {
		i = -1;
		if (t->unbekannt_034 != i && t->unbekannt_038 == i) {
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
		if (t->parameter == 0 && t->unbekannt_034 != i) {
			goto drop;
		}
		if (t->parameter != 0 && t->unbekannt_034 == i) {
			goto drop;
		}
	}
	ch_ValidateActionLinks(e, t);
	if (t->ausfuehren == ch_ExecFinishAnimation) {
		t->parameter = (unsigned char) t->art;
	}
	return t;
drop:
	ch_RemoveQueueEntry((char*) (t));
	return 0;
}

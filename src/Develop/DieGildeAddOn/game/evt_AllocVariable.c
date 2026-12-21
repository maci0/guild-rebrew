/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
/* clang-format on */

#pragma intrinsic(memset)

extern char str_evt_var[8];

/* SIZE 0x30 */
typedef struct EVT_VAR_RECORD {
	int type_word;
	char name[0x20];
	int element_count;
	int f_28;
	void* data;
} EVT_VAR_RECORD;

/* ADDRESS: GOLD 0x00428eb0 */
/* ADDRESS: GOLDTL 0x00427740 */
/* ADDRESS: GOLDDETL 0x004221a0 */
/* ADDRESS: GOLDDE 0x00428eb0 */
int evt_AllocVariable(char* obj, int type, int count)
{
	int size;

	size = 0;
	if (type == 1) {
		size = 4;
	}
	else if (type == 2) {
		size = 1;
	}
	else if (type == 6) {
		size = 0x60;
	}
	else if (type == 7) {
		size = 4;
	}
	else {
#ifdef NOASM
		{
			__declspec(dllimport) void __stdcall DebugBreak(void);

			DebugBreak();
		}
#else
		/* Debugger breakpoint on an unknown variable type; no registers
		 * used. Asm because MSVC 6 has no breakpoint intrinsic. */
		/* clang-format off */
		__asm {
			int 3 ; breakpoint trap
		}
		/* clang-format on */
#endif
	}
	((EVT_VAR_RECORD*) (*(int*) (obj + 0x114) * 0x30 + *(int*) (obj + 0x108)))->type_word =
		(((EVT_VAR_RECORD*) (*(int*) (obj + 0x114) * 0x30 + *(int*) (obj + 0x108)))->type_word ^ type) & 0xf ^
		((EVT_VAR_RECORD*) (*(int*) (obj + 0x114) * 0x30 + *(int*) (obj + 0x108)))->type_word;
	((EVT_VAR_RECORD*) (*(int*) (obj + 0x114) * 0x30 + *(int*) (obj + 0x108)))->data =
		m_alloc(size * count, str_evt_var);
	memset(((EVT_VAR_RECORD*) (*(int*) (obj + 0x114) * 0x30 + *(int*) (obj + 0x108)))->data, 0, size * count);
	((EVT_VAR_RECORD*) (*(int*) (obj + 0x114) * 0x30 + *(int*) (obj + 0x108)))->element_count = count;
	return (*(int*) (obj + 0x114))++ * 0x30 + *(int*) (obj + 0x108);
}

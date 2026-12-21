/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
void d2_RunBeweiseSichtenDialog(void*, void*);
void io_FormatTextBuffer(void*, int, int);

/* ADDRESS: GOLDDETL 0x004e32c0 */
/* ADDRESS: GOLDDE 0x004f50f0 */
int he_HandleBeweiseSichtenRequest(void* entity, void* request)
{
	HE_ACTION_RECORD* p;

	if (*(int*) request != 3 && *(int*) request != 1) {
		return 1;
	}
	if (*((char*) entity + 0x166) == 0xd) {
		return 1;
	}
	p = he_StartHandlungSearch(1, 0, 0x2c);
	while (p != 0) {
		if (p->f_ac.s32 == *(int*) ((char*) entity + 4)) {
			return 1;
		}
		p = he_fn_Handlung();
	}
	if (*(int*) request == 3) {
		d2_RunBeweiseSichtenDialog(entity, request);
		return 2;
	}
	if (*(int*) request == 1 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1d44);
	}
	return 2;
}

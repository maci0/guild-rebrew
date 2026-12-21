/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
void io_FormatTextBuffer(void*, int, ...);

/* ADDRESS: GOLDDETL 0x004e2ac0 */
/* ADDRESS: GOLDDE 0x004f48f0 */
void cut_FormatProzessPunishment(ENTITY_SLOT* entity, int mode, void* output)
{
	int v;
	int n;

	v = gm_CalcPersonWealth(entity->entity_index.u16);
	n = ((float) v * 0.03f);
	switch (mode) {
	case 1:
		io_FormatTextBuffer(output, 0x1538, n);
		break;
	case 3:
		io_FormatTextBuffer(output, 0x153e, 4, n);
		break;
	default:
		io_FormatTextBuffer(output, mode * 3 + 0x1535);
		break;
	}
}

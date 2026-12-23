#include "Develop/DieGildeAddOn/game/he_action.h"
void he_ClearEntityActions(unsigned short*);
void he_CancelEntityActions0x23(unsigned short*);
void gm_PlayerActionCleanupNoop(unsigned short*);
void amt_ClearEntityOffices(unsigned short*);

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
void d2_NoOp(unsigned short*);
#define gm_PlayerActionCleanupNoop d2_NoOp
#endif

/* ADDRESS: GOLDDETL 0x004f1df0 */
/* ADDRESS: GOLDDE 0x00503c20 */
void gm_CleanupPlayerActions(unsigned short* e)
{
	if (e != 0 && *e != 0xffff) {
		((void (*)(int, int, int, int)) he_AssignActionSlot)(0, 0, *e, 0);
		he_ClearEntityActions(e);
		he_CancelEntityActions0x23(e);
		gm_PlayerActionCleanupNoop(e);
		amt_ClearEntityOffices(e);
	}
}

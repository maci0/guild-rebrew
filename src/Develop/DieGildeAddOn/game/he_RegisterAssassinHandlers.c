/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int he_RegisterHandler(int, void (*)(void), void (*)(void));
void he_StartAssassinAction(void);
void he_RunAssassinAction(char* e);
void he_StartAction0x9a(void);

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
#define he_FreeActionEvent154Thunk ((void (*)(void)) he_RunFreeAction)
#elif defined(REBREW_GOLDDETL)
void he_FreeActionHandlerThunk(void);
#define he_FreeActionEvent154Thunk he_FreeActionHandlerThunk
#endif

/* ADDRESS: GOLDDETL 0x0055ca10 */
/* ADDRESS: GOLDDE 0x0056e400 */
int he_RegisterAssassinHandlers(void)
{
	if (he_RegisterHandler(0x99, he_StartAssassinAction, (void (*)(void)) he_RunAssassinAction) ||
		he_RegisterHandler(0x9a, he_StartAction0x9a, he_FreeActionEvent154Thunk) ||
		he_RegisterHandler(0x9b, (void (*)(void)) he_StartAction0x9b, (void (*)(void)) he_RunAction0x9b)) {
		return 1;
	}
	return 0;
}

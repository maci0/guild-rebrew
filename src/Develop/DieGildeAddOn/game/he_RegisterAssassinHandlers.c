/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int he_RegisterHandler(int, void (*)(void), void (*)(void));
void he_StartAssassinAction(void);
void he_RunAssassinAction(char* e);
void he_StartAction0x9a(void);

/* ADDRESS: GOLDDETL 0x0055ca10 */
/* ADDRESS: GOLDDE 0x0056e400 */
int he_RegisterAssassinHandlers(void)
{
	if (he_RegisterHandler(0x99, he_StartAssassinAction, he_RunAssassinAction) ||
		he_RegisterHandler(0x9a, he_StartAction0x9a, he_FreeActionEvent154Thunk) ||
		he_RegisterHandler(0x9b, (void (*)(void)) he_StartAction0x9b, (void (*)(void)) he_RunAction0x9b)) {
		return 1;
	}
	return 0;
}

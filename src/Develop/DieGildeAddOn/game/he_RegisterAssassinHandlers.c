#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


int __cdecl he_RegisterHandler(int, void (__cdecl*)(void), void (__cdecl*)(void));
void __cdecl he_StartAssassinAction(void);
void __cdecl he_RunAssassinAction(void);
void __cdecl he_StartAction0x9a(void);

/* ADDRESS: GOLDDE 0x0055ca10 */
int __cdecl he_RegisterAssassinHandlers(void)
{
	if (he_RegisterHandler(0x99, he_StartAssassinAction, he_RunAssassinAction) || he_RegisterHandler(0x9a, he_StartAction0x9a, he_FreeActionEvent154Thunk) ||
	    he_RegisterHandler(0x9b, he_StartAction0x9b, he_RunAction0x9b)) {
		return 1;
	}
	return 0;
}

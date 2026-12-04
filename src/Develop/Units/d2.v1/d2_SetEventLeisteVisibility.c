#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_ActionPopupSelectedIndex;


void __cdecl d2_SetFormVisibility(int, int);

/* ADDRESS: GOLDDE 0x0052c100 */
void __cdecl d2_SetEventLeisteVisibility(int a1)
{
	if (*&d2_ActionPopupSelectedIndex != -1) {
		d2_SetFormVisibility(*&d2_ActionPopupFormId, a1);
	}
}

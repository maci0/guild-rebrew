

#include "Develop/DieGildeAddOn/game/hp_prod_node.h"
char* __cdecl hp_FindProdSettingNode(int);

/* ADDRESS: GOLDDE 0x005968d0 */
void __cdecl hp_SetProdSettingScale(char* entity, int scaleBits)
{
	char* setting;

	setting = hp_FindProdSettingNode(*(int*) (entity + 1));
	if (setting != 0) {
		((HP_PROD_NODE*) setting)->f_44.s32 = scaleBits;
	}
}

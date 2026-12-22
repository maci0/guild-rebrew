#include "Develop/DieGildeAddOn/game/client_method_registry.h"
extern AM_METHOD am_Methods[];
extern char str_Keine_Methode[14];

/* ADDRESS: GOLDTL 0x004a43e0 */
char* am_GetMethodName(int index)
{
	if (index != 0 && index < 0x49) {
		return (char*) (((int) am_Methods + 0x1) + index * 148);
	}
	return str_Keine_Methode;
}

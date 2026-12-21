/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00424300 */
/* ADDRESS: GOLDDE 0x0042b010 */
void evt_CloseAllScripts(void)
{
	int o;
	char* p;

	for (o = 0; o < 0x64c00; o += 0xc98) {
		p = (char*) (*(int*) ((char*) &evt_ScriptSlots) + o);
		if (*(unsigned char*) p != 0 || *(int*) (p + 0x100) != -1) {
			evt_FreeScript(p);
		}
	}
}

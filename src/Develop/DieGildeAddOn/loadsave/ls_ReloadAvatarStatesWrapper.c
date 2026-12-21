#include "Develop/DieGildeAddOn/loadsave/loadsave.h"

/* ADDRESS: GOLDTL 0x00524b40 */
/* ADDRESS: GOLDDETL 0x0050de10 */
/* ADDRESS: GOLDDE 0x0051fb80 */
int ls_ReloadAvatarStatesWrapper(void* stream)
{
	return ls_LoadAvatarStates(stream);
}

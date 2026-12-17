#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
int ls_LoadAvatarStates(void* stream);

/* ADDRESS: GOLDTL 0x00524b40 */
/* ADDRESS: GOLDDETL 0x0050de10 */
int ls_ReloadAvatarStatesWrapper(void* stream)
{
	return ls_LoadAvatarStates(stream);
}

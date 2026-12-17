#include "Develop/Units/vfs/vfs.h"

/* ADDRESS: GOLDTL 0x00520d80 */
/* ADDRESS: GOLDDETL 0x0050a050 */
int ls_SaveAvatarStatesThunk(int stream)
{
	return ls_SaveAvatarStates(stream);
}

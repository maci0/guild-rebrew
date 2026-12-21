#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
__declspec(dllimport) int __stdcall AIL_startup(void);
__declspec(dllimport) char* __stdcall AIL_last_error(void);

int MSS_auto_cleanup(void);

/* ADDRESS: GOLDDETL 0x00424a10 */
/* ADDRESS: GOLD 0x0042b720 */
/* ADDRESS: GOLDTL 0x0042a080 */
/* ADDRESS: GOLDDE 0x0042b720 */
int msx_InitAIL(void)
{
	int r = 0;

	if (msx_Initialized == 0) {
		MSS_auto_cleanup();
		AIL_startup();
		AIL_last_error();
		msx_Initialized = -1;
	}
	else {
		r = -1;
	}
	return r;
}

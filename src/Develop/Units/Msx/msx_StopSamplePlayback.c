#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
__declspec(dllimport) void __stdcall AIL_resume_sample(int);

/* Inferred name: validates and resumes an allocated sample handle.
 * GOLD IAT slot 0x5eb2f4 is _AIL_resume_sample@4, not _AIL_stop_sample@4
 * (0x5eb2f8 in GOLD is _AIL_start_sample@4; cf. GOLD msx_handle_ops,
 * GOLDTL msx_ResumeSample); name kept, slot corrected to resume. */
/* ADDRESS: GOLD 0x0042bd60 */
/* ADDRESS: GOLDDE 0x0042bd60 */
int msx_ResumeSample(int key)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(key) >= 0) {
			AIL_resume_sample(key);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_RenderSurfaceWidth;
void __cdecl sub_47d950(int, int, int);

/* ADDRESS: GOLD 0x0047ce50 */
void __cdecl d2_BlitClippedRegion(int arg0, int arg1, int arg2, int arg3, char* arg4)
{
	int save;

	if (arg1 < d2_ClipTop) {
		arg3 += arg1 - d2_ClipTop;
		arg1 = 0;
	}
	if (arg1 + arg3 > d2_ClipBottom) {
		arg3 = d2_ClipBottom - arg1 - 1;
	}
	save = d2_RenderSurfaceWidth;
	d2_RenderSurfaceWidth = *(int*) (arg4 + 0x10);
	sub_47d950(*(int*) (arg4 + 0x1c) + 2 * (*(int*) (arg4 + 0x10) * arg1 + arg0), arg2, arg3);
	d2_RenderSurfaceWidth = save;
}

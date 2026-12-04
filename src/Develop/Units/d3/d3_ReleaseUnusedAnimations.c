#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#include "Develop/Units/d3/d3_animation.h"

/* ADDRESS: GOLDDE 0x0042deb0 */
char __cdecl d3_ReleaseUnusedAnimations(int need, int have)
{
	char* p;
	char* best;
	unsigned int bestv;

	if (need < 0) {
		return 0;
	}
	while (have > need) {
		best = 0;
		bestv = (*(unsigned int*)&d3_CurrentTick);
		for (p = g_1042320; p != d3_AnimListSentinel; p = *(char**) (p + 0x160)) {
			if (*(int*) (p + 0x14c) == 0 && *(unsigned int*) (p + 0x158) <= bestv) {
				bestv = *(unsigned int*) (p + 0x158);
				best = p;
			}
		}
		if (best == 0) {
			return 0;
		}
		have -= d3_GetAnimSize(best);
		d3_ReleaseAnim(best, 1);
	}
	return 1;
}

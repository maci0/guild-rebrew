#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_anim.h"
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/d3/d3_object.h"

/* ADDRESS: GOLDDETL 0x0042deb0 */
/* ADDRESS: GOLDDE 0x00434af0 */
char d3_ReleaseUnusedAnimations(int cache_budget, int cached_bytes)
{
	char* animation;
	char* oldest_unused;
	unsigned int oldest_tick;

	if (cache_budget < 0) {
		return 0;
	}
	while (cached_bytes > cache_budget) {
		oldest_unused = 0;
		oldest_tick = (*(unsigned int*) &d3_CurrentTick);
		for (animation = d3_AnimListHead; animation != d3_AnimListSentinel; animation = ((D3_ANIM*) animation)->next) {
			if (((D3_ANIM*) animation)->reference_count == 0 &&
				(unsigned int) ((D3_ANIM*) animation)->last_used_tick <= oldest_tick) {
				oldest_tick = (unsigned int) ((D3_ANIM*) animation)->last_used_tick;
				oldest_unused = animation;
			}
		}
		if (oldest_unused == 0) {
			return 0;
		}
		cached_bytes -= d3_GetAnimSize(oldest_unused);
		d3_ReleaseAnim(oldest_unused, 1);
	}
	return 1;
}

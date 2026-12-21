/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct {
	float speed;
	int ticks;
	int handle;
	char* owner;
	int arg;
} Timer14;
/* SIZE 0x14 */

extern Timer14 d3_ActionTimers[16];

/* ADDRESS: GOLDDETL 0x004bd120 */
/* ADDRESS: GOLDDE 0x004cedc0 */
void d3_ScheduleActionTimer(char* owner, int duration, int arg)
{
	int i;

	for (i = 0; i < 16; i++) {
		if (d3_ActionTimers[i].ticks == 0) {
			d3_ActionTimers[i].ticks = (duration / (*(float*) (owner + 0x1c) * 0.01));
			d3_ActionTimers[i].owner = owner;
			d3_ActionTimers[i].speed = 64.0f;
			d3_ActionTimers[i].arg = arg;
			return;
		}
	}
}

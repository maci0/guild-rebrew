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

void d2_DestroyElement(int);

#ifdef REBREW_GOLD
#define VA_9B4904 ((int) &d3_ActionTimers + 0x4)
#define VA_9B4A44 ((int) &d3_ActionTimers + 0x144)
#else
#define VA_9B4904 ((int) &d3_ActionTimers + 0x4)
#define VA_9B4A44 ((int) &d3_ActionTimers + 0x144)
#endif

#if defined(REBREW_GOLDDETL)
#define ACTION_TIMERS ((int) &d3_ActionTimers + 0x4)
#define ACTION_TIMERS_END ((int) &d3_ActionTimers + 0x144)
#else
#define ACTION_TIMERS VA_9B4904
#define ACTION_TIMERS_END VA_9B4A44
#endif

/* --- d3_ScheduleActionTimer.c --- */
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

/* --- d3_ResetActionTimers.c --- */
/* ADDRESS: GOLD 0x004cef80 */
/* ADDRESS: GOLDTL 0x004cfe00 */
/* ADDRESS: GOLDDETL 0x004bd2e0 */
/* ADDRESS: GOLDDE 0x004cef80 */
void d3_ResetActionTimers(void)
{
	int a;

	for (a = ACTION_TIMERS; a < ACTION_TIMERS_END; a += 0x14) {
		*(int*) (a + 4) = -1;
		*(int*) a = 0;
		*(int*) (a + 8) = 0;
	}
}

/* --- d3_ClearActionTimers.c --- */
/* ADDRESS: GOLDDETL 0x004bd300 */
/* ADDRESS: GOLDDE 0x004cefa0 */
void d3_ClearActionTimers(void)
{
	int i;

	for (i = 0; i < 16; i++) {
		if (d3_ActionTimers[i].handle != -1) {
			d2_DestroyElement(d3_ActionTimers[i].handle);
		}
		d3_ActionTimers[i].handle = -1;
		d3_ActionTimers[i].ticks = 0;
		d3_ActionTimers[i].owner = 0;
	}
}

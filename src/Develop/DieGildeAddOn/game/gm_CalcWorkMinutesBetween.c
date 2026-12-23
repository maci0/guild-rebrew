#include "Develop/client_types.h"

#include <stdlib.h>

/* Work runs from 6:00 to 23:00. */
#define WORK_MINUTE(m) (__min(__max(360.0f, (m)), 1380.0f))

int gm_CompareGameTime(int* first_time, int* second_time);
int sim_SetSyncParams(int* a, int mode, int b, int c);

/* ADDRESS: GOLDTL 0x0050cad0 */
/* ADDRESS: GOLDDETL 0x004f7870 */
/* ADDRESS: GOLDDE 0x005096a0 */
int gm_CalcWorkMinutesBetween(int* startTime, int* endTime)
{
	pos14_7f4c00 cur;
	int cursor_day;
	int minutes;
	int minute;
	int cursor_minute;
	int days;

	if (gm_CompareGameTime(startTime, endTime) > 0) {
		return 0;
	}
	cur = *(pos14_7f4c00*) startTime;
	cursor_day = cur.a;
	days = endTime[0];
	if (cursor_day < days) {
		minute = *(unsigned short*) ((char*) &cur + 4) * 60 + *(int*) ((char*) &cur + 6);
		minute = WORK_MINUTE(minute);
		minutes = 1380.0f - minute;
		cur.a = cursor_day + 1;
		sim_SetSyncParams((int*) &cur, 6, 0, 0);
		cursor_day = cur.a;
	}
	else {
		minutes = 0;
	}
	if (cursor_day < days) {
		days -= cursor_day;
		do {
			minutes += 1020.0f;
		} while (--days);
	}
	minute = *(unsigned short*) ((char*) endTime + 4) * 60 + *(int*) ((char*) endTime + 6);
	minute = WORK_MINUTE(minute);
	cursor_minute = *(unsigned short*) ((char*) &cur + 4) * 60 + *(int*) ((char*) &cur + 6);
	cursor_minute = WORK_MINUTE(cursor_minute);
	return (minutes - cursor_minute) + minute;
}

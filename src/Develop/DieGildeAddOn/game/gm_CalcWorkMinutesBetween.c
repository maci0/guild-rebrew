#include "Develop/client_types.h"

extern float flt_1020_0; /* 1020.0 */
extern float flt_1380_0; /* 1380.0 */
extern float flt_360_0;  /* 360.0 */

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
	int clamped_minute_of_day;
	int cursor_minute_of_day;
	int end_day_or_days_remaining;
	float dayMinutes;
	if (gm_CompareGameTime(startTime, endTime) > 0) {
		return 0;
	}
	cur = *(pos14_7f4c00*) startTime;
	cursor_day = cur.a;
	end_day_or_days_remaining = endTime[0];
	if (cursor_day < end_day_or_days_remaining) {
		dayMinutes = (*(unsigned short*) ((char*) &cur + 4) * 60 + *(int*) ((char*) &cur + 6));
		if (flt_360_0 > dayMinutes) {
			goto clamp1;
		}
		if (dayMinutes < flt_1380_0) {
		clamp1:
			dayMinutes = (flt_360_0 > dayMinutes ? flt_360_0 : dayMinutes);
		}
		else {
			dayMinutes = flt_1380_0;
		}
		clamped_minute_of_day = dayMinutes;
		minutes = (flt_1380_0 - (float) clamped_minute_of_day);
		cur.a = cursor_day + 1;
		sim_SetSyncParams((int*) &cur, 6, 0, 0);
		cursor_day = cur.a;
	}
	else {
		minutes = 0;
	}
	if (cursor_day < end_day_or_days_remaining) {
		end_day_or_days_remaining -= cursor_day;
		do {
			dayMinutes = (float) minutes + flt_1020_0;
			minutes = dayMinutes;
		} while (--end_day_or_days_remaining);
	}
	dayMinutes = (*(unsigned short*) ((char*) endTime + 4) * 60 + *(int*) ((char*) endTime + 6));
	if (flt_360_0 > dayMinutes) {
		goto clamp2;
	}
	if (dayMinutes < flt_1380_0) {
	clamp2:
		dayMinutes = (flt_360_0 > dayMinutes ? flt_360_0 : dayMinutes);
	}
	else {
		dayMinutes = flt_1380_0;
	}
	clamped_minute_of_day = dayMinutes;
	dayMinutes = (*(unsigned short*) ((char*) &cur + 4) * 60 + *(int*) ((char*) &cur + 6));
	if (flt_360_0 > dayMinutes) {
		goto clamp3;
	}
	if (dayMinutes < flt_1380_0) {
	clamp3:
		dayMinutes = (flt_360_0 > dayMinutes ? flt_360_0 : dayMinutes);
	}
	else {
		dayMinutes = flt_1380_0;
	}
	cursor_minute_of_day = dayMinutes;
	return (minutes - cursor_minute_of_day) + clamped_minute_of_day;
}

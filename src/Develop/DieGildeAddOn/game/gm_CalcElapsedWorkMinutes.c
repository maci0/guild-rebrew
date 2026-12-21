#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern float gm_BuildingOpenHours[4];
extern float gm_BuildingCloseHours[4];

#pragma pack(push, 2)
typedef struct {
	int day;
	unsigned short hour;
	int min;
	int sec;
} Time;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
	int f0;
	unsigned short f4;
	int f6;
} TimeKey;
#pragma pack(pop)

#define MAXF(a, b) ((a) > (b) ? (a) : (b))
#define MINF(a, b) ((a) < (b) ? (a) : (b))
#define CLAMPF(v, lo, hi) MINF(MAXF((lo), (v)), (hi))

int gm_GetSeason(int* p);
int gm_GetElapsedMinutes(TimeKey* a, TimeKey* b);
int gm_CompareGameTime(Time* first_time, Time* second_time);

/* Interpolates the sync time between two dated times: the start record's
 * minute-of-day is scaled, the remainder is distributed over the days
 * between the records, and the end record's minute-of-day is scaled too. */
/* ADDRESS: GOLDTL 0x0050c830 */
/* ADDRESS: GOLD 0x00509430 */
/* ADDRESS: GOLDDETL 0x004f75d0 */
/* ADDRESS: GOLDDE 0x00509400 */
int gm_CalcElapsedWorkMinutes(Time* start, Time* end, char* building)
{
	float building_open_hour;
	float building_close_hour;
	double d;
	Time t;
	int idx;
	int cursor_day;
	int end_day;
	int full_days_remaining;
	int elapsed_work_minutes;

	idx = gm_GetSeason((int*) start);
	building_open_hour = gm_BuildingOpenHours[idx];
	building_close_hour = gm_BuildingCloseHours[idx];
	if ((gm_ClientModeFlags & 0x80) != 0) {
		return gm_GetElapsedMinutes((TimeKey*) start, (TimeKey*) end);
	}
	if (building != 0) {
		if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) building].category == 0x1d) {
			return gm_GetElapsedMinutes((TimeKey*) start, (TimeKey*) end);
		}
	}
	if (gm_CompareGameTime(start, end) > 0) {
		return 0;
	}
	t = *start;
	cursor_day = t.day;
	end_day = end->day;
	if (cursor_day < end_day) {
		elapsed_work_minutes =
			(building_close_hour * 60.0f -
			 (float) (int)
				 CLAMPF((float) (t.min + t.hour * 60), building_open_hour * 60.0f, building_close_hour * 60.0f));
		++t.day;
		sim_SetSyncParams((int) &t, (int) building_open_hour, 0, 0);
		cursor_day = t.day;
	}
	else {
		elapsed_work_minutes = 0;
	}
	if (cursor_day < end_day) {
		d = building_close_hour * 60.0f - building_open_hour * 60.0f;
		full_days_remaining = end_day - cursor_day;
		do {
			elapsed_work_minutes = ((double) elapsed_work_minutes + d);
		} while (--full_days_remaining != 0);
	}
	{
		int endMin;
		endMin = end->hour * 60 + end->min;
		idx = (int) CLAMPF((float) endMin, building_open_hour * 60.0f, building_close_hour * 60.0f);
	}
	return elapsed_work_minutes -
		   (int) CLAMPF((float) (t.min + t.hour * 60), building_open_hour * 60.0f, building_close_hour * 60.0f) + idx;
}

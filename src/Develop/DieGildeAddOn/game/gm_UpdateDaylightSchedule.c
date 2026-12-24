extern const int gm_DaylightScheduleTable[][6];

#pragma pack(1)
/* SIZE 0xa */
struct hm_6a2900 {
	int pad;
	char h;
	char m;
	int v;
};
#pragma pack()

/* Start of the six phases of a day; the year's season replaces them. */
struct hm_6a2900 gm_DaylightPhaseSchedule[6] = {
	{0, 4, 0, 14400},
	{0, 6, 0, 21600},
	{0, 12, 0, 43200},
	{0, 16, 0, 57600},
	{0, 18, 0, 64800},
	{0, 19, 0, 68400},
};

int gm_GetSeason(int);

/* ADDRESS: GOLDDETL 0x00513aa0 */
/* ADDRESS: GOLDDE 0x00525a00 */
void gm_UpdateDaylightSchedule(int date)
{
	int season;
	int i;

	season = gm_GetSeason(date);
	for (i = 0; i < 6; i++) {
		gm_DaylightPhaseSchedule[i].h = gm_DaylightScheduleTable[season][i] / 60;
		gm_DaylightPhaseSchedule[i].m = gm_DaylightScheduleTable[season][i] - gm_DaylightPhaseSchedule[i].h * 60;
		gm_DaylightPhaseSchedule[i].v = (gm_DaylightPhaseSchedule[i].h * 60 + gm_DaylightPhaseSchedule[i].m) * 60;
	}
}

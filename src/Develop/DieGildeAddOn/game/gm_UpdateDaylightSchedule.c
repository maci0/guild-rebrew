extern int gm_DaylightScheduleTable[][6];

#pragma pack(1)
/* SIZE 0xa */
struct hm_6a2900 {
	char h;
	char m;
	int v;
	int pad;
};
#pragma pack()

extern struct hm_6a2900 gm_DaylightPhaseSchedule[6];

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

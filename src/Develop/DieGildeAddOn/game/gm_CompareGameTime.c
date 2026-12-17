#pragma pack(push, 2)
typedef struct {
	int day;
	unsigned short hour;
	int minute;
	int second;
} GAME_TIME_COMPARISON;
/* SIZE 0xe */
#pragma pack(pop)

/* ADDRESS: GOLDDETL 0x004ec3f0 */
int gm_CompareGameTime(GAME_TIME_COMPARISON* first_time, GAME_TIME_COMPARISON* second_time)
{
	int first_seconds;
	int second_seconds;

	if (first_time->day < second_time->day) {
		return -1;
	}
	if (first_time->day > second_time->day) {
		return 1;
	}
	first_seconds = (first_time->hour * 60 + first_time->minute) * 60 + first_time->second;
	second_seconds = (second_time->hour * 60 + second_time->minute) * 60 + second_time->second;
	if (first_seconds < second_seconds) {
		return -1;
	}
	return first_seconds > second_seconds;
}

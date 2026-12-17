#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* evt_WaitingScriptTask;
extern char* evt_CurrentScript;

int d3_StartCameraFlight(int duration, int count, ...);

/* Script command: forwards its seven arguments to d3_StartCameraFlight, the first
 * divided by 14; while the script is suspended it re-arms itself. */
/* ADDRESS: GOLDTL 0x0040f720 */
/* ADDRESS: GOLDDETL 0x0040e520 */
/* ADDRESS: GOLD 0x0040e810 */
int NewCameraFlight(
	int* script_duration,
	int* waypoint_name_1,
	int* waypoint_name_2,
	int* waypoint_name_3,
	int* waypoint_name_4,
	int* waypoint_name_5,
	int* waypoint_name_6
)
{
	if (evt_WaitingScriptTask != 0 && *(int (**)())(evt_WaitingScriptTask + 0x44) == (int (*)()) NewCameraFlight) {
		if (d3_CameraAnimating == 0 && d3_ActiveCameraAnimation == 0) {
			return 0;
		}
		*(int (**)())(evt_CurrentScript + 0xc60) = (int (*)()) NewCameraFlight;
		return 0;
	}
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(int (**)())(evt_CurrentScript + 0xc60) = (int (*)()) NewCameraFlight;
	}
	((void (*)(int, int, int, int, int, int, int, int)) d3_StartCameraFlight)(
		*script_duration / 14,
		6,
		*waypoint_name_1,
		*waypoint_name_2,
		*waypoint_name_3,
		*waypoint_name_4,
		*waypoint_name_5,
		*waypoint_name_6
	);
	return 1;
#if defined(REBREW_GOLD)
#undef d3_CameraAnimating
#undef d3_ActiveCameraAnimation
#endif
}

#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* evt_CurrentScript;
int d3_StartCameraFlight(int duration, int count, ...);
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDDETL 0x0040e460 */
/* ADDRESS: GOLDDE 0x0040e750 */
int CameraFlightEnhanced(
	int* script_duration,
	int* waypoint_name_1,
	int* waypoint_name_2,
	int* waypoint_name_3,
	int* waypoint_name_4,
	int* waypoint_name_5,
	int* waypoint_name_6
)
{
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) CameraFlightEnhanced) {
		if (d3_CameraAnimating == 0 && d3_ActiveCameraAnimation == 0) {
			return 0;
		}
		*(void**) (evt_CurrentScript + 0xc60) = (void*) CameraFlightEnhanced;
		return 0;
	}
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) CameraFlightEnhanced;
	}
	if (!((int (*)(int a, int b, int c, int d, int e, int f, int g, int h)) d3_StartCameraFlight)(
			*script_duration / 17,
			6,
			*waypoint_name_1,
			*waypoint_name_2,
			*waypoint_name_3,
			*waypoint_name_4,
			*waypoint_name_5,
			*waypoint_name_6
		)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"CameraFlight(): Could not find one or few dummies"
		);
	}
	return 1;
}

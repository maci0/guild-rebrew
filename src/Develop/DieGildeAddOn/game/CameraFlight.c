extern char* evt_CurrentScript;

int d3_StartCameraFlight(int duration, int count, ...);
void evt_LogScriptError(void*, int, char*);

/* ADDRESS: GOLDDETL 0x0040e400 */
/* ADDRESS: GOLDDE 0x0040e6f0 */
int CameraFlight(int* script_duration, int* waypoint_name_1, int* waypoint_name_2)
{
	if (((int (*)(int, int, int, int))
			 d3_StartCameraFlight)(*script_duration / 17, 2, *waypoint_name_1, *waypoint_name_2) == 0) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"CameraFlight(): Could not find one or few dummies"
		);
	}
	return 1;
}

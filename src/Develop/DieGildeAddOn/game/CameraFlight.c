extern char* evt_CurrentScript;
extern char evt_CameraFlightErrStr[];



int d3_StartCameraFlight(int duration, int count, ...);
void evt_LogScriptError(void*, int, char*);

/* ADDRESS: GOLDDE 0x0040e400 */
int CameraFlight(int* a1, int* a2, int* a3)
{
	if (((int (*)(int, int, int, int)) d3_StartCameraFlight)(*a1 / 17, 2, *a2, *a3) == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), evt_CameraFlightErrStr);
	}
	return 1;
}

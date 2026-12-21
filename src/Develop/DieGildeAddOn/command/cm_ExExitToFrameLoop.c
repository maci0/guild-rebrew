/* cm_ExExitToFrameLoop -- exits to the client frame loop; if(result) *result=1; return 0. */

void main_RunGameLoop(int skipBuildingInit);
int main_ExitToFrameHandler(int);

/* ADDRESS: GOLD 0x004c8990 */
/* ADDRESS: GOLDDE 0x004c8990 */
int cm_ExExitToFrameLoop(int unused, char* result)
{
	(void) unused;
	main_ExitToFrameHandler((int) main_RunGameLoop);
	if (result != 0) {
		*result = 1;
	}
	return 0;
}

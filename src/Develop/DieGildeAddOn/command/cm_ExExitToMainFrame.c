void main_RunGameLoop(int skipBuildingInit);

void main_ExitToFrameHandler(int);

/* ADDRESS: GOLDTL 0x004c9530 */
/* ADDRESS: GOLDDETL 0x004b6d10 */
int cm_ExExitToMainFrame(int unused, char* out)
{
	main_ExitToFrameHandler((int) main_RunGameLoop);
	if (out != 0) {
		*out = 1;
	}
	return 0;
}

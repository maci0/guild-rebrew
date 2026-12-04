void main_RunGameLoop();


void main_ExitToFrameHandler(int);

/* ADDRESS: GOLDDE 0x004b6d10 */
int cm_ExExitToMainFrame(int a1, char* p)
{
	main_ExitToFrameHandler((int) main_RunGameLoop);
	if (p != 0) {
		*p = 1;
	}
	return 0;
}

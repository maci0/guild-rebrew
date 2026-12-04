


int atexit(void (*)(void));
void msx_ShutdownMilesAtexit(void);

/* ADDRESS: GOLDDE 0x005cb2d0 */
int msx_RegisterAILShutdown(void)
{
	atexit(msx_ShutdownMilesAtexit);
	return 0;
}

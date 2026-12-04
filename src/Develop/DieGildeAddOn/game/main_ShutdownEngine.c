extern char g_7e246c[];
extern char g_774974[];
void main_ShutdownGameModules(void);
void main_ShutdownSubsystems(void);
void main_ShutdownClientSubsystems(void);
void main_DestroyGameWindow(void);
void main_SetScreensaverActive(int v);

/* ADDRESS: GOLDTL 0x00538220 */
/* ADDRESS: GOLDDE 0x0051faf0 */
void main_ShutdownEngine(void)
{
	main_ShutdownGameModules();
	main_ShutdownSubsystems();
	main_ShutdownClientSubsystems();
	main_DestroyGameWindow();
	if (*(int*) &g_7e246c != 0)
		return;
	if (*(int*) &g_774974 == 0)
		return;
	main_SetScreensaverActive(1);
}

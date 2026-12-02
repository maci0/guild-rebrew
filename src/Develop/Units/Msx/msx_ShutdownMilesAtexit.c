extern void __cdecl AIL_shutdown(void);

/* ADDRESS: GOLDTL 0x005eaae0 */
/* ADDRESS: GOLDDE 0x005cb2e0 */
void __cdecl msx_ShutdownMilesAtexit(void)
{
	AIL_shutdown();
}

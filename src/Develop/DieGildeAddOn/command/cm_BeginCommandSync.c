extern int cm_CommandTick;
extern int cm_CommandSyncStart;

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004c3b30 */
void __cdecl cm_BeginCommandSync(void)
{
    cm_CommandSyncStart = cm_CommandTick + 1;
}
#else
#if defined(REBREW_GOLDDE)
#define COMMAND_SYNC_START 0xfad3dc
#define COMMAND_TICK 0xfad328
#else
#define COMMAND_SYNC_START 0x100581c
#define COMMAND_TICK 0x1005768
#endif

/* ADDRESS: GOLDTL 0x004c44a0 */
/* ADDRESS: GOLDDE 0x004b1eb0 */
void __cdecl cm_BeginCommandSync(void)
{
	*(int*) COMMAND_SYNC_START = *(int*) COMMAND_TICK + 1;
}
#endif

extern unsigned int cm_CommandTick;
unsigned int cm_CommandSyncEnd;

#if defined(REBREW_GOLD) || defined(REBREW_SERVERDE)
/* ADDRESS: GOLD 0x004c3b40 */
void cm_EndCommandSync(void)
{
    cm_CommandSyncEnd = cm_CommandTick + 1;
}
#else
#if defined(REBREW_GOLDDE)
#define COMMAND_SYNC_END 0xa94dc4
#define COMMAND_TICK 0xfad328
#else
#define COMMAND_SYNC_END 0xaed204
#define COMMAND_TICK 0x1005768
#endif

/* ADDRESS: GOLDTL 0x004c44b0 */
/* ADDRESS: GOLDDE 0x004b1ec0 */
void cm_EndCommandSync(void)
{
	*(int*) COMMAND_SYNC_END = *(int*) COMMAND_TICK + 1;
}
#endif

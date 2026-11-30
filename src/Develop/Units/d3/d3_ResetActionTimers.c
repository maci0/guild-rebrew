#if defined(REBREW_GOLDDE)
#define ACTION_TIMERS 0x95c684
#define ACTION_TIMERS_END 0x95c7c4
#else
#define ACTION_TIMERS 0x9b4904
#define ACTION_TIMERS_END 0x9b4a44
#endif

/* ADDRESS: GOLDTL 0x004cfe00 */
/* ADDRESS: GOLDDE 0x004bd2e0 */
void __cdecl d3_ResetActionTimers(void)
{
	int a;

	for (a = ACTION_TIMERS; a < ACTION_TIMERS_END; a += 0x14) {
		*(int*) (a + 4) = -1;
		*(int*) a = 0;
		*(int*) (a + 8) = 0;
	}
}

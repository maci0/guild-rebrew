extern char d3_ActionTimers[];
#ifdef REBREW_GOLD
#define VA_9B4904 ((int) &d3_ActionTimers + 0x4)
#define VA_9B4A44 ((int) &d3_ActionTimers + 0x144)
#else
#define VA_9B4904 ((int) &d3_ActionTimers + 0x4)
#define VA_9B4A44 ((int) &d3_ActionTimers + 0x144)
#endif

#if defined(REBREW_GOLDDETL)
#define ACTION_TIMERS ((int) &d3_ActionTimers + 0x4)
#define ACTION_TIMERS_END ((int) &d3_ActionTimers + 0x144)
#else
#define ACTION_TIMERS VA_9B4904
#define ACTION_TIMERS_END VA_9B4A44
#endif

/* ADDRESS: GOLD 0x004cef80 */
/* ADDRESS: GOLDTL 0x004cfe00 */
/* ADDRESS: GOLDDETL 0x004bd2e0 */
/* ADDRESS: GOLDDE 0x004cef80 */
void d3_ResetActionTimers(void)
{
	int a;

	for (a = ACTION_TIMERS; a < ACTION_TIMERS_END; a += 0x14) {
		*(int*) (a + 4) = -1;
		*(int*) a = 0;
		*(int*) (a + 8) = 0;
	}
}

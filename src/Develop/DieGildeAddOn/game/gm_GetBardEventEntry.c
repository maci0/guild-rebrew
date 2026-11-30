#if defined(REBREW_GOLD)
#define BARD_EVENTS_VA 0x5ed1e8
#else
#define BARD_EVENTS_VA 0x664480
#endif

/* Return the selected bard-event record, or zero for an invalid index. */

/* ADDRESS: GOLDTL 0x004ac300 */
/* ADDRESS: GOLDDE 0x0049a640 */
int __cdecl gm_GetBardEventEntry(int a)
{
	unsigned short i;
	i = (unsigned short) a;
	if (i >= 0x33) {
		return 0;
	}
	return BARD_EVENTS_VA + (int) i * 0x30;
}

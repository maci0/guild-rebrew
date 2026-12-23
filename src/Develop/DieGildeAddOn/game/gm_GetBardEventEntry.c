extern char gm_BardEventEntries[];
#if defined(REBREW_GOLD)
#define BARD_EVENTS_VA ((int) gm_BardEventEntries)
#elif defined(REBREW_GOLDDETL)
/* German twin GOLDDETL 0x49a640 adds the relocated table address 0x617370 where the English twin adds 0x664480
   (D18). As a plain number divisible by 0x30 the compiler would fold it into the multiplication, so it is a symbol. */
extern char gm_BardEventEntries[];
#define BARD_EVENTS_VA ((int) gm_BardEventEntries)
#else
#define BARD_EVENTS_VA ((int) gm_BardEventEntries)
#endif

/* Return the selected bard-event record, or zero for an invalid index. */

/* gm_GetBardEventEntry: if((unsigned short)a < 0x33) return VA_664480 + (a&0xffff)*0x30; return 0. */

/* ADDRESS: GOLD 0x004ac1e0 */
/* ADDRESS: GOLDTL 0x004ac300 */
/* ADDRESS: GOLDDETL 0x0049a640 */
/* ADDRESS: GOLDDE 0x004ac1e0 */
int gm_GetBardEventEntry(int a)
{
	unsigned short i;
	i = a;
	if (i >= 0x33) {
		return 0;
	}
	return BARD_EVENTS_VA + (int) i * 0x30;
}

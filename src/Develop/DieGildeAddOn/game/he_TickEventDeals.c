/* For each 0xa4-strided deal record: decrement its countdown byte and clear the dword 4 bytes
 * before it when the countdown reaches zero. */

#if defined(REBREW_GOLD)
#define DEALS_FIRST 0x74e1e4
#define DEALS_END 0x7585e4
#elif defined(REBREW_GOLDDETL)
#define DEALS_FIRST 0x77a3a4
#define DEALS_END 0x7847a4
#else
#define DEALS_FIRST 0x7d2024
#define DEALS_END 0x7dc424
#endif

/* ADDRESS: GOLD 0x0053f100 */
/* ADDRESS: GOLDTL 0x00546ed0 */
/* ADDRESS: GOLDDETL 0x0052d4c0 */
/* ADDRESS: GOLDDE 0x0053eea0 */
void he_TickEventDeals(void)
{
	int p;
	for (p = DEALS_FIRST; p < DEALS_END; p += 0xa4) {
		if (--*(char*) p == 0) {
			*(int*) (p - 4) = 0;
		}
	}
}


// fcn_0053f100 — for each 0xa4-strided byte: if(--*p==0) *(p-4)=0.

#if defined(REBREW_GOLDDE)
#define DEALS_FIRST 0x77a3a4
#define DEALS_END 0x7847a4
#else
#define DEALS_FIRST 0x7d2024
#define DEALS_END 0x7dc424
#endif

/* ADDRESS: GOLDTL 0x00546ed0 */
/* ADDRESS: GOLDDE 0x0052d4c0 */
void __cdecl he_TickEventDeals(void)
{
	int p;
	for (p = DEALS_FIRST; p < DEALS_END; p += 0xa4) {
		if (--*(char*) p == 0) {
			*(int*) (p - 4) = 0;
		}
	}
}

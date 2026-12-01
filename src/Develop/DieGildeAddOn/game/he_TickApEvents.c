#ifdef REBREW_GOLD
#define VA_7DCAE0 0x758ca0
#define VA_7E1AE0 0x75dca0
#else
#define VA_7DCAE0 0x7dcae0
#define VA_7E1AE0 0x7e1ae0
#endif


/* ADDRESS: GOLD 0x0053f1b0 */
/* ADDRESS: GOLDTL 0x00546f80 */
/* ADDRESS: GOLDDE 0x0052d570 */
void __cdecl he_TickApEvents(void)
{
	int a;
	signed char* p;

	for (a = VA_7DCAE0; a < VA_7E1AE0; a += 0x50) {
		p = (signed char*) a;
		*p = (signed char) (*p - 1);
		if (*p <= 0) {
			*(int*) (a + 8) = 0;
			*(int*) (a + 0xc) = 0;
			*(char*) (a + 0x10) = 0;
		}
	}
}

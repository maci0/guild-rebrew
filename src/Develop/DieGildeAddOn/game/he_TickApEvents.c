#if defined(REBREW_GOLDDE)
#define AP_EVENT_TABLE_VA 0x784e60
#elif defined(REBREW_GOLD)
#define AP_EVENT_TABLE_VA 0x758ca0
#else
#define AP_EVENT_TABLE_VA 0x7dcae0
#endif


/* ADDRESS: GOLD 0x0053f1b0 */
/* ADDRESS: GOLDTL 0x00546f80 */
/* ADDRESS: GOLDDE 0x0052d570 */
void __cdecl he_TickApEvents(void)
{
	int a;
	signed char* p;

	for (a = AP_EVENT_TABLE_VA; a < AP_EVENT_TABLE_VA + 0x5000; a += 0x50) {
		p = (signed char*) a;
		*p = (signed char) (*p - 1);
		if (*p <= 0) {
			*(int*) (a + 8) = 0;
			*(int*) (a + 0xc) = 0;
			*(char*) (a + 0x10) = 0;
		}
	}
}

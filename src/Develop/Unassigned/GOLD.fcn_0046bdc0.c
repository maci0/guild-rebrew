extern void * g_00f8f080;
/* ADDRESS: GOLD 0x0046bdc0 */
// fcn_0046bdc0: [0xf8f080 + a*0x2ec + 0x88] = b.

void __cdecl d2_SetElementScrollLimit(int a, volatile int b)
{
	*(int*) (*(char**) &g_00f8f080 + a * 0x2ec + 0x88) = b;
}

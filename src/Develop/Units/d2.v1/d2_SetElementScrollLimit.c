extern struct GuiEnt* d2_Controls;
/* ADDRESS: GOLD 0x0046bdc0 */
/* d2_SetElementScrollLimit: [0xf8f080 + a*0x2ec + 0x88] = b. */

/* ADDRESS: GOLDDE 0x0046bdd0 */
void d2_SetElementScrollLimit(int a, volatile int b)
{
	*(int*) (*(char**) &d2_Controls + a * 0x2ec + 0x88) = b;
}

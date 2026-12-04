extern unsigned int g_6b5de8;


void d3_RemoveDisplayAdapter(int);

/* ADDRESS: GOLDDE 0x00417fe0 */
void d3_ClearDisplayAdapterList(void)
{
	while (*&g_6b5de8 > 0) {
		d3_RemoveDisplayAdapter(0);
	}
}

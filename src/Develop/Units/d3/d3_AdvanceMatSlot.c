
/* d3_ParseMatDone -- increments dword at (param2)+8. */

/* ADDRESS: GOLDTL 0x0044d8d0 */
void d3_AdvanceMatSlot(void* unused, void* a)
{
	(void) unused;
	(*(int*) ((char*) a + 8))++;
}


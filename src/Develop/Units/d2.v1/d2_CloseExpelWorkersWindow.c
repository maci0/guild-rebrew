
/* d2_CloseExpelWorkersWindow -- d2_FreeWindowSlot([0x62dda0]); [0x62dda0] = -1. */

int d2_FreeWindowSlot(int);

void d2_CloseExpelWorkersWindow(void)
{
	d2_FreeWindowSlot(*(int*) 0x62dda0);
	*(int*) 0x62dda0 = 0xffffffff;
}

/* d2_CloseExpelWorkersWindow -- d2_FreeWindowSlot([0x62dda0]); [0x62dda0] = -1. */

extern int d2_CardGameFormId;

int d2_FreeWindowSlot(int);

void d2_CloseExpelWorkersWindow(void)
{
	d2_FreeWindowSlot(d2_CardGameFormId);
	d2_CardGameFormId = -1;
}

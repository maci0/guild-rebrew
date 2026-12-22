/* d2_CloseExpelWorkersWindow -- d2_DestroyForm([0x62dda0]); [0x62dda0] = -1. */

extern int d2_CardGameFormId;

int d2_DestroyForm(int);

/* ADDRESS: GOLDDE 0x005da010 */
void d2_CloseExpelWorkersWindow(void)
{
	d2_DestroyForm(d2_CardGameFormId);
	d2_CardGameFormId = -1;
}

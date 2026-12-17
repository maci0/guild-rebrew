/* gm_UpdateAllTitles -- for(i=0;i<0x300;i++) gm_AdvanceTitle(i). */

void gm_AdvanceTitle(unsigned int);

/* ADDRESS: GOLDDETL 0x004e2ee0 */
void gm_UpdateAllTitles(void)
{
	int i;
	for (i = 0; i < 0x300; i++) {
		gm_AdvanceTitle(i);
	}
}

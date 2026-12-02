


// gm_UpdateAllTitles — for(i=0;i<0x300;i++) gm_CheckWealthRankMilestone(i).

int __cdecl gm_CheckWealthRankMilestone(int);

/* ADDRESS: GOLDDE 0x004e2ee0 */
void __cdecl gm_UpdateAllTitles(void)
{
	int i;
	for (i = 0; i < 0x300; i++) {
		gm_CheckWealthRankMilestone(i);
	}
}


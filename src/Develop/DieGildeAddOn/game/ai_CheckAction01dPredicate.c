


short gm_RandomMod(int);

/* ADDRESS: GOLDDE 0x00497060 */
int ai_CheckAction01dPredicate(void)
{
	return gm_RandomMod(4) == 0;
}

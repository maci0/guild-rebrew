short gm_RandomMod(int);

/* ADDRESS: GOLDDETL 0x00497060 */
/* ADDRESS: GOLDDE 0x004a8bf0 */
int ai_CheckAction01dPredicate(void)
{
	return gm_RandomMod(4) == 0;
}

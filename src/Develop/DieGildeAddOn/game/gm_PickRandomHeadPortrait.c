int gm_RandomMod(int);

/* ADDRESS: GOLD 0x004adf20 */
/* ADDRESS: GOLDTL 0x004ae060 */
/* ADDRESS: GOLDDE 0x004adf20 */
int gm_PickRandomHeadPortrait(void)
{
	return (gm_RandomMod(2) & 0xffff) + 0x639;
}

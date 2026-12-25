/* ADDRESS: GOLDTL 0x005435d0 */
/* ADDRESS: GOLDDETL 0x005be140 */
int CheckGameDisc(void)
{
	return 1;
}

#if defined(REBREW_GOLDDETL)
int d3_HandleEventNone(void)
{
	return 1;
}
#endif

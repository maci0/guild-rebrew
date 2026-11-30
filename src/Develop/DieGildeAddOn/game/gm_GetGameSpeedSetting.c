/* ADDRESS: GOLDTL 0x004c48f0 */
int __cdecl gm_GetGameSpeedSetting(void)
{
#if defined(REBREW_GOLD)
	return *(int*) 0x60bd64;
#else
	return *(int*) 0x68a9cc;
#endif
}

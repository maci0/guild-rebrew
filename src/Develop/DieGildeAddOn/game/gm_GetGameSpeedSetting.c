extern char cm_GameSpeedSetting[];
/* ADDRESS: GOLDTL 0x004c48f0 */
int gm_GetGameSpeedSetting(void)
{
#if defined(REBREW_GOLD)
	return *(int*) cm_GameSpeedSetting;
#else
	return *(int*) cm_GameSpeedSetting;
#endif
}

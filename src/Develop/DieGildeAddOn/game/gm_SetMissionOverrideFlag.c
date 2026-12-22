extern int gm_MissionCheckTriggerFlag;
/* ADDRESS: GOLDTL 0x004b3b30 */
void gm_SetMissionOverrideFlag(void)
{
	gm_MissionCheckTriggerFlag = 1;
}

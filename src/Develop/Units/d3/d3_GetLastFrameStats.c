extern int d3_LastFramePolyCount;
extern int d3_LastSceneAuxStat;
extern int d3_LastSceneStat;
/* ADDRESS: GOLDTL 0x00438a50 */
int d3_GetLastFramePolyCount(void)
{
	return d3_LastFramePolyCount;
}

/* ADDRESS: GOLDTL 0x00438a60 */
int d3_GetLastSceneAuxiliaryStatistic(void)
{
	return d3_LastSceneAuxStat;
}

/* ADDRESS: GOLDTL 0x00438a70 */
int d3_GetLastSceneStatistic(void)
{
	return d3_LastSceneStat;
}

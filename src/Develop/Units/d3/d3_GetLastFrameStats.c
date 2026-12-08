/* ADDRESS: GOLDTL 0x00438a50 */
int d3_GetLastFramePolyCount(void)
{
	return *(int *) 0x6b8040;
}

/* ADDRESS: GOLDTL 0x00438a60 */
int d3_GetLastSceneAuxiliaryStatistic(void)
{
	return *(int *) 0x6b8038;
}

/* ADDRESS: GOLDTL 0x00438a70 */
int d3_GetLastSceneStatistic(void)
{
	return *(int *) 0x6b803c;
}

extern int d3_LobbySceneState;
/* ADDRESS: GOLDTL 0x004ce1c0 */
/* ADDRESS: GOLD 0x004cd600 */
/* ADDRESS: GOLDDE 0x004cd600 */
/* ADDRESS: GOLDDETL 0x004bb960 */
void* d3_GetSceneState(void)
{
	return (void*) &d3_LobbySceneState;
}

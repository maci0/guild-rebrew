extern char* evt_CurrentScript;

/* ADDRESS: GOLD 0x00428d00 */
/* ADDRESS: GOLDTL 0x00427590 */
/* ADDRESS: GOLDDETL 0x00421ff0 */
/* ADDRESS: GOLDDE 0x00428d00 */
void evt_ClearScriptFlowState(void)
{
	*(int*) (evt_CurrentScript + 0xc84) = 0;
}

extern char* evt_CurrentScript;

/* ADDRESS: GOLDTL 0x00427580 */
/* ADDRESS: GOLDDETL 0x00421fe0 */
/* ADDRESS: GOLDDE 0x00428cf0 */
void evt_SetScriptFlowState2(void)
{
	*(int*) (evt_CurrentScript + 0xc84) = 2;
}

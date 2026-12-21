extern char* evt_CurrentScript;

/* ADDRESS: GOLDDETL 0x00421fd0 */
/* ADDRESS: GOLDDE 0x00428ce0 */
void evt_SetScriptFlowState1(void)
{
	*(int*) (evt_CurrentScript + 0xc84) = 1;
}

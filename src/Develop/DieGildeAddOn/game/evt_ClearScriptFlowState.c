extern char* evt_CurrentScript;


/* ADDRESS: GOLD 0x00428d00 */
/* ADDRESS: GOLDTL 0x00427590 */
/* ADDRESS: GOLDDE 0x00421ff0 */
void __cdecl evt_ClearScriptFlowState(void)
{
    *(int*) (evt_CurrentScript + 0xc84) = 0;
}




extern char* evt_CurrentScript;

/* ADDRESS: GOLDDE 0x00421fd0 */
void __cdecl evt_SetScriptFlowState1(void)
{
    *(int*) (evt_CurrentScript + 0xc84) = 1;
}

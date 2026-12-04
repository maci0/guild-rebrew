

extern char * evt_CurrentScript;
/* ADDRESS: GOLDTL 0x00427580 */
/* ADDRESS: GOLDDE 0x00421fe0 */
void __cdecl evt_SetScriptFlowState2(void)
{
    *(int*) (evt_CurrentScript + 0xc84) = 2;
}

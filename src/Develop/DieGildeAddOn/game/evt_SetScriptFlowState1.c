

extern int g_006b7e98; /* 0x006b7e98 */
extern char * evt_CurrentScript;


/* ADDRESS: GOLDDE 0x00421fd0 */
void __cdecl evt_SetScriptFlowState1(void)
{
    *(int*) (evt_CurrentScript + 0xc84) = 1;
}

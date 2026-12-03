extern int g_006332b8; 
extern char * evt_CurrentScript;

/* 0x006332b8 */

/* ADDRESS: GOLD 0x00428ce0 */
void __cdecl evt_SetScriptFlowFlag1(void)
{
    *(int*) (evt_CurrentScript + 0xc84) = 1;
}

/* 0x006332b8 */

/* ADDRESS: GOLD 0x00428cf0 */
void __cdecl evt_SetScriptFlowFlag2(void)
{
    *(int*) (evt_CurrentScript + 0xc84) = 2;
}

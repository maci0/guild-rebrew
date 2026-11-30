

extern int g_006b7e98; /* 0x006b7e98 */

#if defined(REBREW_GOLDDE)
#define SCRIPT_CONTEXT 0x6611b8
#else
#define SCRIPT_CONTEXT 0x006b7e98
#endif

/* ADDRESS: GOLDDE 0x00421fd0 */
void __cdecl evt_SetScriptFlowState1(void)
{
    *(int*) (*(char**) SCRIPT_CONTEXT + 0xc84) = 1;
}

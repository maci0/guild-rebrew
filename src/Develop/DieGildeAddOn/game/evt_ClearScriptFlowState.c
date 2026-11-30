#if defined(REBREW_GOLDDE)
#define SCRIPT_CONTEXT 0x6611b8
#else
#define SCRIPT_CONTEXT 0x006b7e98
#endif

/* ADDRESS: GOLDTL 0x00427590 */
/* ADDRESS: GOLDDE 0x00421ff0 */
void __cdecl evt_ClearScriptFlowState(void)
{
    *(int*) (*(char**) SCRIPT_CONTEXT + 0xc84) = 0;
}


#if defined(REBREW_GOLDDE)
#define SCRIPT_CONTEXT 0x6611b8
#else
#define SCRIPT_CONTEXT 0x006b7e98
#endif

/* ADDRESS: GOLDTL 0x00427580 */
/* ADDRESS: GOLDDE 0x00421fe0 */
void __cdecl evt_SetScriptFlowState2(void)
{
    *(int*) (*(char**) SCRIPT_CONTEXT + 0xc84) = 2;
}

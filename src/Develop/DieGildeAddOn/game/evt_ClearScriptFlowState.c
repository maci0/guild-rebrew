#ifdef REBREW_GOLD
#define VA_6B7E98 0x6332b8
#else
#define VA_6B7E98 0x6b7e98
#endif

#if defined(REBREW_GOLDDE)
#define SCRIPT_CONTEXT 0x6611b8
#else
#define SCRIPT_CONTEXT VA_6B7E98
#endif

/* ADDRESS: GOLD 0x00428d00 */
/* ADDRESS: GOLDTL 0x00427590 */
/* ADDRESS: GOLDDE 0x00421ff0 */
void __cdecl evt_ClearScriptFlowState(void)
{
    *(int*) (*(char**) SCRIPT_CONTEXT + 0xc84) = 0;
}

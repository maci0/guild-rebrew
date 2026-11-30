/* Import forwarder: jmp dword ptr [TIMER_HIGHEST_DELAY_SLOT].  Not a C body; the pointer call
 * in a void wrapper is the only C form that emits the bare indirect jump. */
#if defined(REBREW_GOLDDE)
#define TIMER_HIGHEST_DELAY_SLOT 0x615388
#else
#define TIMER_HIGHEST_DELAY_SLOT 0x662444
#endif

/* ADDRESS: GOLDTL 0x0042b2e0 */
/* ADDRESS: GOLDDE 0x00425690 */
void __cdecl msx_GetTimerHighestDelay(void)
{
    (*(void (__stdcall **)(void)) TIMER_HIGHEST_DELAY_SLOT)();
}

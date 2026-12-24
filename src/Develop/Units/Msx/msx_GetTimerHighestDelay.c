/* Import forwarder: a void wrapper around a void call is the C form that emits the bare indirect jump. */
__declspec(dllimport) void __stdcall AIL_get_timer_highest_delay(void);

/* ADDRESS: GOLDTL 0x0042b2e0 */
/* ADDRESS: GOLDDETL 0x00425690 */
void msx_GetTimerHighestDelay(void)
{
	AIL_get_timer_highest_delay();
}

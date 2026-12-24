#if defined(REBREW_GOLD)
/* The linker kept one copy of the functions that only return 1. */
int ai_PrivilegeAction33AlwaysAllowed(void);
#define d3_HandleEventNone ai_PrivilegeAction33AlwaysAllowed
#elif defined(REBREW_GOLDDETL)
int CheckGameDisc(void);
#define d3_HandleEventNone CheckGameDisc
#else
int d3_HandleEventNone(void);
#endif

/* ADDRESS: GOLDTL 0x0043b4f0 */
/* ADDRESS: GOLDDETL 0x004342a0 */
/* ADDRESS: GOLD 0x0043e6b0 */
/* ADDRESS: GOLDDE 0x0043e6b0 */
int d3_GetEventNoneHandler(void)
{
	return (int) d3_HandleEventNone;
}

/* ADDRESS: GOLDTL 0x0067a590 */
/* ADDRESS: GOLDDETL 0x00625170 */
/* ADDRESS: GOLD 0x005fb920 */
/* ADDRESS: GOLDDE 0x005fb920 */
int d3e_EventHandlerResolver = (int) d3_GetEventNoneHandler;

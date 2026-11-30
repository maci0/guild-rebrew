#if defined(REBREW_GOLDDE)
#define FADE_DURATION 0x622f80
#else
#define FADE_DURATION 0x678168
#endif

/* ADDRESS: GOLDTL 0x00420200 */
/* ADDRESS: GOLDDE 0x0041d160 */
void __cdecl msx_SetFadeDuration(int v)
{
	*(int*) FADE_DURATION = v;
}

#if defined(REBREW_GOLDDE)
#define FLAG_PAIR 0x661624
#else
#define FLAG_PAIR 0x6b8304
#endif

/* ADDRESS: GOLDTL 0x0043bc00 */
/* ADDRESS: GOLDDE 0x00434990 */
void __cdecl d3_SetFloorRenderFlags(char a, char b)
{
	*(char*) FLAG_PAIR = a;
	*(char*) (FLAG_PAIR + 1) = b;
}

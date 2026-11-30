#if defined(REBREW_GOLDDE)
#define FLAG_PAIR 0x661624
#else
#define FLAG_PAIR 0x6b8304
#endif

/* ADDRESS: GOLDTL 0x0043bbf0 */
/* ADDRESS: GOLDDE 0x00434980 */
void __cdecl d3_SetFloorMipmapping(unsigned char v)
{
	*(unsigned char*) FLAG_PAIR = v;
}

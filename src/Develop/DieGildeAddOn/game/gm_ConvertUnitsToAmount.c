#if defined(REBREW_GOLDDE)
#define GM_UNIT_DESC_BASE 0x810154
#define GM_UNIT_RATE_BASE 0x643b3c
#elif defined(REBREW_GOLD)
#define GM_UNIT_DESC_BASE 0x7e3f94
#define GM_UNIT_RATE_BASE 0x61a88c
#else
#define GM_UNIT_DESC_BASE 0x8680b4
#define GM_UNIT_RATE_BASE 0x6995bc
#endif

/* ADDRESS: GOLDTL 0x0050b750 */
/* ADDRESS: GOLDDE 0x004f67c0 */
/* ADDRESS: GOLD 0x005085f0 */
int __cdecl gm_ConvertUnitsToAmount(int value, int index)
{
	unsigned short e;

	index &= 0xff;
	e = *(unsigned short*) (GM_UNIT_DESC_BASE + index * 756);
	return *(int*) (GM_UNIT_RATE_BASE + e * 4) * value;
}

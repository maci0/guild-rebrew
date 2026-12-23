extern char gm_TownTable[];
extern char gm_CharacterStatRecords[];
#if defined(REBREW_GOLDDETL)
#define GM_UNIT_DESC_BASE ((int) gm_TownTable + 0x54)
#elif defined(REBREW_GOLD)
#define GM_UNIT_DESC_BASE ((int) gm_TownTable + 0x54)
#else
#define GM_UNIT_DESC_BASE ((int) &gm_TownTable + 0x54)
#endif

/* ADDRESS: GOLDTL 0x0050b750 */
/* ADDRESS: GOLDDETL 0x004f67c0 */
/* ADDRESS: GOLD 0x005085f0 */
/* ADDRESS: GOLDDE 0x005085f0 */
int gm_ConvertUnitsToAmount(int value, int index)
{
	unsigned short e;

	index &= 0xff;
	e = *(unsigned short*) (GM_UNIT_DESC_BASE + index * 756);
	return *(int*) (((int) gm_CharacterStatRecords + 0x224) + e * 4) * value;
}

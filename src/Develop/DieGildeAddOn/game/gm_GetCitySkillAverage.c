#if defined(REBREW_GOLDDE)
#define GM_CITY_SKILL_AVERAGES 0x947620
#elif defined(REBREW_GOLD)
#define GM_CITY_SKILL_AVERAGES 0x91b460
#else
#define GM_CITY_SKILL_AVERAGES 0x99f580
#endif

/* ADDRESS: GOLD 0x004f97a0 */
/* ADDRESS: GOLDTL 0x004fbd20 */
/* ADDRESS: GOLDDE 0x004e7970 */
unsigned char __cdecl gm_GetCitySkillAverage(int index)
{
	if (index >= 5) {
		return 0x7e;
	}
	return *(unsigned char*) (GM_CITY_SKILL_AVERAGES + index);
}

#if defined(REBREW_GOLD)
#define SPECIAL_OFFICE_HOLDER 0x6f0720
#define SPECIAL_OFFICE_IDS 0x5edb78
#elif defined(REBREW_GOLDDE)
#define SPECIAL_OFFICE_HOLDER 0x71bbf0
#define SPECIAL_OFFICE_IDS 0x617d00
#else
#define SPECIAL_OFFICE_HOLDER 0x7728d0
#define SPECIAL_OFFICE_IDS 0x664e10
#endif

// fcn_004ad190 — if((unsigned)[0x7728d0]<3) return [0x664e10 + h*4]; return 0.

/* ADDRESS: GOLDTL 0x004ad2b0 */
/* ADDRESS: GOLDDE 0x0049b5f0 */
int __cdecl amt_GetSpecialOfficeId(void)
{
	unsigned int h;
	h = *(unsigned int*) SPECIAL_OFFICE_HOLDER;
	if (h >= 3) {
		return 0;
	}
	return *(int*) (SPECIAL_OFFICE_IDS + h * 4);
}

extern int amt_SelectedSpecialOfficeIdx;
#ifdef REBREW_GOLD
#define VA_664E10 0x5edb78
#define VA_7728D0 ((int) &amt_SelectedSpecialOfficeIdx)
#else
#define VA_664E10 0x664e10
#define VA_7728D0 ((int) &amt_SelectedSpecialOfficeIdx)
#endif

#if defined(REBREW_GOLD)
#define SPECIAL_OFFICE_HOLDER ((int) &amt_SelectedSpecialOfficeIdx)
#define SPECIAL_OFFICE_IDS 0x5edb78
#elif defined(REBREW_GOLDDETL)
#define SPECIAL_OFFICE_HOLDER ((int) &amt_SelectedSpecialOfficeIdx)
#define SPECIAL_OFFICE_IDS 0x617d00
#else
#define SPECIAL_OFFICE_HOLDER VA_7728D0
#define SPECIAL_OFFICE_IDS VA_664E10
#endif

/* amt_GetSpecialOfficeId: if((unsigned)[VA_7728D0]<3) return [VA_664E10 + h*4]; return 0. */

/* ADDRESS: GOLD 0x004ad190 */
/* ADDRESS: GOLDTL 0x004ad2b0 */
/* ADDRESS: GOLDDETL 0x0049b5f0 */
/* ADDRESS: GOLDDE 0x004ad190 */
int amt_GetSpecialOfficeId(void)
{
	unsigned int h;
	h = *(unsigned int*) SPECIAL_OFFICE_HOLDER;
	if (h >= 3) {
		return 0;
	}
	return *(int*) (SPECIAL_OFFICE_IDS + h * 4);
}

extern int amt_SelectedSpecialOfficeIdx; /* 0x006f0720 */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004ad1b0 */
/* ADDRESS: GOLDDE 0x004ad1b0 */
void amt_SetSpecialOfficeIndex(int value)
{
	amt_SelectedSpecialOfficeIdx = value;
}
#else
#if defined(REBREW_GOLDDETL)
#define SPECIAL_OFFICE_INDEX ((int) &amt_SelectedSpecialOfficeIdx)
#else
#define SPECIAL_OFFICE_INDEX ((int) &amt_SelectedSpecialOfficeIdx)
#endif

/* ADDRESS: GOLDTL 0x004ad2d0 */
/* ADDRESS: GOLDDETL 0x0049b610 */
void amt_SetSpecialOfficeIndex(int index)
{
	*(int*) SPECIAL_OFFICE_INDEX = index;
}
#endif

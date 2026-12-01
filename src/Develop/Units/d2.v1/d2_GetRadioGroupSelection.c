#ifdef REBREW_GOLD
#define VA_102CBC8 0xfa5aa8
#else
#define VA_102CBC8 0x102cbc8
#endif


// fcn_0046c690 — table entry at VA_102CBC8 + arg*140.

/* ADDRESS: GOLD 0x0046c690 */
/* ADDRESS: GOLDTL 0x00469610 */
/* ADDRESS: GOLDDE 0x0045cf30 */
int __cdecl d2_GetRadioGroupSelection(int a)
{
	return *(int*) ((char*) VA_102CBC8 + a * 140);
}

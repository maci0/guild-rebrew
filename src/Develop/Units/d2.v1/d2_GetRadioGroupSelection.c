#if defined(REBREW_GOLD)
#define RADIO_GROUP_SELECTION_VA 0xfa5aa8
#elif defined(REBREW_GOLDDE)
#define RADIO_GROUP_SELECTION_VA 0xfd2028
#else
#define RADIO_GROUP_SELECTION_VA 0x102cbc8
#endif

// d2_GetRadioGroupSelection: table entry at VA_102CBC8 + arg*140.

/* ADDRESS: GOLD 0x0046c690 */
/* ADDRESS: GOLDTL 0x00469610 */
/* ADDRESS: GOLDDE 0x0045cf30 */
int __cdecl d2_GetRadioGroupSelection(int a)
{
	return *(int*) ((char*) RADIO_GROUP_SELECTION_VA + a * 140);
}

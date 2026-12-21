/* d2_GetRadioGroupSelection: table entry at VA_102CBC8 + arg*140. */

extern int d2_RadioGroupItems[1];
/* ADDRESS: GOLD 0x0046c690 */
/* ADDRESS: GOLDTL 0x00469610 */
/* ADDRESS: GOLDDETL 0x0045cf30 */
/* ADDRESS: GOLDDE 0x0046c6a0 */
int d2_GetRadioGroupSelection(int a)
{
	return *(int*) ((char*) d2_RadioGroupItems + a * 140);
}

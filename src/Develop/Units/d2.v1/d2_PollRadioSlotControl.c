void d2_GetControlValue(int);

/* ADDRESS: GOLD 0x004bdc90 */
/* ADDRESS: GOLDTL 0x004be520 */
/* ADDRESS: GOLDDETL 0x004ac0a0 */
/* ADDRESS: GOLDDE 0x004bdc90 */
void d2_PollRadioSlotControl(int* p)
{
	d2_GetControlValue(*p);
}

/* ADDRESS: GOLD 0x004ef770 */
/* ADDRESS: GOLDTL 0x004f1850 */
/* ADDRESS: GOLDDETL 0x004dd940 */
/* ADDRESS: GOLDDE 0x004ef770 */
int gm_IsSlotEntryValid(int a1, char* slot_entry)
{
	return *(int*) (slot_entry + 4) != -1;
}

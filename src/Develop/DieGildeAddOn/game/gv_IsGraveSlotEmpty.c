/* ADDRESS: GOLD 0x004ef760 */
/* ADDRESS: GOLDDE 0x004ef760 */
int gv_IsGraveSlotEmpty(void* a0, void* grave_slot)
{
	return *(int*) ((char*) grave_slot + 4) == -1;
}

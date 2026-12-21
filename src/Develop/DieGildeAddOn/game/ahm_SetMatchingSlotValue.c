/* ADDRESS: GOLDTL 0x004eeb10 */
/* ADDRESS: GOLDDETL 0x004daee0 */
/* ADDRESS: GOLDDE 0x004ecd10 */
int ahm_SetMatchingSlotValue(int* incoming_value, char* matching_slots)
{
	int slot_index;

	for (slot_index = 0; slot_index < 6; slot_index++) {
		if (*(int*) (matching_slots + 0xc + slot_index * 8) == incoming_value[2]) {
			*(int*) (matching_slots + 0x10 + slot_index * 8) = incoming_value[4];
			return 1;
		}
	}
	return 0;
}

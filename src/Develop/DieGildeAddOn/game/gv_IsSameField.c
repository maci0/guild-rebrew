/* ADDRESS: GOLD 0x004ef710 */
/* ADDRESS: GOLDDE 0x004ef710 */
int gv_MatchEntityGraveyardSlot(void* entity_record, void* grave_slot)
{
	unsigned short entity_slot_index;

	entity_slot_index = *(unsigned short*) ((char*) entity_record + 0x50);
	if (*(unsigned short*) ((char*) grave_slot + 8) == entity_slot_index && entity_slot_index != 0x7fff) {
		return 1;
	}
	return 0;
}

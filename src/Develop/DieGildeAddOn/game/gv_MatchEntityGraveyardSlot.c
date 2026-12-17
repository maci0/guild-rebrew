/* ADDRESS: GOLDTL 0x004f17f0 */
/* ADDRESS: GOLDDETL 0x004dd8e0 */
int gv_MatchEntityGraveyardSlot(char* entity_record, char* grave_slot)
{
	unsigned short entity_slot_index;

	entity_slot_index = *(unsigned short*) (entity_record + 0x50);
	if (*(unsigned short*) (grave_slot + 8) == entity_slot_index && entity_slot_index != 0x7fff) {
		return 1;
	}
	return 0;
}

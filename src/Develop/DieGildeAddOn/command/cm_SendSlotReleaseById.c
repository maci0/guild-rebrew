/* cm_SendSlotReleaseById -- pass an 8-byte tagged pair plus the argument to a helper. */

int cm_RequestSlot170Command(int* values);

/* ADDRESS: GOLDTL 0x004f0930 */
int cm_SendSlotReleaseById(int slot_id)
{
	int pair[2];

	pair[0] = 0x6454436e;
	pair[1] = slot_id;
	return cm_RequestSlot170Command(pair);
}

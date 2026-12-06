
/* gm_ReplacePlayerCardSlot -- gm_ReplaceCardSlot(*0xf83654 + 4, arg). */

int gm_ReplaceCardSlot(int, int);

void gm_ReplacePlayerCardSlot(int slotIdx)
{
	gm_ReplaceCardSlot(*(int*) 0xf83654 + 4, slotIdx);
}

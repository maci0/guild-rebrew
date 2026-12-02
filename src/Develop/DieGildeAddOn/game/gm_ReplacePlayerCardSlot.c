
// gm_ReplacePlayerCardSlot — gm_ReplaceCardSlot(*0xf83654 + 4, arg).

int __cdecl gm_ReplaceCardSlot(int, int);

void __cdecl gm_ReplacePlayerCardSlot(int slotIdx)
{
	gm_ReplaceCardSlot(*(int*) 0xf83654 + 4, slotIdx);
}

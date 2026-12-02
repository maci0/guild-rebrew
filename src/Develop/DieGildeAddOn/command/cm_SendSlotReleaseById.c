/* cm_SendSlotReleaseById — pass an 8-byte tagged pair plus the argument to a helper. */

int __cdecl cm_RequestSlot170Command(void*);

/* ADDRESS: GOLDTL 0x004f0930 */
int __cdecl cm_SendSlotReleaseById(int a1)
{
	int pair[2];

	pair[0] = 0x6454436e;
	pair[1] = a1;
	return cm_RequestSlot170Command(pair);
}

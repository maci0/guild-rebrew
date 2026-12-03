extern char d2_RadioSlots[];
void __cdecl fcn_004bf360(int*);

/* ADDRESS: GOLD 0x004bf3b0 */
void __cdecl d2_UpdateActiveSlotImages(void)
{
	int p;
	for (p = (int) d2_RadioSlots; p < ((int) d2_RadioSlots + 0x40); p += 8) {
		if (*(int*) p != -1)
			fcn_004bf360((int*) p);
	}
}

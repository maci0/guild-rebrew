extern char gm_EntitySlotTable[];
/* ADDRESS: GOLDTL 0x004f5bb0 */
void gm_ClearPlayerEntityViewMask(int mask)
{
	int cursor;

	for (cursor = ((int) gm_EntitySlotTable + 0x1e8); cursor < ((int) gm_EntitySlotTable + 0x655e8); cursor += 0x21c) {
		if (*(char*) (cursor - 0x1e6) == 6 || *(char*) (cursor - 0x1e6) == 7) {
			*(int*) cursor &= ~mask;
		}
	}
}

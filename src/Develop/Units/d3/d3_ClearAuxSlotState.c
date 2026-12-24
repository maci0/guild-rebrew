#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x0045cdf0 */
/* ADDRESS: GOLDDE 0x0045ce00 */
void d3_ClearAuxSlotState(char* object)
{
	int offset;

	if (object[0x211] & 4) {
		if (*(int*) (object + 0x1ec) != 0) {
			for (offset = 0; offset < 0x200; offset += 0x80) {
				if (*(int*) (*(char**) (object + 0x1ec) + offset + 0x754) != 0) {
					*(int*) (*(char**) (object + 0x1ec) + offset + 0x76c) = 0;
					*(int*) (*(char**) (object + 0x1ec) + offset + 0x770) = 0;
					*(int*) (*(char**) (object + 0x1ec) + offset + 0x774) = 0;
				}
			}
		}
	}
}
#else
/* ADDRESS: GOLDTL 0x00456df0 */
/* ADDRESS: GOLDDETL 0x0044c5b0 */
void d3_ClearAuxSlotState(char* a)
{
	int i;

	if ((a[0x215] & 1) != 0 && *(char**) (a + 0x1ec) != 0) {
		for (i = 0; i < 4; i++) {
			if (*(int*) (*(char**) (a + 0x1ec) + i * 0x9c + 0x1384) != 0) {
				*(int*) (*(char**) (a + 0x1ec) + i * 0x9c + 0x13a0) = 0;
				*(int*) (*(char**) (a + 0x1ec) + i * 0x9c + 0x13a4) = 0;
				*(int*) (*(char**) (a + 0x1ec) + i * 0x9c + 0x13a8) = 0;
			}
		}
	}
}
#endif

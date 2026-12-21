/* d2_ClearHudWinSlots -- for slots: if(*p!=-1){ d2_CloseWindow(*p); *p=-1; }. */

int d2_CloseWindow(int);

/* ADDRESS: GOLDDE 0x004cec00 */
void d2_ClearHudWinSlots(void)
{
	int p;
	for (p = 0x935d20; p < 0x935da0; p += 4) {
		if (*(int*) p != -1) {
			d2_CloseWindow(*(int*) p);
			*(int*) p = 0xffffffff;
		}
	}
}

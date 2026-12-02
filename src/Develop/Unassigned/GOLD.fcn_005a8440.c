void __cdecl d2_FreeWindowSlot(int);
void __cdecl d2_DestroyGuiElement(int);

/* ADDRESS: GOLD 0x005a8440 */
void __cdecl d2_DestroyControlPanel(int obj)
{
	int *p;
	int n;

	*(int *)0x6ed930 = *(int *)(obj + 0x27a8);
	d2_FreeWindowSlot(*(int *)obj);
	p = (int *)(obj + 0x18dc);
	for (n = 0x300; n != 0; n--) {
		if (*p != -1) {
			d2_DestroyGuiElement(*p);
			*p = -1;
		}
		p++;
	}
	*(int *)obj = -1;
}

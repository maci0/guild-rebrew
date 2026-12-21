int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, int text, int windowId);
void d2_SetElementWidth(int element, int breite);
extern struct GuiEnt* d2_Controls;
/* ADDRESS: GOLD 0x005d7090 */
/* ADDRESS: GOLDDE 0x005d6f40 */
int d2_AddDialogChoiceButton(int a, int b, int c)
{
	int r;
	int off;

	r = d2_AddWindowTextButton(0x20, a * 46 + 10, 0xbf, b, c);
	off = r * 187 * 4;
	*(int*) ((char*) *(int*) &d2_Controls + off + 0x5c) = 1;
	d2_SetElementWidth(r, 0x12c);
	return r;
}

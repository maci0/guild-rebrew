#ifdef REBREW_GOLD
int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, int text, int windowId);
void d2_SetElementWidth(int element, int breite);
extern struct GuiEnt* d2_Controls;
/* ADDRESS: GOLD 0x005d7090 */
/* ADDRESS: GOLDDE 0x005d6f40 */
int d2_AddMenuOptionButton(int a, int b, int c)
{
	int r;
	int off;

	r = d2_AddWindowTextButton(0x20, a * 46 + 10, 0xbf, b, c);
	off = r * 187 * 4;
	*(int*) ((char*) *(int*) &d2_Controls + off + 0x5c) = 1;
	d2_SetElementWidth(r, 0x12c);
	return r;
}
#else
extern char d2_Controls[];

int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, int text, int windowId);
void d2_SetElementWidth(int, int);

/* ADDRESS: GOLDDETL 0x005c5060 */
int d2_AddMenuOptionButton(int menu_option_index, int text_resource_id, int window_id)
{
	int control_index;

	control_index = d2_AddWindowTextButton(0x20, menu_option_index * 46 + 10, 0xbf, text_resource_id, window_id);
	*(int*) (*(char**) &d2_Controls + control_index * 0x2f4 + 0x6c) = 1;
	d2_SetElementWidth(control_index, 300);
	return control_index;
}
#endif

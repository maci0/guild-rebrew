int d2_CreateGuiElement(short, short, int);

/* ADDRESS: GOLDDE 0x0046cd80 */
int d2_CreateElementAt(short x, short y, int type)
{
	return d2_CreateGuiElement(x, y, type);
}

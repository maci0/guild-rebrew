int d2_BlitShape(int x, int y, int surface, char* sprite);
/* ADDRESS: GOLD 0x0047cad0 */
/* ADDRESS: GOLDDE 0x0047cae0 */
int d2_DrawShapeFrameHighlighted(int a, int b, int c, char* p, unsigned char index)
{
	char* entry;
	unsigned char saved;
	if ((unsigned short) index > *(unsigned short*) (p + 0x2a)) {
		return 0;
	}
	entry = p + *(int*) (p + 0x45 + index * 4);
	saved = entry[0xd];
	entry[0xd] = 3;
	d2_BlitShape(a, b, c, p + *(int*) (p + 0x45 + index * 4));
	entry[0xd] = saved;
	return 1;
}

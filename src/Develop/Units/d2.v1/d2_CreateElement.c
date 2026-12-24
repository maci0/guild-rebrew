#ifdef REBREW_GOLD
int d2_CreateGuiElement(short, short, int);

/* ADDRESS: GOLDDE 0x0046cd80 */
int d2_CreateElement(short x, short y, int type)
{
	return d2_CreateGuiElement(x, y, type);
}
#else
int d2_CreateElementCore(int x, int y, int resourceId);

/* ADDRESS: GOLDTL 0x00469c30 */
/* ADDRESS: GOLDDETL 0x0045d550 */
int d2_CreateElement(int x, int y, int resourceId)
{
	return d2_CreateElementCore(x, y, resourceId);
}
#endif

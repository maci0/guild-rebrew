int d2_CreateElementCore(int x, int y, int resourceId);

/* ADDRESS: GOLDTL 0x00469c30 */
/* ADDRESS: GOLDDETL 0x0045d550 */
int d2_CreateElement(int x, int y, int resourceId)
{
	return d2_CreateElementCore(x, y, resourceId);
}

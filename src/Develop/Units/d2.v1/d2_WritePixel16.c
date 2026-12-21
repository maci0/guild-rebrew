/* ADDRESS: GOLD 0x00479b50 */
/* ADDRESS: GOLDTL 0x00476c70 */
/* ADDRESS: GOLDDE 0x00479b60 */
int d2_WritePixel16(int x, int y, short value, char* surface)
{
	((short*) *(int*) (surface + 0x1c))[x + y * *(int*) (surface + 0x10)] = value;
	return 1;
}

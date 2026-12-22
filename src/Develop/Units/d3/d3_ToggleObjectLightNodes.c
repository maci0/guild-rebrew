void d3_InvalidateSubTreeFlags(int, int);
void d3_FreeObjectLightNodes(int, int);

extern volatile int gm_GameTicks;
/* ADDRESS: GOLD 0x0043e110 */
/* ADDRESS: GOLDDE 0x0043e110 */
unsigned char d3_ToggleObjectHighlightCallback(int obj, unsigned char flag)
{
	if (flag != 0) {
		if (*(int*) (obj + 0x218) == 5 && *(unsigned char*) obj == 0x72) {
			*(int*) (obj + 0x218) = 6;
			*(int*) (obj + 0x40) = gm_GameTicks;
			d3_InvalidateSubTreeFlags(obj, 0);
			return 1;
		}
	}
	else if (*(int*) (obj + 0x218) == 6) {
		*(int*) (obj + 0x218) = 5;
		d3_FreeObjectLightNodes(obj, 0);
		d3_InvalidateSubTreeFlags(obj, 0);
	}
	return 1;
}

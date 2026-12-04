void __cdecl d3_InvalidateSubTreeFlags(int, int);
void __cdecl d3_FreeObjectLightNodes(int, int);

extern int gm_GameTicks;
/* ADDRESS: GOLD 0x0043e110 */
unsigned char __cdecl d3_ToggleObjectLightNodes(int obj, unsigned char flag)
{
	if (flag != 0) {
		if (*(int *)(obj + 0x218) == 5 && *(unsigned char *)obj == 0x72) {
			*(int *)(obj + 0x218) = 6;
			*(int *)(obj + 0x40) = gm_GameTicks;
			d3_InvalidateSubTreeFlags(obj, 0);
			return 1;
		}
	} else if (*(int *)(obj + 0x218) == 6) {
		*(int *)(obj + 0x218) = 5;
		d3_FreeObjectLightNodes(obj, 0);
		d3_InvalidateSubTreeFlags(obj, 0);
	}
	return 1;
}

/* SIZE 0x14 */
typedef struct D3_WATER_TYPE_RUN {
	int a;
	int y;
	int first_x;
	int last_x;
	unsigned char water_type;
} D3_WATER_TYPE_RUN;

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00446910 */
/* ADDRESS: GOLDDE 0x00446910 */
int d3_GetFloorWaterType(int* floor, int x, int y)
{
	D3_WATER_TYPE_RUN* water_run;

	if (x > 0 && y > 0 && x < floor[0] && y < floor[0]) {
		water_run = *(D3_WATER_TYPE_RUN**) ((char*) floor + 0x114 + ((y / floor[1]) * 8 + x / floor[1]) * 0x64);
		if (water_run != 0) {
			for (; water_run != 0 && water_run->y >= 0; water_run++) {
				if (y == water_run->y && x >= water_run->first_x && x <= water_run->last_x) {
					return water_run->water_type;
				}
			}
		}
	}
	return -1;
}
#else
/* ADDRESS: GOLDTL 0x00441f10 */
/* ADDRESS: GOLDDETL 0x0043a890 */
int d3_GetFloorWaterType(int* floor, int x, int y)
{
	D3_WATER_TYPE_RUN* water_run;

	if (x > 0 && y > 0 && x < floor[0] && y < floor[0]) {
		water_run = *(D3_WATER_TYPE_RUN**) ((char*) floor + 0x258 + ((y / floor[1]) * 8 + x / floor[1]) * 0x1f4);
		if (water_run != 0) {
			for (; water_run != 0 && water_run->y >= 0; water_run++) {
				if (y == water_run->y && x >= water_run->first_x && x <= water_run->last_x) {
					return water_run->water_type;
				}
			}
		}
	}
	return -1;
}
#endif

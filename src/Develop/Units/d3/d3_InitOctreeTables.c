extern unsigned short d3_OctreeMortonR[256];
extern unsigned short d3_OctreeMortonG[256];
extern unsigned short d3_OctreeMortonB[256];
extern int d3_OctreeSqDistCenter[];
extern unsigned int* d3_OctreeSqDiffTable;

/* ADDRESS: GOLDTL 0x0041bdc0 */
/* ADDRESS: GOLDDETL 0x00419a60 */
/* ADDRESS: GOLDDE 0x004207c0 */
void d3_InitOctreeTables(void)
{
	int i;

	for (i = 0; i < 0x100; i++) {
		d3_OctreeMortonR[i] =
			((((((((i & 0x80) << 2) | (i & 0x40)) << 2) | (i & 0x20)) * 4 | (i & 0x10)) * 2) | ((i >> 1) & 4));
		d3_OctreeMortonG[i] =
			(((i >> 2) & 2) | (((((i & 0x80) << 2) | (i & 0x40)) << 2) | (i & 0x20)) * 4 | (i & 0x10));
		d3_OctreeMortonB[i] =
			(((i >> 3) & 1) | (((((i & 0x80) << 2) | (i & 0x40)) << 2) | (i & 0x20)) * 2 | ((i >> 1) & 8));
	}
	for (i = -0xff; i <= 0xff; i++) {
		d3_OctreeSqDistCenter[i] = i * i;
	}
	(*(int**) &d3_OctreeSqDiffTable) = d3_OctreeSqDistCenter;
}

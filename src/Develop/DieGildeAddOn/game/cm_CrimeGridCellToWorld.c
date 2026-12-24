extern char tp_ch_PathGrid[];

unsigned short gm_RandomMod(int);
void d3_GridPointToWorld(char*, int, int, int);

/* ADDRESS: GOLD 0x004f86a0 */
/* ADDRESS: GOLDTL 0x004faa90 */
/* ADDRESS: GOLDDETL 0x004e6870 */
/* ADDRESS: GOLDDE 0x004f86a0 */
void cm_CrimeGridCellToWorld(int x, int y, int c)
{
	char* g;
	int d;
	int a;
	int b;

	g = *(char**) tp_ch_PathGrid;
	d = *(int*) (g + 0x20) / 8;
	a = gm_RandomMod(d) + d * x;
	b = gm_RandomMod(d) + d * y;
	d3_GridPointToWorld(g, a, b, c);
}

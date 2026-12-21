extern unsigned char g_633450;
extern int d3_SoftwareVertexCount;
extern int g_fc2dcc;
extern int g_fc7b60;
extern int g_fc2dc4;
extern int g_fe75b0;
extern int g_fc2dc8;
extern int g_fc2de0;

void d3_RadixSortRenderEntries(int count, int short_keys);
void d3_RenderSortedTrianglesHW(void);
void d3_RenderSortedTrianglesSW(void);
/* ADDRESS: GOLD 0x0043b600 */
/* ADDRESS: GOLDDE 0x0043b600 */
void d3_FlushRenderQueues(void)
{
	unsigned char flag = g_633450;

	d3_SoftwareVertexCount = 0;
	if (flag != 0) {
		d3_RadixSortRenderEntries(g_fc2dcc, 1);
		d3_RenderSortedTrianglesHW();
	}
	else {
		d3_RadixSortRenderEntries(g_fc2dcc, 0);
		d3_RenderSortedTrianglesSW();
	}
	g_fc2dcc = 0;
	g_fc7b60 = 0;
	g_fc2dc4 = 0;
	g_fe75b0 = 0;
	g_fc2dc8 = g_fc2de0;
}

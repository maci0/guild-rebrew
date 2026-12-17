extern int g_5fed5c;
extern int g_5fed60;
extern int g_63120c;
extern int g_6ed9a4[];
extern int g_6f0458;
extern int g_6f045c;
extern int g_fb9060;
extern int g_fb9064;
extern int g_fb9068;
extern int g_fb906c;
typedef struct DirtyRectGold {
	int x;
	int y;
	int w;
	int h;
} DirtyRectGold;
extern DirtyRectGold *g_6ed994[];
/* ADDRESS: GOLD 0x00468ea0 */
void d2_AddDirtyRect(int x, int y, int w, int h)
{
	int idx;
	int i;
	int hh;
	int bottom;
	int right;

	idx = g_63120c;
	i = g_6ed9a4[idx];
	if (i < 0x300) {
		if (x > g_5fed5c) {
			x = g_5fed5c;
		}
		if (x & 1) {
			x--;
			w = (w + 2) & ~1;
		}
		bottom = y + h;
		if (bottom > g_5fed60) {
			hh = g_5fed60 - y;
		} else {
			hh = h;
		}
		right = x + w;
		if (right > g_5fed5c) {
			w = g_5fed5c - x;
		}
		if (y < g_6f045c) {
			y = g_6f045c;
		}
		if (x < g_6f0458) {
			x = g_6f0458;
		}
		if (w > 0 && hh > 0 && (y <= g_fb9064 || y + hh >= g_fb906c || x <= g_fb9060 || x + w >= g_fb9068)) {
			g_6ed994[idx][i].x = x;
			g_6ed994[idx][i].y = y;
			g_6ed994[idx][i].w = w;
			g_6ed994[idx][i].h = hh;
			g_6ed9a4[idx]++;
		}
	}
}


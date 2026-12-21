/* Inferred name: d2_FlushDirtyRects -- blits queued dirty rectangles for the
 * active software buffer from back surface (0x6ed92c) to front surface
 * (g_77250c, 0x6ed924) via d2_BlitSurfaceToSurface (0x479470), then resets the
 * dirty-rect count at ((int*)0x6ed9a4)[*(int*)0x63120c]. */
typedef struct D2_DIRTY_RECT {
	int x;
	int y;
	int w;
	int h;
} D2_DIRTY_RECT;

extern int d2_ScreenSurface;
extern int g_63120c;
extern int g_6ed9a4[];
extern D2_DIRTY_RECT* g_6ed994[];
extern void* d2_GoldUiDrawingSurface;
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);

/* ADDRESS: GOLD 0x00468e20 */
/* ADDRESS: GOLDDE 0x00468e30 */
void d2_FlushDirtyRects(void)
{
	int count;
	int i;
	D2_DIRTY_RECT* r;

	count = g_6ed9a4[g_63120c];
	for (i = 0; i < count; i++) {
		r = &g_6ed994[g_63120c][i];
		d2_BlitSurfaceToSurface(r->x, r->y, r->w, r->h, d2_GoldUiDrawingSurface, r->x, r->y, (void*) d2_ScreenSurface);
	}
	g_6ed9a4[g_63120c] = 0;
}

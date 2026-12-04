/* Inferred name: d2_FlushDirtyRects — blits queued dirty rectangles for the
 * active software buffer from back surface (0x6ed92c) to front surface
 * (g_77250c, 0x6ed924) via d2_BlitSurfaceToSurface (0x479470), then resets the
 * dirty-rect count at ((int*)0x6ed9a4)[*(int*)0x63120c]. */
typedef struct D2_DIRTY_RECT {
	int x;
	int y;
	int w;
	int h;
} D2_DIRTY_RECT;

extern void* d2_ScreenSurface;
void __cdecl d2_BlitSurfaceToSurface(int sx, int sy, int sw, int sh, void* src, int dx, int dy, void* dst);

/* ADDRESS: GOLD 0x00468e20 */
void __cdecl d2_FlushDirtyRects(void)
{
	int count;
	int i;
	D2_DIRTY_RECT* r;

	count = ((int*) 0x6ed9a4)[*(int*) 0x63120c];
	for (i = 0; i < count; i++) {
		r = &(((D2_DIRTY_RECT**) 0x6ed994)[*(int*) 0x63120c])[i];
		d2_BlitSurfaceToSurface(r->x, r->y, r->w, r->h, *(void**) 0x6ed92c, r->x, r->y, d2_ScreenSurface);
	}
	((int*) 0x6ed9a4)[*(int*) 0x63120c] = 0;
}

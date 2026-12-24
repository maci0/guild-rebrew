extern int d2_ClipRight;
extern int d2_ClipBottom;
extern int g_6f045c;
extern int g_6f0458;
extern void* d2_DirtyRects;
/* ADDRESS: GOLD 0x00468fa0 */
/* ADDRESS: GOLDDE 0x00468fb0 */
void d2_QueueDirtyRect(int x, int y, int w, int h, char* obj)
{
	int i;

	if (*(int*) (obj + 0x190) == 0 || *(int*) (obj + 0x1a8) == 0) {
		return;
	}
	if (x > d2_ClipRight) {
		x = d2_ClipRight;
	}
	if (x & 1) {
		x--;
		w = (w + 2) & ~1;
	}
	if (y + h > d2_ClipBottom) {
		h = d2_ClipBottom - y;
	}
	if (x + w > d2_ClipRight) {
		w = d2_ClipRight - x;
	}
	if (y < g_6f045c) {
		y = g_6f045c;
	}
	if (x < g_6f0458) {
		x = g_6f0458;
	}
	if (w < 0) {
		w = 1;
	}
	if (h < 0) {
		h = 1;
	}
	i = 0;
	while (*(int*) ((char*) d2_DirtyRects + i * 0x14 + 8) != 0) {
		if (i >= 0x300) {
			return;
		}
		i++;
	}
	if (i >= 0x300) {
		return;
	}
	*(int*) ((char*) d2_DirtyRects + i * 0x14) = x;
	*(int*) ((char*) d2_DirtyRects + i * 0x14 + 4) = y;
	*(int*) ((char*) d2_DirtyRects + i * 0x14 + 0xc) = w;
	*(int*) ((char*) d2_DirtyRects + i * 0x14 + 0x10) = h;
	*(int*) ((char*) d2_DirtyRects + i * 0x14 + 8) = (int) obj;
}

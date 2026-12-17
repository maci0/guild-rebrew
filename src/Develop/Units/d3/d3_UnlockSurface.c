extern unsigned short *g_1463590;
extern int g_14661a0;
/* ADDRESS: GOLD 0x0041e740 */
int d3_UnlockSurface(void* surface)
{
	int result;

	result = (int) surface;
	if (surface != 0) {
		result = ((int(__stdcall*)(void*, int))(*(int**) surface)[32])(surface, 0);
	}
	return result;
}

/* Inferred name: native axis-aligned paths omit the final pixel. */
/* ADDRESS: GOLD 0x0041e760 */
void dd_DrawLine16(int x, int y, int endX, int endY, int color)
{
	int dx, dy, stepX, stepY, incDiag, increment, error;
	int idx, stride;
	unsigned short *base;

	if (y == endY) {
		stride = g_14661a0;
		if (endX < x) {
			idx = stride * y + endX;
			dy = x - endX;
		}
		else {
			idx = stride * y + x;
			dy = endX - x;
		}
		if (dy > 0) {
			error = idx;
			do {
				base = g_1463590;
				base[error++] = color;
				--dy;

			} while (dy != 0);
		}
		return;
	}
	if (x == endX) {
		stride = g_14661a0;
		if (endY < y) {
			idx = stride * endY + x;
			dy = y - endY;
		}
		else {
			idx = stride * y + x;
			dy = endY - y;
		}
		if (dy > 0) {
			do {
				base = g_1463590;
				*(unsigned short *)((int)base + idx * 2) = color;
				stride = g_14661a0;
				idx += stride;
				--dy;
			} while (dy != 0);
		}
		return;
	}
	if (x < endX) {
		stepX = 1;
		dx = endX - x;
	}
	else {
		stepX = -1;
		dx = x - endX;
	}
	if (y < endY) {
		stepY = 1;
		dy = endY - y;
	}
	else {
		stepY = -1;
		dy = y - endY;
	}
	stride = g_14661a0;
	base = g_1463590;
	stride = g_14661a0;
	*(unsigned short *)((char *)base + (stride * y + x) * 2) = color;
	if (dx > dy) {
		incDiag = (dy - dx) * 2;
		increment = dy * 2;
		error = increment - dx;
		do {
			x += stepX;
			if (error >= 0) {
				y += stepY;
				error += incDiag;
			}
			else {
				error += increment;
			}
			stride = g_14661a0;
			base = g_1463590;
			*(unsigned short *)((char *)base + (stride * y + x) * 2) = color;
			if (x == endX) {
				break;
			}
		} while (1);
	}
	else {
		incDiag = (dx - dy) * 2;
		increment = dx * 2;
		error = increment - dy;
		do {
			y += stepY;
			if (error >= 0) {
				x += stepX;
				error += incDiag;
			}
			else {
				error += increment;
			}
			stride = g_14661a0;
			base = g_1463590;
			*(unsigned short *)((char *)base + (stride * y + x) * 2) = color;
			if (y == endY) {
				break;
			}
		} while (1);
	}
}

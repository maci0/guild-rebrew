/* ADDRESS: GOLD 0x0041e740 */
int d3_UnlockSurface(void* surface)
{
	int result;

	result = (int) surface;
	if (surface != 0) {
		result = ((int (__stdcall*)(void*, int)) (*(int**) surface)[32])(surface, 0);
	}
	return result;
}

/* Inferred name: native axis-aligned paths omit the final pixel. */
/* ADDRESS: GOLD 0x0041e760 */
void dd_DrawLine16(int x, int y, int endX, int endY, unsigned short color)
{
	int dx, dy, stepX, stepY, error, increment;
	unsigned short* pixel;
	int stride;
	unsigned short* base;

	if (y == endY) {
		stride = *(int*) 0x14661a0;
		if (endX < x) {
			increment = stride * y + endX;
			dy = x - endX;
		}
		else {
			increment = stride * y + x;
			dy = endX - x;
		}
		if (dy > 0) {
			error = increment * 2;
			do {
				base = *(unsigned short**) 0x1463590;
				error += 2;
				--dy;
				*(unsigned short*) ((char*) base + error - 2) = color;
			} while (dy != 0);
		}
		return;
	}
	if (x == endX) {
		stride = *(int*) 0x14661a0;
		if (endY < y) {
			increment = stride * endY + x;
			dy = y - endY;
		}
		else {
			increment = stride * y + x;
			dy = endY - y;
		}
		if (dy > 0) {
			do {
				base = *(unsigned short**) 0x1463590;
				*(unsigned short*) ((char*) base + increment * 2) = color;
				stride = *(int*) 0x14661a0;
				increment += stride;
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
	stride = *(int*) 0x14661a0;
	base = *(unsigned short**) 0x1463590;
	stride = *(int*) 0x14661a0;
	*(unsigned short*) ((char*) base + (stride * y + x) * 2) = color;
	if (dx > dy) {
		increment = (dy - dx) * 2;
		error = dy * 2 - dx;
		do {
			x += stepX;
			if (error >= 0) {
				y += stepY;
				error += increment;
			}
			else {
				error += dy * 2;
			}
			stride = *(int*) 0x14661a0;
			base = *(unsigned short**) 0x1463590;
			*(unsigned short*) ((char*) base + (stride * y + x) * 2) = color;
			if (x == endX) {
				break;
			}
		} while (1);
	}
	else {
		increment = (dx - dy) * 2;
		error = dx * 2 - dy;
		do {
			y += stepY;
			if (error >= 0) {
				x += stepX;
				error += increment;
			}
			else {
				error += dx * 2;
			}
			stride = *(int*) 0x14661a0;
			base = *(unsigned short**) 0x1463590;
			*(unsigned short*) ((char*) base + (stride * y + x) * 2) = color;
			if (y == endY) {
				break;
			}
		} while (1);
	}
}

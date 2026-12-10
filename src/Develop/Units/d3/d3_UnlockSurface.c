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
	int dx;
	int dy;
	int stepX;
	int stepY;
	int error;
	int increment;
	unsigned short* pixel;

	if (y == endY) {
		dx = endX - x;
		if (x <= endX) {
			pixel = *(unsigned short**) 0x1463590 + *(int*) 0x14661a0 * y + x;
			endX = x;
		}
		else {
			pixel = *(unsigned short**) 0x1463590 + *(int*) 0x14661a0 * y + endX;
		}
		while (dx > 0) {
			--dx;
			*pixel++ = color;
		}
		return;
	}
	if (x == endX) {
		dy = endY - y;
		if (y <= endY) {
			pixel = *(unsigned short**) 0x1463590 + *(int*) 0x14661a0 * y + x;
			endY = y;
		}
		else {
			pixel = *(unsigned short**) 0x1463590 + *(int*) 0x14661a0 * endY + x;
		}
		while (dy > 0) {
			*pixel = color;
			pixel += *(int*) 0x14661a0;
			--dy;
		}
		return;
	}
	if (endX <= x) {
		stepX = -1;
		dx = x - endX;
	}
	else {
		stepX = 1;
		dx = endX - x;
	}
	if (endY <= y) {
		stepY = -1;
		dy = y - endY;
	}
	else {
		stepY = 1;
		dy = endY - y;
	}
	(*(unsigned short**) 0x1463590)[*(int*) 0x14661a0 * y + x] = color;
	if (dx <= dy) {
		error = dx * 2 - dy;
		increment = (dx - dy) * 2;
		while (y != endY) {
			y += stepY;
			if (error >= 0) {
				x += stepX;
				error += increment;
			}
			else {
				error += dx * 2;
			}
			(*(unsigned short**) 0x1463590)[*(int*) 0x14661a0 * y + x] = color;
		}
		return;
	}
	error = dy * 2 - dx;
	increment = (dy - dx) * 2;
	while (x != endX) {
		x += stepX;
		if (error >= 0) {
			y += stepY;
			error += increment;
		}
		else {
			error += dy * 2;
		}
		(*(unsigned short**) 0x1463590)[*(int*) 0x14661a0 * y + x] = color;
	}
}

/* ADDRESS: GOLD 0x0041e740 */
int __cdecl d3_UnlockSurface(void* surface)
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
void __cdecl dd_DrawLine16(int x, int y, int endX, int endY, unsigned short color)
{
    int dx;
    int dy;
    int stepX;
    int stepY;
    int error;
    int increment;
    unsigned short* pixel;

    if (y == endY) {
        if (x <= endX) {
            dx = endX - x;
            endX = x;
        } else {
            dx = x - endX;
        }
        pixel = *(unsigned short**)0x1463590 + *(int*)0x14661a0 * y + endX;
        while (dx > 0) {
            --dx;
            *pixel++ = color;
        }
        return;
    }
    if (x == endX) {
        if (y <= endY) {
            dy = endY - y;
            endY = y;
        } else {
            dy = y - endY;
        }
        pixel = *(unsigned short**)0x1463590 + *(int*)0x14661a0 * endY + x;
        while (dy > 0) {
            *pixel = color;
            pixel += *(int*)0x14661a0;
            --dy;
        }
        return;
    }
    if (endX <= x) {
        stepX = -1;
        dx = x - endX;
    } else {
        stepX = 1;
        dx = endX - x;
    }
    if (endY <= y) {
        stepY = -1;
        dy = y - endY;
    } else {
        stepY = 1;
        dy = endY - y;
    }
    (*(unsigned short**)0x1463590)[*(int*)0x14661a0 * y + x] = color;
    if (dx <= dy) {
        error = dx * 2 - dy;
        while (y != endY) {
            y += stepY;
            increment = dx * 2;
            if (error >= 0) {
                x += stepX;
                increment = (dx - dy) * 2;
            }
            error += increment;
            (*(unsigned short**)0x1463590)[*(int*)0x14661a0 * y + x] = color;
        }
        return;
    }
    error = dy * 2 - dx;
    while (x != endX) {
        x += stepX;
        increment = dy * 2;
        if (error >= 0) {
            y += stepY;
            increment = (dy - dx) * 2;
        }
        error += increment;
        (*(unsigned short**)0x1463590)[*(int*)0x14661a0 * y + x] = color;
    }
}

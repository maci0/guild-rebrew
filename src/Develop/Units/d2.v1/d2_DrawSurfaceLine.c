typedef struct Surf Surf;

void __cdecl d2_WriteSurfacePixel(int x, int y, unsigned char r, unsigned char g, unsigned char b, Surf *s);

/* ADDRESS: GOLDTL 0x00476d50 */
void __cdecl d2_DrawSurfaceLine(int x0, int y0, int x1, int y1, unsigned char r, unsigned char g, unsigned char b, Surf *s)
{
    int n, dx, dy, step[2], d, inc1, inc2;

    if (y0 == y1) {
        if (x1 < x0) {
            x0 -= x1;
            if (x0 > 0) {
                do {
                    d2_WriteSurfacePixel(x1++, y0, r, g, b, s);
                } while (--x0);
            }
            return;
        }
        x1 -= x0;
        if (x1 > 0) {
            do {
                d2_WriteSurfacePixel(x0++, y0, r, g, b, s);
            } while (--x1);
        }
        return;
    }
    if (x0 == x1) {
        if (y1 < y0) {
            y0 -= y1;
            if (y0 > 0) {
                do {
                    d2_WriteSurfacePixel(x1, y1++, r, g, b, s);
                } while (--y0);
            }
            return;
        }
        if (y1 - y0 > 0) {
            n = y1 - y0;
            do {
                d2_WriteSurfacePixel(x1, y0++, r, g, b, s);
            } while (--n);
        }
        return;
    }
    if (x0 < x1) {
        step[1] = 1;
        dx = x1 - x0;
    } else {
        step[1] = -1;
        dx = x0 - x1;
    }
    if (y0 < y1) {
        step[0] = 1;
        dy = y1 - y0;
    } else {
        step[0] = -1;
        dy = y0 - y1;
    }
    d2_WriteSurfacePixel(x0, y0, r, g, b, s);
    if (dx > dy) {
        inc1 = 2 * (dy - dx);
        inc2 = 2 * dy;
        d = inc2 - dx;
        do {
            x0 += step[1];
            if (d >= 0) {
                y0 += step[0];
                d += inc1;
            } else {
                d += inc2;
            }
            d2_WriteSurfacePixel(x0, y0, r, g, b, s);
        } while (x0 != x1);
        return;
    }
    inc1 = 2 * (dx - dy);
    inc2 = 2 * dx;
    d = inc2 - dy;
    do {
        y0 += step[0];
        if (d >= 0) {
            x0 += step[1];
            d += inc1;
        } else {
            d += inc2;
        }
        d2_WriteSurfacePixel(x0, y0, r, g, b, s);
    } while (y0 != y1);
}

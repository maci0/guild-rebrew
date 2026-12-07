typedef struct D2Rect {
    int left;
    int top;
    int right;
    int bottom;
} D2Rect;

int __cdecl d2_LockSurface(char *s);
int __cdecl d3_UnlockSurfaceHandle(void *obj);
/* ADDRESS: GOLD 0x004794b0 */
int __cdecl d2_BlitSurfaceClipped(int x, int y, int w, int h, char *s, int sx, int sy, int *dds)
{
    D2Rect dst;
    D2Rect src;
    int locked;

    if (y < 0) {
        h = h + y;
        y = 0;
    }
    if (x < 0) {
        w = w + x;
        x = 0;
    }
    if (sx < 0) {
        x = x - sx;
        w = w + sx;
        sx = 0;
    }
    if (sy < 0) {
        y = y - sy;
        h = h + sy;
        sy = 0;
    }
    if (y + h > *(int *)(s + 0x30)) {
        h = *(int *)(s + 0x30) - y;
    }
    if (x + w > *(int *)(s + 0x2c)) {
        w = *(int *)(s + 0x2c) - x;
    }
    if (h != 0 && w != 0) {
        locked = *(int *)(s + 0x34);
        if (*(int *)(s + 0x20) != 0 && *(int *)(s + 0x3c) == 0) {
            if (locked != 0) {
                d3_UnlockSurfaceHandle(s);
            }
            src.left = x;
            src.top = y;
            src.bottom = y + h;
            src.right = x + w;
            dst.left = sx;
            dst.right = w + sx;
            dst.top = sy;
            dst.bottom = h + sy;
            if ((*(int (__stdcall **)(int *, D2Rect *, int, D2Rect *, int, int))(*dds + 0x14))
                    (dds, &dst, *(int *)(s + 0x20), &src, 0x1000000, 0) != 0) {
                return 0;
            }
        }
        if (locked != 0) {
            d2_LockSurface(s);
            return 1;
        }
        d3_UnlockSurfaceHandle(s);
        return 1;
    }
    return 0;
}

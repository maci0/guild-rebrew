extern void __cdecl d3_FillFlatTriangleRows(int rows);

#define X ((int*)0xfc50d0)
#define Y ((int*)0xfc50e0)
#define NEXT(i) (((int*)0x5eba80)[(i)*2])
#define PREV(i) (((int*)0x5eba80)[(i)*2+1])
#define LEFT(a,b) ((void (__cdecl*)(int,int))0x45a660)(a,b)
#define RIGHT(a,b) ((void (__cdecl*)(int,int))0x459d70)(a,b)
#define CEIL16(v) ((int)((unsigned int)(v)+65535U)>>16)

/* Inferred: projected mesh-face coverage for the locked shadow texture. */
/* ADDRESS: GOLD 0x0045a870 */
void __cdecl d3_RasterizeShadowTriangle(char* face, unsigned char depth, int size)
{
    float *v0, *v1, *v2, *vertex;
    int reverse, ymin, limit, top, i, source;
    int t1, t2, upper1, lower1, upper2, lower2, y1, y2, start, flip, count;

    v0 = ((float**)face)[0];
    v1 = ((float**)face)[1];
    v2 = ((float**)face)[2];
    reverse = (v0[5]-v1[5])*(v0[4]-v2[4]) >
        (v0[5]-v2[5])*(v0[4]-v1[4]);
    if (reverse && !(face[0x26] & 4)) return;
    ymin = (int)((unsigned int)size << 16);
    limit = (int)((unsigned int)ymin-1U);
    top = -1;
    for (i = 0; i < 3; ++i) {
        source = reverse ? 2-i : i;
        vertex = ((float**)face)[source];
        X[i] = (int)(vertex[4]*65536.0f);
        Y[i] = (int)(vertex[5]*65536.0f);
        if (Y[i] <= ymin) { ymin = Y[i]; top = i; }
    }
    for (i = 0; i < 3; ++i)
        if (X[i] < 0 || X[i] > limit || Y[i] < 0 || Y[i] > limit) return;
    t1 = NEXT(top);
    if (Y[t1] == ymin) {
        lower1 = PREV(top); upper2 = t1; lower2 = NEXT(t1); upper1 = top;
    } else {
        t2 = PREV(top);
        if (Y[t2] == ymin) {
            lower1 = PREV(t2); upper1 = t2; upper2 = top; lower2 = t1;
        } else {
            upper1 = top; lower1 = t2; upper2 = top; lower2 = t1;
        }
    }
    if ((int)((unsigned int)Y[lower1]-(unsigned int)Y[upper1]) <= 0) return;
    LEFT(upper1,lower1);
    if ((int)((unsigned int)Y[lower2]-(unsigned int)Y[upper2]) <= 0) return;
    RIGHT(upper2,lower2);
    start = CEIL16(ymin);
    *(unsigned char*)0xfb9268 = depth <= 8;
    if (depth <= 8) {
        *(unsigned char**)0xfc2940 = *(unsigned char**)0x1463590 + start * *(int*)0x1463588;
        *(int*)0xfe75ac = 1;
    } else {
        *(unsigned short**)0xfe73b0 = *(unsigned short**)0x1463590 + start * *(int*)0x14661a0;
        *(int*)0xfe75ac = 0xffff;
    }
    y1 = Y[lower1];
    y2 = Y[lower2];
    flip = y1 < y2;
    count = CEIL16(flip ? y1 : y2)-start;
    d3_FillFlatTriangleRows(count);
    if (Y[lower1] == Y[lower2]) return;
    if (flip) {
        LEFT(lower1,lower2);
        count = CEIL16(y2)-CEIL16(y1);
    } else {
        RIGHT(lower2,lower1);
        count = CEIL16(y1)-CEIL16(y2);
    }
    d3_FillFlatTriangleRows(count);
}

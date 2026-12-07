extern float g_5ebba4[4];
extern double g_5ebbc8;
extern void __cdecl d3_CalculateTriangleNormal(float *, float *, float *, float *);

/* ADDRESS: GOLD 0x00454770 */
unsigned char __cdecl d3_CollectHullEdges(unsigned int count, unsigned char *flags,
    float **points, int *out_count, float **out)
{
    unsigned int i, j, k;
    float normal[4];

    *out_count = 0;
    i = 0;
    if (i < count) {
        do {
            j = 0;
            do {
                if (i != j && flags[i * count + j] == 0) {
                    d3_CalculateTriangleNormal(g_5ebba4, points[i], points[j], normal);
                    k = 0;
                    do {
                        if (k != i && k != j &&
                            normal[1] * points[k][1] + normal[2] * points[k][2] +
                            normal[0] * points[k][0] < g_5ebbc8)
                            break;
                        ++k;
                    } while (k < count);
                    if (k == count) {
                        out[*out_count] = points[i];
                        out[++*out_count] = points[j];
                        ++*out_count;
                        flags[j * count + i] = 1;
                        flags[i * count + j] = 1;
                    }
                }
                ++j;
            } while (j < count);
            ++i;
        } while (i < count);
    }
    return 1;
}

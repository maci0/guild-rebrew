int __cdecl d3_ComputeTriangleHeightRange(void* o, void* a, void* b, void* c, void* d, void* e);

/* The helper writes two floats through its first pointer pair and reads one
 * 3-float point from each of its three value slots. Two probes run over the
 * same argument slots; when a probe misses, its slot pair holds the endpoint
 * pair and the code picks those, otherwise it takes the componentwise
 * extremes of the two missing endpoints. */
/* ADDRESS: GOLDTL 0x00413c40 */
/* ADDRESS: GOLDDE 0x004121f0 */
/* ADDRESS: GOLD 0x00412480 */
int __cdecl d3_ComputeQuadHeightRange(void* obj, float* outA, float* outB, void* p4, void* p5, void* p6, void* p7)
{
    float min1;
    float max1;
    float min2;
    float max2;
    int r1;
    int r2;

    r1 = d3_ComputeTriangleHeightRange(obj, &min1, &max1, p4, p5, p6);
    r2 = d3_ComputeTriangleHeightRange(obj, &min2, &max2, p6, p7, p4);
    if (r1 != 0 && r2 != 0)
        return 1;
    if (r1 == 0) {
        if (r2 == 0) {
            *outA = min1 < min2 ? min1 : min2;
            *outB = max1 > max2 ? max1 : max2;
            return 0;
        }
        *outA = min1;
        *outB = max1;
        return 0;
    }
    *outA = min2;
    *outB = max2;
    return 0;
}

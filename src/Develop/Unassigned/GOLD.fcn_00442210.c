void __cdecl m_FreeTracked(void*);
int __cdecl fcn_00442080(char *p, int a, int b);
void __cdecl d3_ResetFloorTileCache(void);
void __cdecl d3_InvalidateFloorChunks(char* obj);
/* ADDRESS: GOLD 0x00442210 */
int __cdecl d3_RebuildFloorTextureLayer(char *p, int a, int b)
{
    void **slot;
    int count, result;
    p[0x1a64 + b * 64] = *(char *)0x631090;
    slot = (void **)(p + 0x30 + b * 4);
    count = 3;
    do {
        if (*slot) { m_FreeTracked(*slot); *slot = 0; }
        slot += 8;
    } while (--count);
    result = fcn_00442080(p, a, b);
    if (result >= 0) {
        d3_ResetFloorTileCache();
        d3_InvalidateFloorChunks(p);
    }
    return result;
}

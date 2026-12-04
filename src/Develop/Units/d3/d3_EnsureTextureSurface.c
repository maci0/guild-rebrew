void __cdecl d3_AcquireCachedSurface(void*, unsigned int, unsigned char*);

/* ADDRESS: GOLD 0x004614b0 */
char* __cdecl d3_EnsureTextureSurface(char* obj)
{
    if (*(unsigned char*)0x633450 != 0 && (obj[0x68] & 4) != 0) {
            d3_AcquireCachedSurface(obj, 0, 0);
    }
    return obj;
}

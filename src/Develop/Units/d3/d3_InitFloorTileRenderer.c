void __cdecl dd_BuildPixelChannelTables(unsigned int, unsigned int, unsigned int, unsigned int*);
void __cdecl d3_InitFloorTileCache(unsigned int);
void __cdecl d3_SetFloorTextureResolution(unsigned int);
void __cdecl d3_BuildFloorTileAtlasCoordinates(float*);

/* Inferred from the channel-table/cache/resolution/UV initialization sequence. */
/* ADDRESS: GOLD 0x0043fe00 */
void __cdecl d3_InitFloorTileRenderer(unsigned int count, unsigned int resolution,
    unsigned char mode, unsigned char option)
{
    dd_BuildPixelChannelTables(*(unsigned int*)0xfe79fc, *(unsigned int*)0xfe7a00,
        *(unsigned int*)0xfe7a04, (unsigned int*)0xfbac60);
    d3_InitFloorTileCache(count);
    d3_SetFloorTextureResolution(resolution);
    *(unsigned char*)0x63373c = mode;
    *(unsigned char*)0x63373d = option;
    *(float*)0xfbb8a0 = 0.0f;
    *(float*)0xfbb8a4 = 0.0f;
    *(float*)0xfbb8a8 = 1.0f;
    *(float*)0xfbb8ac = 1.0f;
    *(float*)0xfbb8b0 = 0.0f;
    *(float*)0xfbb8b4 = 1.0f;
    *(float*)0xfbb8c0 = 0.0f;
    *(float*)0xfbb8c4 = 0.0f;
    *(float*)0xfbb8c8 = 1.0f;
    *(float*)0xfbb8cc = 0.0f;
    *(float*)0xfbb8d0 = 1.0f;
    *(float*)0xfbb8d4 = 1.0f;
    d3_BuildFloorTileAtlasCoordinates((float*)0xfc0d60);
}

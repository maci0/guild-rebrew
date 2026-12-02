unsigned int __cdecl d3_PackSurfaceRgb(unsigned char r, unsigned char g, unsigned char b);
void __cdecl d3_UnpackSurfaceRgb(int color, unsigned char* red, unsigned char* green, unsigned char* blue);

/* ADDRESS: GOLD 0x00478bc0 */
void __cdecl d2_CopyRgb24ToSurface16(int unused1, int unused2, unsigned int width,
    unsigned int height, const unsigned char* pixels, int unused6, int unused7, char* surface)
{
    unsigned int x;
    unsigned int y;
    unsigned int color;

    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            color = d3_PackSurfaceRgb(
                pixels[y * width * 3 + x * 3],
                pixels[y * width * 3 + x * 3 + 1],
                pixels[y * width * 3 + x * 3 + 2]);
            ((unsigned short*) *(char**) (surface + 0x1c))[y * *(int*) (surface + 0x10) + x] = (unsigned short) color;
        }
    }
}

/* ADDRESS: GOLD 0x00478c40 */
void __cdecl d2_CopySurface16ToRgb24(int unused1, int unused2, unsigned int width,
    unsigned int height, const unsigned short* surface, int unused6, int unused7, unsigned char* pixels)
{
    unsigned int x;
    unsigned int y;

    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            d3_UnpackSurfaceRgb(
                surface[y * *(int*) 0x14661a0 + x],
                &pixels[y * width * 3 + x * 3],
                &pixels[y * width * 3 + x * 3 + 1],
                &pixels[y * width * 3 + x * 3 + 2]);
        }
    }
}

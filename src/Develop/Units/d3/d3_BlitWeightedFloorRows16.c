/* Inferred C recovery of the native MMX floor-row blitter. */
/* ADDRESS: GOLD 0x0043ed70 */
void __cdecl d3_BlitWeightedFloorRows16(char* output, unsigned char* weights,
    unsigned char** sources, unsigned int rows)
{
    unsigned int columns, offset, pixel, red, green, blue;
    unsigned char *source, *w, *a, *b, *c, *d;
    unsigned short* destination;
    if (sources[0] == sources[1] && sources[0] == sources[2] && sources[0] == sources[3]) {
        source = sources[0];
        do {
            a = source;
            destination = (unsigned short*)output;
            columns = *(unsigned int*)0xfbb870;
            do {
                pixel = *(unsigned int*)a;
                *destination++ = (unsigned short)(
                    ((unsigned int*)0xfbac60)[pixel & 255] +
                    ((unsigned int*)0xfbb060)[(pixel >> 8) & 255] +
                    ((unsigned int*)0xfbb460)[pixel >> 16]);
                a += *(int*)0xfc0d40;
            } while (--columns);
            source += *(int*)0xfbbd10;
            output += *(int*)0xfbb874;
        } while (--rows);
        return;
    }
    offset = 0;
    do {
        pixel = offset;
        destination = (unsigned short*)output;
        w = weights;
        columns = *(unsigned int*)0xfbb870;
        do {
            a = sources[0] + pixel; b = sources[1] + pixel;
            c = sources[2] + pixel; d = sources[3] + pixel;
            blue = (a[0]*w[0] + b[0]*w[1] + c[0]*w[2] + d[0]*w[3]) >> 8;
            green = (a[1]*w[0] + b[1]*w[1] + c[1]*w[2] + d[1]*w[3]) >> 8;
            red = (unsigned int)((short)(*(unsigned int*)a >> 16)*w[0]) +
                (unsigned int)((short)(*(unsigned int*)b >> 16)*w[1]) +
                (unsigned int)((short)(*(unsigned int*)c >> 16)*w[2]) +
                (unsigned int)((short)(*(unsigned int*)d >> 16)*w[3]);
            red >>= 8;
            *destination++ = (unsigned short)(((unsigned int*)0xfbac60)[blue] +
                ((unsigned int*)0xfbb060)[green] + ((unsigned int*)0xfbb460)[red]);
            pixel += *(int*)0xfc0d40;
            w += *(int*)0xfc0d40;
        } while (--columns);
        weights += *(int*)0xfc2560;
        offset += *(int*)0xfbbd10;
        output += *(int*)0xfbb874;
    } while (--rows);
}

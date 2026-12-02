/* Inferred from the four fixed-point floor blend channels. */
/* ADDRESS: GOLD 0x0043f080 */
void __cdecl d3_BuildFloorBlendWeights(unsigned char* output, unsigned int size)
{
    unsigned int row, column;
    int step, y, top, bottom, top_step, bottom_step, right_top, right_bottom;
    unsigned char* pixel;
    step = 256U / size;
    y = 0;
    for (row = 0; row < size; ++row) {
        bottom = y << 8;
        top = 65535 - bottom;
        top_step = (top >> 8) * step;
        bottom_step = (bottom >> 8) * step;
        right_top = 0;
        right_bottom = 0;
        pixel = output;
        for (column = 0; column < size; ++column) {
            pixel[0] = (unsigned char)(top >> 8);
            pixel[1] = (unsigned char)(right_top >> 8);
            pixel[2] = (unsigned char)(bottom >> 8);
            pixel[3] = (unsigned char)(right_bottom >> 8);
            top -= top_step;
            bottom -= bottom_step;
            right_top += top_step;
            right_bottom += bottom_step;
            pixel += 4;
        }
        y += step;
        output += size * 4;
    }
}

#include <string.h>

/* ADDRESS: GOLD 0x0043b300 */
void __cdecl d3_RadixSortRenderEntries(unsigned int count, unsigned char short_keys)
{
    unsigned char* source;
    unsigned char* destination;
    unsigned int* histogram;
    unsigned int passes;
    unsigned int pass;
    unsigned int i;
    unsigned int index;
    unsigned int offset;

    if (count < 2)
        return;
    passes = short_keys ? 2 : 4;
    histogram = (unsigned int*)0xfc29c0;
    for (pass = 0; pass < passes; ++pass) {
        if (pass & 1) {
            source = *(unsigned char**)0xfe75c0;
            destination = *(unsigned char**)0xfc2de0;
        } else {
            source = *(unsigned char**)0xfc2de0;
            destination = *(unsigned char**)0xfe75c0;
        }
        *(unsigned char**)0xfe73c0 = source;
        *(unsigned char**)0xfc50c8 = destination;
        memset(histogram, 0, 0x400);
        for (i = 0; i < count; ++i)
            ++histogram[source[i * 8 + pass]];
        for (i = 0; i < 255; ++i)
            histogram[i + 1] += histogram[i];
        i = count;
        do {
            --i;
            index = source[i * 8 + pass];
            offset = --histogram[index];
            *(unsigned int*)(destination + offset * 8) = *(unsigned int*)(source + i * 8);
            *(unsigned int*)(destination + offset * 8 + 4) = *(unsigned int*)(source + i * 8 + 4);
        } while (i != 0);
    }
}

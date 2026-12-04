#include <string.h>
#include "Develop/Units/d2.v1/rgb.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/m_alloc/shp_shape_header.h"
extern char str_shp_t_ShapeHeader[18];


extern RGB_COLOR shp_KeyColor;
#define SHP_KEY_RGB shp_KeyColor
#if defined(REBREW_GOLD)
#define SHP_TAG_TMP_ADDR 0x5fedc4
#define SHP_PITCH(p) ((unsigned short) (p))
#else
#define SHP_TAG_TMP_ADDR 0x67d984
#define SHP_PITCH(p) (p)
#endif

/* Lay out one wide-glyph text block: scan the three-byte glyph cells for the
   used bounds, blank the two row markers, pack each glyph run into the block
   and return a right-sized copy. */
/* ADDRESS: GOLD 0x00479f30 */
/* ADDRESS: GOLDTL 0x00477590 */
unsigned int* shp_GrabBit24(int originX, int originY, unsigned int width,
                                   unsigned int height, int pixels, char a5, int rowStride)
{
    unsigned short minx;
    unsigned short maxy;
    unsigned short maxx;
    unsigned short miny;
    char ref[3];
    int stride;
    int total;
    int tbl[864];
    SHP_SHAPE_HEADER* buf;
    unsigned int* out;
    unsigned int* rowhdr;
    unsigned int* run;
    int x;
    int y;
    int r;
    int runs;

    minx = width;
    ref[0] = 0;
    ref[1] = 0;
    ref[2] = 0;
    maxx = 0;
    maxy = 0;
    miny = height;
    total = 0;
    buf = m_alloc((width * 0xc + 4) * height + 0x32, (char*) SHP_TAG_TMP_ADDR);
    for (y = 0; y < (int) height; y++) {
        for (x = 0; x < (int) width; x++) {
            stride = pixels + ((originY + y) * SHP_PITCH(rowStride) + originX + x) * 3;
            if (d2_CompareRgb((char*) stride, (char*) &SHP_KEY_RGB) && x > (int) maxx) {
                maxx = x;
            }
            if (d2_CompareRgb((char*) stride, (char*) &SHP_KEY_RGB) && x < (int) minx) {
                minx = x;
            }
            if (d2_CompareRgb((char*) stride, (char*) &SHP_KEY_RGB) && y > (int) maxy) {
                maxy = y;
            }
            if (d2_CompareRgb((char*) stride, (char*) &SHP_KEY_RGB) && y < (int) miny) {
                miny = y;
            }
        }
    }
    if (maxx < minx || maxy < miny) {
        maxx = 0;
        minx = 0;
        maxy = 0;
        miny = 0;
    }
    ((SHP_SHAPE_HEADER*) buf)->f_4.u16 = minx;
    ((SHP_SHAPE_HEADER*) buf)->f_6.u16 = (maxx + 1);
    ((SHP_SHAPE_HEADER*) buf)->f_8.u16 = miny;
    ((SHP_SHAPE_HEADER*) buf)->f_a.u16 = (maxy + 1);
    ((SHP_SHAPE_HEADER*) buf)->f_e.u16 = minx;
    ((SHP_SHAPE_HEADER*) buf)->f_10.u16 = miny;
    ((SHP_SHAPE_HEADER*) buf)->f_12.u16 = (maxx + 1);
    ((SHP_SHAPE_HEADER*) buf)->f_14.u16 = (maxy + 1);
    if (d2_CompareRgb((char*) &shp_KeyColorRedMask, ref)) {
        for (y = 0; y < (int) height; y++) {
            for (x = 0; x < (int) width; x++) {
                stride = pixels + ((originY + y) * SHP_PITCH(rowStride) + originX + x) * 3;
                if (d2_CompareRgb((char*) shp_KeyColorBlue, ref) && !d2_CompareRgb((char*) stride, (char*) shp_KeyColorBlue)) {
                    minx = x;
                    miny = y;
                    d2_WritePixelRgb((char*) stride, SHP_KEY_RGB.r, SHP_KEY_RGB.g, SHP_KEY_RGB.b);
                }
                if (!d2_CompareRgb((char*) stride, (char*) &shp_KeyColorRedMask)) {
                    maxx = x;
                    maxy = y;
                    d2_WritePixelRgb((char*) stride, SHP_KEY_RGB.r, SHP_KEY_RGB.g, SHP_KEY_RGB.b);
                }
            }
        }
    }
    ((SHP_SHAPE_HEADER*) buf)->f_16.u16 = minx;
    ((SHP_SHAPE_HEADER*) buf)->f_18.u16 = miny;
    ((SHP_SHAPE_HEADER*) buf)->f_1a.u16 = maxx;
    ((SHP_SHAPE_HEADER*) buf)->f_1c.u16 = maxy;
    buf[0] = 0x32;
    for (r = 0; r < (int) ((SHP_SHAPE_HEADER*) buf)->f_a.u16; r++) {
        runs = 0;
        rowhdr = (unsigned int*) ((char*) buf + buf->f_0.u32);
        buf->f_0.u32 += 4;
        run = (unsigned int*) ((char*) buf + buf->f_0.u32);
        tbl[r] = (char*) rowhdr - (char*) buf;
        for (x = 0; x < (int) ((SHP_SHAPE_HEADER*) buf)->f_6.u16; x++) {
            run[0] = 0;
            run[1] = 0;
            while (x < (int) ((SHP_SHAPE_HEADER*) buf)->f_6.u16) {
                if (d2_CompareRgb((char*) (pixels + (x + (originY + r) * SHP_PITCH(rowStride) + originX) * 3), (char*) &SHP_KEY_RGB)) {
                    break;
                }
                x++;
                run[0]++;
            }
            run[0] *= 3;
            for (; run[1] + x < ((SHP_SHAPE_HEADER*) buf)->f_6.u16; run[1]++) {
                if (!d2_CompareRgb((char*) (pixels + (run[1] + (originY + r) * SHP_PITCH(rowStride) + x + originX) * 3), (char*) &SHP_KEY_RGB)) {
                    break;
                }
            }
            memcpy(run + 2, (char*) (pixels + ((originY + r) * SHP_PITCH(rowStride) + originX + x) * 3), run[1] * 3);
            x += run[1] - 1;
            ((SHP_SHAPE_HEADER*) buf)->f_2e.u32 += run[1];
            buf[0] += run[1] * 3 + 8;
            run = (unsigned int*) ((char*) buf + buf[0]);
            total++;
            runs++;
        }
        *rowhdr = runs;
    }
    ((SHP_SHAPE_HEADER*) buf)->f_2a.u32 = buf[0];
    buf[0] += ((SHP_SHAPE_HEADER*) buf)->f_a.u16 * 4;
    shp_WriteFrameOffsets(tbl, (char*) buf);
    *((char*) buf + 0xd) = a5;
    ((SHP_SHAPE_HEADER*) buf)->f_26.s32 = total;
    out = m_alloc(buf[0], str_shp_t_ShapeHeader);
    memcpy(out, buf, buf[0]);
    m_FreeTracked(buf);
    return out;
}

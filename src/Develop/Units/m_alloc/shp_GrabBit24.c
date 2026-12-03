#include <string.h>
#include "Develop/Units/d2.v1/rgb.h"

void* __cdecl m_alloc(unsigned int size, const char* tag);
void __cdecl m_FreeTracked(void*);
void __cdecl shp_WriteFrameOffsets(const void* src, char* hdr);
int __cdecl d2_CompareRgb(char*, char*);
void __cdecl d2_WritePixelRgb(char*, char, char, char);

extern RGB_COLOR g_100f1a0;
#define SHP_KEY_RGB g_100f1a0
#if defined(REBREW_GOLD)
#define SHP_MARKER_A_ADDR 0x5fed54
#define SHP_MARKER_B_ADDR 0x5fed58
#define SHP_TAG_OUT_ADDR 0x5fedb0
#define SHP_TAG_TMP_ADDR 0x5fedc4
#define SHP_PITCH(p) ((unsigned short) (p))
#else
#define SHP_MARKER_A_ADDR 0x67d95c
#define SHP_MARKER_B_ADDR 0x67d960
#define SHP_TAG_OUT_ADDR 0x67d970
#define SHP_TAG_TMP_ADDR 0x67d984
#define SHP_PITCH(p) (p)
#endif

/* Lay out one wide-glyph text block: scan the three-byte glyph cells for the
   used bounds, blank the two row markers, pack each glyph run into the block
   and return a right-sized copy. */
/* ADDRESS: GOLD 0x00479f30 */
/* ADDRESS: GOLDTL 0x00477590 */
unsigned int* __cdecl shp_GrabBit24(int originX, int originY, unsigned int width,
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
    unsigned int* buf;
    unsigned int* out;
    unsigned int* rowhdr;
    unsigned int* run;
    int x;
    int y;
    int r;
    int runs;

    minx = (unsigned short) width;
    ref[0] = 0;
    ref[1] = 0;
    ref[2] = 0;
    maxx = 0;
    maxy = 0;
    miny = (unsigned short) height;
    total = 0;
    buf = (unsigned int*) m_alloc((width * 0xc + 4) * height + 0x32, (char*) SHP_TAG_TMP_ADDR);
    for (y = 0; y < (int) height; y++) {
        for (x = 0; x < (int) width; x++) {
            stride = pixels + ((originY + y) * SHP_PITCH(rowStride) + originX + x) * 3;
            if (d2_CompareRgb((char*) stride, (char*) &SHP_KEY_RGB) && x > (int) maxx) {
                maxx = (unsigned short) x;
            }
            if (d2_CompareRgb((char*) stride, (char*) &SHP_KEY_RGB) && x < (int) minx) {
                minx = (unsigned short) x;
            }
            if (d2_CompareRgb((char*) stride, (char*) &SHP_KEY_RGB) && y > (int) maxy) {
                maxy = (unsigned short) y;
            }
            if (d2_CompareRgb((char*) stride, (char*) &SHP_KEY_RGB) && y < (int) miny) {
                miny = (unsigned short) y;
            }
        }
    }
    if (maxx < minx || maxy < miny) {
        maxx = 0;
        minx = 0;
        maxy = 0;
        miny = 0;
    }
    *(unsigned short*) ((char*) buf + 4) = minx;
    *(unsigned short*) ((char*) buf + 0xe) = minx;
    *(unsigned short*) ((char*) buf + 6) = (unsigned short) (maxx + 1);
    *(unsigned short*) ((char*) buf + 8) = miny;
    *(unsigned short*) ((char*) buf + 0xa) = (unsigned short) (maxy + 1);
    *(unsigned short*) ((char*) buf + 0x10) = miny;
    *(unsigned short*) ((char*) buf + 0x12) = (unsigned short) (maxx + 1);
    *(unsigned short*) ((char*) buf + 0x14) = (unsigned short) (maxy + 1);
    if (d2_CompareRgb((char*) SHP_MARKER_A_ADDR, ref)) {
        for (y = 0; y < (int) height; y++) {
            for (x = 0; x < (int) width; x++) {
                stride = pixels + ((originY + y) * SHP_PITCH(rowStride) + originX + x) * 3;
                if (d2_CompareRgb((char*) SHP_MARKER_B_ADDR, ref) && !d2_CompareRgb((char*) stride, (char*) SHP_MARKER_B_ADDR)) {
                    d2_WritePixelRgb((char*) stride, SHP_KEY_RGB.r, SHP_KEY_RGB.g, SHP_KEY_RGB.b);
                    minx = (unsigned short) x;
                    miny = (unsigned short) y;
                }
                if (!d2_CompareRgb((char*) stride, (char*) SHP_MARKER_A_ADDR)) {
                    d2_WritePixelRgb((char*) stride, SHP_KEY_RGB.r, SHP_KEY_RGB.g, SHP_KEY_RGB.b);
                    maxx = (unsigned short) x;
                    maxy = (unsigned short) y;
                }
            }
        }
    }
    *(unsigned short*) ((char*) buf + 0x16) = (unsigned short) minx;
    *(unsigned short*) ((char*) buf + 0x18) = (unsigned short) miny;
    *(unsigned short*) ((char*) buf + 0x1a) = (unsigned short) maxx;
    *(unsigned short*) ((char*) buf + 0x1c) = (unsigned short) maxy;
    buf[0] = 0x32;
    for (r = 0; r < (int) *(unsigned short*) ((char*) buf + 0xa); r++) {
        rowhdr = (unsigned int*) ((char*) buf + buf[0]);
        buf[0] += 4;
        tbl[r] = (char*) rowhdr - (char*) buf;
        runs = 0;
        for (x = 0; x < (int) *(unsigned short*) ((char*) buf + 6); x++) {
            run = (unsigned int*) ((char*) buf + buf[0]);
            run[0] = 0;
            run[1] = 0;
            for (; x < (int) *(unsigned short*) ((char*) buf + 6); x++) {
                if (d2_CompareRgb((char*) (pixels + (x + (originY + r) * SHP_PITCH(rowStride) + originX) * 3), (char*) &SHP_KEY_RGB)) {
                    break;
                }
                run[0]++;
            }
            run[0] *= 3;
            for (; run[1] + x < *(unsigned short*) ((char*) buf + 6); run[1]++) {
                if (!d2_CompareRgb((char*) (pixels + (run[1] + (originY + r) * SHP_PITCH(rowStride) + x + originX) * 3), (char*) &SHP_KEY_RGB)) {
                    break;
                }
            }
            memcpy(run + 2, (char*) (pixels + ((originY + r) * SHP_PITCH(rowStride) + originX + x) * 3), run[1] * 3);
            *(unsigned int*) ((char*) buf + 0x2e) += run[1];
            x += run[1] - 1;
            buf[0] += run[1] * 3 + 8;
            total++;
            runs++;
        }
        *rowhdr = runs;
    }
    *(unsigned int*) ((char*) buf + 0x2a) = buf[0];
    buf[0] += *(unsigned short*) ((char*) buf + 0xa) * 4;
    shp_WriteFrameOffsets(tbl, (char*) buf);
    *((char*) buf + 0xd) = a5;
    *(int*) ((char*) buf + 0x26) = total;
    out = (unsigned int*) m_alloc(buf[0], (char*) SHP_TAG_OUT_ADDR);
    memcpy(out, buf, buf[0]);
    m_FreeTracked(buf);
    return out;
}

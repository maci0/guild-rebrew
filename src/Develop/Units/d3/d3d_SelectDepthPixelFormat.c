#include <string.h>

/* Inferred name: native depth-format enumeration callback, RET 8. */
/* ADDRESS: GOLD 0x00436070 */
int __stdcall d3d_SelectDepthPixelFormat(unsigned int* format, unsigned int* selection)
{
    if (format[1] == 0x400 && (selection[5] == 0 ||
        (selection[0] <= format[3] &&
            format[3] - selection[0] <= selection[5] - selection[0]))) {
        memcpy(selection + 2, format, 32);
    }
    return 1;
}

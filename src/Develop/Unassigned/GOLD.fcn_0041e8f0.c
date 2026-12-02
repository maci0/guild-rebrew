#include <string.h>
#include <windows.h>
#include "Develop/Units/d3/d3_d3d.h"

char __cdecl dd_LockDrawingBuffer(void);
void __cdecl dd_DrawLine16(int a, int b, int c, int d, unsigned short color);
void __cdecl dd_UnlockDrawingBuffer(void);

/* ADDRESS: GOLD 0x0041e8f0 */
void __cdecl dd_DrawLine(int a, int b, int c, int d, int e)
{
	if (dd_LockDrawingBuffer()) {
		dd_DrawLine16(a, b, c, d, (unsigned short)e);
		dd_UnlockDrawingBuffer();
	}
}

/* Inferred name: extracts channel loss and shift from three pixel masks. */
/* ADDRESS: GOLD 0x0041e920 */
void __cdecl dd_GetPixelMaskShifts(unsigned int red, unsigned int green,
    unsigned int blue, unsigned char* redLoss, unsigned char* redShift,
    unsigned char* greenLoss, unsigned char* greenShift,
    unsigned char* blueLoss, unsigned char* blueShift)
{
    unsigned char shiftR;
    unsigned char shiftG;
    unsigned char shiftB;
    unsigned char bitsR;
    unsigned char bitsG;
    unsigned char bitsB;
    int i;

    shiftR = shiftG = shiftB = 0;
    for (i = 32; i != 0; --i) {
        if ((red & 1) == 0) { red >>= 1; ++shiftR; }
        if ((green & 1) == 0) { green >>= 1; ++shiftG; }
        if ((blue & 1) == 0) { blue >>= 1; ++shiftB; }
    }
    bitsR = bitsG = bitsB = 0;
    for (i = 32; i != 0; --i) {
        if ((red & 1) == 1) { red >>= 1; ++bitsR; }
        if ((green & 1) == 1) { green >>= 1; ++bitsG; }
        if ((blue & 1) == 1) { blue >>= 1; ++bitsB; }
    }
    *redLoss = 8 - bitsR;
    *greenLoss = 8 - bitsG;
    *blueLoss = 8 - bitsB;
    *redShift = shiftR;
    *greenShift = shiftG;
    *blueShift = shiftB;
}

/* Inferred name: builds three contiguous 256-entry pixel channel tables. */
/* ADDRESS: GOLD 0x0041ea20 */
void __cdecl dd_BuildPixelChannelTables(unsigned int red, unsigned int green,
    unsigned int blue, unsigned int* table)
{
    unsigned int shiftG;
    unsigned int lossB;
    unsigned int shiftB;
    unsigned int i;

    dd_GetPixelMaskShifts(red, green, blue, (unsigned char*)&blue, (unsigned char*)&green,
        (unsigned char*)&red, (unsigned char*)&shiftG, (unsigned char*)&lossB, (unsigned char*)&shiftB);
    for (i = 0; i < 256; ++i) {
        table[i] = (i >> (unsigned char)blue) << (unsigned char)green;
        table[i + 256] = (i >> (unsigned char)red) << (unsigned char)shiftG;
        table[i + 512] = (i >> (unsigned char)lossB) << (unsigned char)shiftB;
    }
}

/* Inferred name: stores a NUL-terminated private-data string under a GUID. */
/* ADDRESS: GOLD 0x0041eb00 */
char __cdecl dd_SetSurfaceStringTag(void* surface, char* text, unsigned char tag)
{
    GUID key;

    key.Data1 = 0xf0eb1210;
    key.Data2 = 0xaa9c;
    key.Data3 = 0x4919;
    key.Data4[0] = 0x9c;
    key.Data4[1] = 0x15;
    key.Data4[2] = 0x65;
    key.Data4[3] = 0x99;
    key.Data4[4] = 4;
    key.Data4[5] = 0xd9;
    key.Data4[6] = 0x8f;
    key.Data4[7] = 0x51;
    if (surface == 0)
        return 0;
    key.Data4[7] += tag;
    d3d_LastResult = ((int (__stdcall*)(void*, GUID*, void*, unsigned int, unsigned int))
        (*(void***)surface)[40])(surface, &key, text, strlen(text) + 1, 0);
    if (d3d_LastResult != 0)
        d3d_LogResultError((char*)0x5f65e0, 0xa31, (char*)0x5f6cf0);
    return d3d_LastResult == 0;
}

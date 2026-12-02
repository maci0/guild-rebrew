#include <windows.h>
#include <string.h>

/* ADDRESS: GOLD 0x0041e100 */
int __cdecl d3_ClearSoftwareViewport(void)
{
	/* Stub: provider restored; native behavior and full C contract unrecovered. */
	return 0;
}

void* __cdecl dd_LockPrimarySurface(void*);
int __cdecl d3_UnlockSurface(void*);
unsigned char __cdecl dd_RestoreAllSurfacesIfActive(void);
typedef int (__stdcall* DD_PRESENT_BLT)(void*, RECT*, void*, RECT*, unsigned int, void*);
typedef int (__stdcall* DD_PRESENT_FLIP)(void*, void*, unsigned int);

/* Inferred name: presents software, windowed DirectDraw or flipping buffers. */
/* ADDRESS: GOLD 0x0041e390 */
void __cdecl dd_PresentDrawingBuffer(void)
{
    unsigned int flipFlags;
    void* buffer;
    void* primary;
    int result;
    RECT destination;
    RECT source;
    POINT origin;
    HDC dc;
    HDC memoryDC;
    HGDIOBJ oldBitmap;

    flipFlags = *(unsigned char*)0x631221 ? 1 : 9;
    *(unsigned char*)0x631222 = 0;
    *(unsigned char*)0x631223 = 0;
    switch (*(int*)0x14635ac) {
    case 0:
        dc = GetDC(*(HWND*)0x1463574);
        memoryDC = CreateCompatibleDC(dc);
        oldBitmap = SelectObject(memoryDC, *(HGDIOBJ*)0x14650e0);
        BitBlt(dc, 0, 0, *(int*)0x1463598, *(int*)0x1463594,
            memoryDC, 0, 0, 0xcc0020);
        ReleaseDC(*(HWND*)0x1463574, dc);
        SelectObject(memoryDC, oldBitmap);
        DeleteDC(memoryDC);
        return;
    case 1:
        GetClientRect(*(HWND*)0x1463574, &destination);
        origin.x = origin.y = 0;
        ClientToScreen(*(HWND*)0x1463574, &origin);
        OffsetRect(&destination, origin.x, origin.y);
        source.left = source.top = 0;
        source.right = *(int*)0x1463598;
        source.bottom = *(int*)0x1463594;
        primary = *(void**)0x631210;
        ((DD_PRESENT_BLT)(*(void***)primary)[5])(primary, &destination,
            *(void**)0x631208, &source, 0x1000200, 0);
        return;
    case 2:
        buffer = dd_LockPrimarySurface(*(void**)0x631208);
        if (buffer != 0) {
            memcpy(buffer, *(void**)0x1463584, *(unsigned int*)0x146358c);
            d3_UnlockSurface(*(void**)0x631208);
            GetClientRect(*(HWND*)0x1463574, &destination);
            origin.x = origin.y = 0;
            ClientToScreen(*(HWND*)0x1463574, &origin);
            OffsetRect(&destination, origin.x, origin.y);
            do {
                primary = *(void**)0x631210;
                result = ((DD_PRESENT_BLT)(*(void***)primary)[5])(primary,
                    &destination, *(void**)0x631208, 0, 0x1000000, 0);
                if (result != (int)0x887601c2)
                    return;
            } while (dd_RestoreAllSurfacesIfActive());
            return;
        }
        /* Native failure path falls through to the flip mode. */
    case 3:
        do {
            primary = *(void**)0x631210;
            result = ((DD_PRESENT_FLIP)(*(void***)primary)[11])(primary, 0, flipFlags);
            if (result == 0) {
                *(int*)0x63120c = *(int*)0x63120c == 0;
                return;
            }
            if (result != (int)0x887601c2)
                return;
        } while (dd_RestoreAllSurfacesIfActive());
        return;
    case 4:
        buffer = dd_LockPrimarySurface(*(void**)0x631208);
        if (buffer == 0)
            return;
        memcpy(buffer, *(void**)0x1463584, *(unsigned int*)0x146358c);
        d3_UnlockSurface(*(void**)0x631208);
        do {
            primary = *(void**)0x631210;
            result = ((DD_PRESENT_FLIP)(*(void***)primary)[11])(primary, 0, flipFlags);
            if (result != (int)0x887601c2)
                return;
        } while (dd_RestoreAllSurfacesIfActive());
    }
}
